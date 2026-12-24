#pragma once
// tools/gen_page.py tarafindan uretildi
static const char PAGE[] =
R"HTML(<!doctype html><html lang="tr"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover,user-scalable=no">
<meta name="apple-mobile-web-app-capable" content="yes"><title>Dread Harita</title>
<style>html,body{margin:0;height:100%;overflow:hidden;background:#02050a;color:#cfe;font:14px -apple-system,sans-serif}
canvas{width:100%;height:100%;display:block;touch-action:none}
#s,#i{position:fixed;left:12px;background:#000a;padding:6px 10px;border-radius:6px}#s{top:12px}#i{bottom:12px;display:none}
#z{position:fixed;right:12px;bottom:12px}
button{font-size:20px;padding:8px 16px;margin-left:6px;background:#0d1b2e;color:#cfe;border:1px solid #47617f;border-radius:8px}</style></head><body>
<canvas id="c"></canvas><div id="s">Bağlanıyor...</div><div id="i"></div>
<div id="z"><button id="f">Samus</button><button id="p">+</button><button id="m">−</button></div>
<script>
const T=[["Object",{"102940682817701839":1,"800647559751901858":8,"2028397379789344198":13,"2370040607834374103":8,"2959467420277485572":14,"3110866380378155029":17,"5726370076331343954":8,"6961699934926408062":3,"7512198123306424685":1,"7716808457155918194":18,"8670411502979811208":17,"9008719376593112409":1,"10494272477777550084":1,"11039568075084418357":8,"12049188572780909294":21,"12919647960133312253":26,"13986748497931974396":8,"14011525853237952113":28,"14025894367418176190":16,"15363367092333971665":1,"15412464953536138461":31,"15673189312021935534":8,"16410063266370593396":1,"17055421837993878252":37,"18106653038313989421":1}],["Dict",2,3],["Str"],["Object",{"683290210237580826":4,"15536036958235797988":6}],["Vector",5],["Vec3"],["Vector",7],["U16"],["Dict",2,9],["Object",{"3118463658159958651":2,"5384433350261561795":10,"8647495665991646678":11,"15977562635343472849":12,"17984866884054156972":10}],["Bool"],["Object",{"5612112241109018068":12,"12614392737157191186":12}],["Vec2"],["Vector",3],["Object",{"5492167657675061794":12,"12598099124013058532":12,"13919546283629564994":2,"14778010578933754743":15}],["Vector",16],["U32"],["Dict",2,2],["Dict",2,19],["Object",{"4290127221115098229":2,"11749776596789118181":12,"12095448074392063187":12,"15902639487813397908":20}],["F32"],["Dict",2,22],["Object",{"10508996219640836901":23}],["Object",{"1798340639361094828":10,"13721000379586481703":24,"14397124187842634820":10}],["Vector",25],["Object",{"15977562635343472849":5}],["Dict",2,27],["Vector",2],["Dict",2,29],["Dict",30,3],["U64"],["Vector",32],["Object",{"276954042854787822":12,"1103502024561976164":20,"2096794802843526095":2,"5801868026302986054":33,"7679247622611629979":10,"9821088833439780107":12,"15192576400080869533":36}],["Object",{"6486394752004576346":34}],["Vector",35],["Object",{"2686665576383549581":20,"5164438372687890115":20,"15977562635343472849":5}],["I32"],["Dict",2,38],["Object",{"432762492886863776":2,"2286894075084737913":27,"12868855561921706402":2,"12881585770961336332":11,"13234467286242450507":11,"15977562635343472849":12,"17545513405860530883":2}]];
const POLY=0xC96C5795D7870F42n;
function crc(s){let c=0xFFFFFFFFFFFFFFFFn;for(const ch of new TextEncoder().encode(s)){c^=BigInt(ch);for(let b=0;b<8;b++)c=c&1n?(c>>1n)^POLY:c>>1n;}return c;}
const H={};const g_=(o,n)=>o?o.get(H[n]||(H[n]=String(crc(n)))):undefined;
function parseBmmap(buf){
 const d=new DataView(buf),u=new Uint8Array(buf),td=new TextDecoder();let p=0;
 const u32=()=>{const v=d.getUint32(p,true);p+=4;return v},u64=()=>{const v=d.getBigUint64(p,true);p+=8;return v};
 const f32=()=>{const v=d.getFloat32(p,true);p+=4;return v};
 function val(t){const[k,a,b]=T[t];
  switch(k){
   case'Str':{const e=u.indexOf(0,p);if(e<0)throw Error('metin');const s=td.decode(u.subarray(p,e));p=e+1;return s;}
   case'Bool':return u[p++]!==0;
   case'I32':{const v=d.getInt32(p,true);p+=4;return v;}
   case'U32':case'Enum':return u32();
   case'F32':return f32();
   case'U16':{const v=d.getUint16(p,true);p+=2;return v;}
   case'U64':case'Prop':return u64();
   case'Vec2':return[f32(),f32()];case'Vec3':return[f32(),f32(),f32()];case'Vec4':return[f32(),f32(),f32(),f32()];
   case'Bytes':{const n=u32();p+=n;return null;}
   case'Object':{const n=u32(),m=new Map();for(let i=0;i<n;i++){const c=String(u64());if(!(c in a))throw Error('bilinmeyen alan');m.set(c,val(a[c]));}return m;}
   case'Vector':{const n=u32(),r=[];for(let i=0;i<n;i++)r.push(val(a));return r;}
   case'Dict':{const n=u32(),r=new Map();for(let i=0;i<n;i++){const key=val(a);r.set(key,val(b));}return r;}
   case'Pointer':{const c=String(u64());if(!(c in a))throw Error('bilinmeyen tip');return a[c]<0?null:val(a[c]);}
  }throw Error('tip '+k);}
 if(u64()!==crc('CMinimapData'))throw Error('harita dosyası değil');p+=4;
 if(u64()!==crc('Root'))throw Error('Root yok');
 return val(0);
}
async function range(a,n){const r=await fetch('/pkg',{headers:{Range:`bytes=${a}-${a+n-1}`},cache:'no-store'});
 if(r.status!==206)throw Error(r.status===404?'system.pkg yok':'system.pkg okunamadı');return r.arrayBuffer();}
let index=null;
async function loadFile(path){
 if(!index){const n=new DataView(await range(0,12)).getUint32(8,true);if(n>200000)throw Error('system.pkg bozuk');
  const t=new DataView(await range(12,n*16));index=new Map();
  for(let i=0;i<n;i++)index.set(t.getBigUint64(i*16,true),[t.getUint32(i*16+8,true),t.getUint32(i*16+12,true)]);}
 const e=index.get(crc(path));if(!e)throw Error('harita pakette yok');return range(e[0],e[1]-e[0]);
}
/* ---- ikonlar (kendi cizimlerimiz) ---- */
const DOOR={Power:['#d8e6ff','Power Beam kapısı'],Charge:['#ff8a3d','Charge Beam kapısı'],Grapple:['#ffd400','Grapple kapısı'],
 Presence:['#8fd0ff','Sensörlü kapı'],Wide:['#b45cff','Wide Beam kapısı'],Thermal:['#ff5030','Termal kapı'],Emmy:['#e02020','E.M.M.I. kapısı'],
 CentralUnit:['#ff60a0','Merkez ünite kapısı'],Closed:['#777','Kapalı kapı'],Opened:['#345','Açık kapı'],Shutter:['#999','Kepenk']};
const BLOCK={SuperMissile:['#3ddc5a','Super Missile kilidi'],Missile:['#ff4040','Missile kilidi'],Plasma:['#ff7a30','Plasma Beam kilidi'],Wave:['#c060ff','Wave Beam kilidi']};
const SPOT={StationAmmo:['#ff7040','A','Ammo Recharge istasyonu'],StationEnergy:['#ffc030','E','Energy Recharge istasyonu'],
 StationTotal:['#ff50a0','T','Total Recharge istasyonu'],StationSave:['#40d8ff','S','Kayıt istasyonu'],StationMap:['#50e080','M','Harita istasyonu'],
 AccessPoint:['#60ffd0','N','Network istasyonu (Adam)'],Elevator:['#b090ff','↕','Asansör'],Teleport:['#d070ff','◎','Teleportal'],
 Train:['#b090ff','⇄','Tren'],Transport:['#b090ff','⇄','Mekik'],PowerGenerator:['#ffe060','G','Güç jeneratörü'],
 ThermalDevice:['#ff6030','H','Termal cihaz'],WaterValve:['#3090ff','V','Su vanası']};
const ITEM={EnergyTank:['#ff9de0','E','Energy Tank'],EnergyFragment:['#ffc8ee','e','Energy Part'],MissileTankPlus:['#ffd060','M+','Missile+ Tank'],
 MissileTank:['#ff8080','M','Missile Tank'],PowerbombExpansion:['#ffef60','PB','Power Bomb Tank']};
const pick=(tab,id)=>{for(const k in tab)if(id.includes(k))return tab[k];};
/* ---- durum ---- */
const c=document.getElementById('c'),g=c.getContext('2d'),$=id=>document.getElementById(id);
const W=650,R=300;let st={ok:false},area='',map=null,cells=new Uint8Array(W*R),note='';
let zoom=0.09,follow=true,cx=0,cy=0,sx=0,sy=0,dirty=true,icons=[];
const base=document.createElement('canvas'),shown=document.createElement('canvas'),mask=document.createElement('canvas');
mask.width=W;mask.height=R;
const geos=(v,out=[])=>{if(!v)return out;if(v instanceof Map){if(g_(v,'aVertex'))out.push(v);else for(const x of v.values())geos(x,out);}
 else if(Array.isArray(v))for(const x of v)geos(x,out);return out;};
function prepare(root){
 const gd=g_(root,'gridDef'),mn=g_(gd,'vGridMin'),mx=g_(gd,'vGridMax');
 const s=Math.min(0.16,4096/Math.max(mx[0]-mn[0],mx[1]-mn[1]));
 const m={mn,mx,s};base.width=Math.ceil((mx[0]-mn[0])*s);base.height=Math.ceil((mx[1]-mn[1])*s);
 const b=base.getContext('2d'),X=x=>(x-mn[0])*s,Y=y=>(mx[1]-y)*s;
 const tris=(name,color,ed)HTML"
R"HTML(ges)=>{const list=geos(g_(root,name));const path=new Path2D(),seen=new Map();
  for(const o of list){const v=g_(o,'aVertex'),ix=g_(o,'aIndex');
   for(let i=0;i+2<ix.length;i+=3){const t=[v[ix[i]],v[ix[i+1]],v[ix[i+2]]];if(t.some(q=>!q))continue;
    path.moveTo(X(t[0][0]),Y(t[0][1]));path.lineTo(X(t[1][0]),Y(t[1][1]));path.lineTo(X(t[2][0]),Y(t[2][1]));path.closePath();
    if(edges)for(let e=0;e<3;e++){const p=t[e],q=t[(e+1)%3],A=p[0]+','+p[1],B=q[0]+','+q[1],k=A<B?A+';'+B:B+';'+A;
     if(seen.has(k))seen.delete(k);else seen.set(k,[p,q]);}}}
  b.fillStyle=color;b.fill(path);
  if(edges){b.strokeStyle='#c9d4e4';b.lineWidth=Math.max(1.5,14*s);b.beginPath();
   for(const[p,q]of seen.values()){b.moveTo(X(p[0]),Y(p[1]));b.lineTo(X(q[0]),Y(q[1]));}b.stroke();}};
 tris('aNavmeshGeos','#0a2350',true);
 tris('mapWaterPoolGeos','#0a5f65aa');tris('mapHeatRoomGeos','#a60c09aa');tris('mapFreezeRoomGeos','#0a129faa');tris('mapEmmyRoomGeos','#8e141488');
 tris('mapOccluderGeos','#000103');
 b.strokeStyle='#1085e9';b.lineWidth=Math.max(2,30*s);
 for(const sf of (g_(root,'mapMagnetSurfaces')||new Map()).values()){const seg=g_(g_(sf,'oPolyLine'),'oSegmentData')||[];b.beginPath();
  seg.forEach((q,i)=>{const v=g_(q,'vPos');i?b.lineTo(X(v[0]),Y(v[1])):b.moveTo(X(v[0]),Y(v[1]));});b.stroke();}
 icons=[];
 for(const cat of['mapItems','mapBlockages','mapUsables','mapProps','mapBosses','mapCentralUnits'])
  for(const o of (g_(root,cat)||new Map()).values()){const v=g_(o,'vPos');if(v)icons.push({cat,id:g_(o,'sIconId')||'',x:v[0],y:v[1]});}
 for(const o of (g_(root,'mapDoors')||new Map()).values()){if(!o)continue;const v=g_(o,'vPos');if(!v)continue;
  const l=g_(o,'sLeftIconId')||'',r=g_(o,'sRightIconId')||'';if(l||r)icons.push({cat:'mapDoors',l,r,id:l||r,x:v[0],y:v[1]});}
 return m;
}
function compose(){
 if(!map||!st.ok)return;shown.width=base.width;shown.height=base.height;const o=shown.getContext('2d');
 const paint=(min,rgba)=>{const k=mask.getContext('2d'),im=k.createImageData(W,R);
  for(let i=0;i<W*R;i++)if(cells[i]>=min){const q=((R-1-(i/W|0))*W+i%W)*4;im.data.set(rgba,q);}k.putImageData(im,0,0);};
 const place=(ctx)=>{ctx.imageSmoothingEnabled=false;ctx.drawImage(mask,(st.ox-map.mn[0])*map.s,(map.mx[1]-(st.oy+R*100))*map.s,W*100*map.s,R*100*map.s);};
 o.drawImage(base,0,0);paint(1,[0,0,0,255]);o.globalCompositeOperation='destination-in';place(o);
 paint(2,[30,120,105,85]);o.globalCompositeOperation='source-atop';place(o);o.globalCompositeOperation='source-over';
}
function seen(x,y){const col=Math.floor((x-st.ox)/100),row=Math.floor((y-st.oy)/100);
 for(let r=row-1;r<=row+1;r++)for(let k=col-1;k<=col+1;k++)if(r>=0&&r<R&&k>=0&&k<W&&cells[r*W+k])return true;return false;}
const scr=(x,y)=>[c.width/2+(x-cx)*zoom,c.height/2-(y-cy)*zoom];
function badge(x,y,color,text,r){g.fillStyle='#06101f';g.strokeStyle=color;g.lineWidth=r*.22;g.beginPath();g.roundRect(x-r,y-r,2*r,2*r,r*.35);g.fill();g.stroke();
 g.fillStyle=color;g.font=`bold ${r*(text.length>1?.95:1.3)}px -apple-system,sans-serif`;g.textAlign='center';g.textBaseline='middle';g.fillText(text,x,y);}
function drawIcon(ic){
 const[x,y]=scr(ic.x,ic.y);if(x<-60||y<-60||x>c.width+60||y>c.height+60)return;const r=Math.max(9,Math.min(26,110*zoom*devicePixelRatio*.6));
 if(ic.cat==='mapDoors'){const h=300*zoom,w=Math.max(4,55*zoom);
  [[ic.l,-w],[ic.r,0]].forEach(([id,dx])=>{const d=pick(DOOR,id);if(d){g.fillStyle=d[0];g.fillRect(x+dx,y-h/2,w,h);}});return;}
 if(ic.cat==='mapBlockages'){const d=pick(BLOCK,ic.id);if(d){g.fillStyle=d[0];const w=Math.max(6,90*zoom),h=300*zoom;g.fillRect(x-w/2,y-h/2,w,h);}return;}
 const it=pick(ITEM,ic.id)||pick(SPOT,ic.id);
 if(it){badge(x,y,ic.id.startsWith('Disabled')?'#667':it[0],it[1],r);return;}
 if(ic.cat==='mapItems')badge(x,y,'#ffffff','●',r*.8);
 else if(ic.cat==='mapBosses')badge(x,y,'#ff4040','☠',r);
 else if(ic.cat==='mapCentralUnits')badge(x,y,'#ff60a0','C',r);
}
function frame(){
 if(c.width!==Math.round(innerWidth*devicePixelRatio)||c.height!==Math.round(innerHeight*devicePixelRatio)){c.width=Math.round(innerWidth*devicePixelRatio);c.height=Math.round(innerHeight*devicePixelRatio);}
 g.clearRect(0,0,c.width,c.height);
 if(st.ok){if(dirty){compose();dirty=false;}
  if(Math.hypot(st.x-sx,st.y-sy)>2000){sx=st.x;sy=st.y;}else{sx+=(st.x-sx)*.45;sy+=(st.y-sy)*.45;}
  if(follow){cx=sx;cy=sy;}
  g.imageSmoothingEnabled=true;
  if(map){const[x,y]=scr(map.mn[0],map.mx[1]);g.drawImage(shown,x,y,shown.width/map.s*zoom,shown.height/map.s*zoom);
   for(const ic of icons)if(seen(ic.x,ic.y))drawIcon(ic);}
  else{g.fillStyle='#1d4f8c';for(let i=0;i<W*R;i++)if(cells[i]){const[x,y]=scr(st.ox+(i%W)*100,st.oy+((i/W|0)+1)*100);g.fillRect(x,y,100*zoom+1,100*zoom+1);}}
  const[x,y]=scr(sx,sy+100),r=Math.max(7,90*zoom);g.fillStyle='#ffb020';g.strokeStyle='#fff';g.lineWidth=2;g.beginPath();g.arc(x,y,r*(1+.12*Math.sin(Date.now()/200)),0,7);g.fill();g.stroke();}
 requestAnimationFrame(frame);
}
async function switchArea(a){map=null;icons=[];cells.fill(0);dirty=true;note='harita yükleniyor';
 try{const buf=await loadFile(`maps/levels/c10_samus/${a}/${a}.bmmap`);if(a!==area)return;map=prepare(parseBmmap(buf));note='';dirty=true;}
 catch(e){note=e.message;}}
function status(){$('s').textContent=st.ok?st.area+(st.build?'':' (sürüm uyuşmuyor!)')+(note?' · '+note:''):(st.msg||'Switch bağlantısı yok');}
const es=new EventSource('/events');
es.onmessage=e=>{st=JSON.parse(e.data);if(st.ok&&st.area!==area){area=st.area;switchArea(area);}status();};
es.onerror=()=>{st={ok:false};status();};
async function cellsLoop(){try{const b=new Uint8Array(await(await fetch('/map',{cache:'no-store'})).arrayBuffer());
 let i=0;for(let p=0;p+2<b.length;p+=3){const n=b[p]|b[p+1]<<8;cells.fill(b[p+2],i,i+n);i+=n;}dirty=true;}catch(e){}setTimeout(cellsLoop,700);}
/* ---- dokunma ---- */
const pts=new Map();let moved=0;
c.onpointerdown=e=>{pts.set(e.pointerId,[e.clientX,e.clientY]);moved=0;c.setPointerCapture(e.pointerId);};
c.onpointermove=e=>{const o=pts.get(e.pointerId);if(!o)return;const n=[e.clientX,e.clientY];
 if(pts.size===1){const dx=n[0]-o[0],dy=n[1]-o[1];moved+=Math.abs(dx)+Math.abs(dy);if(moved>8){follow=false;cx-=dx*devicePixelRatio/zoom;cy+=dy*devicePixelRatio/zoom;}}
 else{const other=[...pts].find(q=>q[0]!==e.pointerId)[1],a=Math.hypot(o[0]-other[0],o[1]-other[1]),b=Math.hypot(n[0]-other[0],n[1]-other[1]);if(a>0)scale(b/a);moved=99;}
 pts.set(e.pointerId,n);};
c.onpointerup=c.onpointercancel=e=>{pts.delete(e.pointerId);if(moved>8||e.type!=='pointerup')return;
 const px=e.clientX*devicePixelRatio,py=e.clientY*devicePixelRatio;let best=null,bd=60;
 for(const ic of icons){if(!seen(ic.x,ic.y))continue;const[x,y]=scr(ic.x,ic.y),d=Math.hypot(x-px,y-py);if(d<bd){bd=d;best=ic;}}
 const i=$('i');if(!best){i.style.display='none';return;}
 const ids=best.cat==='mapDoors'?[best.l,best.r]:[best.id];
 i.textContent=[...new Set(ids.filter(Boolean).map(id=>{const d=pick(best.cat==='mapDoors'?DOOR:best.cat==='mapBlockages'?BLOCK:{...ITEM,...SPOT},id);return d?d[d.length-1]:id;}))].join(' / ');
 i.style.display='block';};
const scale=k=>zoom=Math.min(.6,Math.max(.02,zoom*k));
$('p').onclick=()=>scale(1.3);$('m').onclick=()=>scale(1/1.3);$('f').onclick=()=>follow=true;
cellsLoop();frame();
</script></body></html>
)HTML"
;
