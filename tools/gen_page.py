# web/index.html + tip tablosu -> source/page.h
import re, json, os
root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
src = open(os.path.join(root, 'tools/dread_rfl_types.inc')).read()
def block(name):
    return src.split(name + '[] = {', 1)[1].split('\n};', 1)[0]
types = [(k, int(a), int(b)) for k, a, b in re.findall(r'\{TypeKind::(\w+), (\d+)u?, (\d+)u?\}', block('kTypes'))]
def pairs(name):
    out = []
    for c, t in re.findall(r'\{\s*(0x[0-9A-Fa-f]+|\d+)(?:ull|ULL|u)?,\s*(\d+|kVoid)u?\s*\}', block(name)):
        out.append((str(int(c, 0)), -1 if t == 'kVoid' else int(t)))
    return out
fields, ptrs = pairs('kFields'), pairs('kPtrOpts')
ids, out = {}, []
def visit(i):
    if i in ids: return ids[i]
    n = ids[i] = len(out); out.append(None)
    k, a, b = types[i]
    if k == 'Object': out[n] = [k, {c: visit(t) for c, t in fields[a:a+b]}]
    elif k == 'Vector': out[n] = [k, visit(a)]
    elif k == 'Dict': out[n] = [k, visit(a), visit(b)]
    elif k == 'Pointer': out[n] = [k, {c: (-1 if t < 0 else visit(t)) for c, t in ptrs[a:a+b]}]
    else: out[n] = [k]
    return n
visit(0)
html = open(os.path.join(root, 'web/index.html')).read().replace('__TYPES__', json.dumps(out, separators=(',', ':')))
html = html.replace('__ICONS__', open(os.path.join(root, 'tools/icons.json')).read())
assert ')HTML"' not in html
with open(os.path.join(root, 'source/page.h'), 'w') as f:
    f.write('#pragma once\n// tools/gen_page.py tarafindan uretildi\nstatic const char PAGE[] =\n')
    for i in range(0, len(html), 8000):
        f.write('R"HTML(' + html[i:i+8000] + ')HTML"\n')
    f.write(';\n')
print(len(out), 'tip,', len(html), 'bayt')
