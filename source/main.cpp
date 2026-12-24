// Dread Map: Metroid Dread 2.1.0 canli harita sunucusu (http://SWITCH_IP:8080)
// Bellek adresleri: catmona/eden-duo-companions (GPL-3.0)
#include <switch.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <unistd.h>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <string>
#include <unordered_map>
#include <netinet/tcp.h>
#include "page.h"
#ifndef DATA_DIR
#define DATA_DIR "sdmc:/config/dreadmap/"
#endif

extern "C" {
u32 __nx_applet_type = AppletType_None;
u32 __nx_fs_num_sessions = 1;


void __libnx_initheap(void) {
    static u8 heap[0x180000];
    extern char *fake_heap_start, *fake_heap_end;
    fake_heap_start = (char*)heap;
    fake_heap_end = (char*)heap + sizeof(heap);
}

void __appInit(void) {
    if (R_FAILED(smInitialize())) diagAbortWithResult(MAKERESULT(Module_Libnx, LibnxError_InitFail_SM));
    if (R_SUCCEEDED(setsysInitialize())) {
        SetSysFirmwareVersion fw;
        if (R_SUCCEEDED(setsysGetFirmwareVersion(&fw)))
            hosversionSet(MAKEHOSVERSION(fw.major, fw.minor, fw.micro));
        setsysExit();
    }
    SocketInitConfig cfg = {};
    cfg.tcp_tx_buf_size = 0x8000;
    cfg.tcp_rx_buf_size = 0x4000;
    cfg.tcp_tx_buf_max_size = 0x10000;
    cfg.tcp_rx_buf_max_size = 0x10000;
    cfg.udp_tx_buf_size = 0x2400;
    cfg.udp_rx_buf_size = 0xA500;
    cfg.sb_efficiency = 2;
    cfg.num_bsd_sessions = 3;
    cfg.bsd_service_type = BsdServiceType_User;
    if (R_SUCCEEDED(fsInitialize())) fsdevMountSdmc();
    Result rc = socketInitialize(&cfg);
    if (R_FAILED(rc)) diagAbortWithResult(rc);
}

void __appExit(void) {
    socketExit();
    fsdevUnmountAll();
    fsExit();
    smExit();
}
}

// ---- Atmosphere dmnt:cht ----
struct Extents { u64 base, size; };
struct CheatMeta {
    u64 process_id, program_id;
    Extents main_nso, heap, alias, aslr;
    u8 build_id[0x20];
};
static Service g_cht;

// Sadece Dread calisiyorsa baglan; diger oyunlara dokunma
static bool dreadRunning() {
    u64 pid = 0, program = 0;
    return R_SUCCEEDED(pmdmntGetApplicationProcessId(&pid)) &&
           R_SUCCEEDED(pminfoGetProgramId(&program, pid)) && program == 0x010093801237C000ULL;
}

static Result chtOpen() { return serviceDispatch(&g_cht, 65003); }
static Result chtMeta(CheatMeta* m) { return serviceDispatchOut(&g_cht, 65002, *m); }
static bool chtRead(u64 addr, void* out, u64 size) {
    const struct { u64 address, size; } in = { addr, size };
    return R_SUCCEEDED(serviceDispatchIn(&g_cht, 65102, in,
        .buffer_attrs = { SfBufferAttr_HipcMapAlias | SfBufferAttr_Out },
        .buffers = { { out, size } }));
}

// ---- Oyun okuma ----
constexpr u64 TITLE_ID = 0x010093801237C000ULL;
constexpr int COLS = 650, ROWS = 300, STRIDE = 0x48;
static const u8 BUILD_ID[8] = { 0x64, 0x67, 0x61, 0xF6, 0x43, 0xAF, 0xEB, 0xB3 };

static u8 g_cells[COLS * ROWS];          // 0 bilinmiyor, 1 goruldu, 2 gezildi
static u8 g_row[COLS * STRIDE];
static u8 g_rle[COLS * ROWS * 3 / 4];
static bool g_ok = false, g_build = false;
static char g_area[48] = "";
static const char* g_msg = "Oyun bekleniyor";
static float g_x, g_y, g_ox, g_oy;
static u64 g_grid = 0, g_game = 0;
static int g_next = 0;

static bool ptr(u64 addr, u64* out) {
    return addr > 0x1000 && chtRead(addr, out, 8) && *out > 0x1000;
}

static void readRow(u64 grid, int row) {
    if (row < 0 || row >= ROWS) return;
    if (!chtRead(grid + 0x118 + (u64)row * COLS * STRIDE, g_row, sizeof(g_row))) return;
    for (int c = 0; c < COLS; c++) {
        u8 s = g_row[c * STRIDE + 8];
        g_cells[row * COLS + c] = s <= 1 ? 0 : (s >= 6 ? 2 : 1);
    }
}

static void poll() {
    g_ok = false;
    g_grid = 0;
    CheatMeta m = {};
    if (!dreadRunning() || R_FAILED(chtOpen()) || R_FAILED(chtMeta(&m)) || m.program_id != TITLE_ID) {
        g_msg = "Metroid Dread bekleniyor";
        return;
    }
    g_build = memcmp(m.build_id, BUILD_ID, sizeof(BUILD_ID)) == 0;
    u64 holder, game, grid, sid, name;
    if (!ptr(m.main_nso.base + 0x1CBA088, &holder) || !ptr(holder, &game) || !ptr(game + 0x2228, &grid)) {
        g_msg = "Harita hazir degil (kayit dosyasini yukle)";
        return;
    }
    char area[48] = {};
    if (!ptr(grid + 0x110, &sid) || !ptr(sid + 0x10, &name) || !chtRead(name, area, sizeof(area) - 1)) {
        g_msg = "Bolge okunamadi";
        return;
    }
    for (char* p = area; *p; p++)
        if (*p < 32 || *p >= 127 || *p == '"' || *p == '\\') { g_msg = "Bolge adi gecersiz"; return; }

    struct { float x, y; } origin, pos;
    if (!chtRead(grid + 0x118, &origin, 8) || !chtRead(grid + 0xD63D6C + 0x0C, &pos, 8) ||
        !std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(origin.x) || !std::isfinite(origin.y) ||
        fabsf(pos.x) > 1e7f || fabsf(pos.y) > 1e7f) {
        g_msg = "Konum okunamadi";
        return;
    }
    if (strcmp(area, g_area) != 0) {
        strcpy(g_area, area);
        memset(g_cells, 0, sizeof(g_cells));
        g_next = 0;
    }
    g_x = pos.x;
    g_y = pos.y;
    g_ox = origin.x;
    g_oy = origin.y;
    g_grid = grid;
    g_game = game;
    g_ok = true;
}

// Oyuncunun cevresi ve haritanin geri kalani parca parca (hafif yuk)
static void pollCells() {
    if (!g_grid) return;
    float row = (g_y - g_oy) / 100.0f;
    int pr = (row >= 0 && row < ROWS) ? (int)row : 0;
    for (int r = pr - 2; r <= pr + 2; r++) readRow(g_grid, r);
    for (int i = 0; i < 6; i++) { readRow(g_grid, g_next); g_next = (g_next + 1) % ROWS; }
}

// ---- Alinan esyalar / acilan kapilar (oyunun blackboard'u) ----
// p: alindi, o: kapi acildi, v: henuz bulunmamis gizli esya
struct Prop { char kind; std::string actor; };
static std::unordered_map<u64, Prop> g_props;   // anahtar isaretcisi -> anlami
static std::string g_marks, g_building;
static char g_marksArea[48] = "";
static u32 g_propPos = 0;

static bool readName(u64 key, char* out, size_t size) {
    u64 p;
    memset(out, 0, size);
    if (!ptr(key + 0x10, &p)) return false;
    // isim kisa olabilir: kucuk parcalarla oku
    for (size_t i = 0; i + 16 < size; i += 16) {
        if (!chtRead(p + i, out + i, 16)) return i > 0;
        if (memchr(out + i, 0, 16)) return true;
    }
    return true;
}

static void scanMarks(u64 game) {
    if (strcmp(g_marksArea, g_area) != 0) {
        strcpy(g_marksArea, g_area);
        g_props.clear();
        g_marks.clear();
        g_building.clear();
        g_propPos = 0;
    }
    u32 sections = 0;
    u64 svals, skeys, section = 0;
    if (!chtRead(game + 0x968 + 0x18, &sections, 4) || sections == 0 || sections > 4096 ||
        !ptr(game + 0x968 + 0x08, &svals) || !ptr(game + 0x968 + 0x10, &skeys))
        return;
    char name[128];
    for (u32 i = 0; i < sections && !section; i++) {
        u64 key;
        if (ptr(skeys + i * 8, &key) && readName(key, name, sizeof(name)) && !strcmp(name, g_area))
            ptr(svals + i * 8, &section);
    }
    u32 count = 0;
    u64 pvals, pkeys;
    if (!section || !chtRead(section + 0x30, &count, 4) || count > 20000 ||
        !ptr(section + 0x20, &pvals) || !ptr(section + 0x28, &pkeys))
        return;
    static u64 keys[64];
    int fresh = 0;  // tur basina sinirli sayida yeni isim oku (konum akisi takilmasin)
    while (g_propPos < count && fresh < 80) {
        u32 n = count - g_propPos < 64 ? count - g_propPos : 64;
        if (!chtRead(pkeys + (u64)g_propPos * 8, keys, n * 8)) break;
        for (u32 j = 0; j < n; j++, g_propPos++) {
            auto it = g_props.find(keys[j]);
            if (it == g_props.end()) {
                if (g_props.size() >= 6000) g_props.clear();
                Prop prop = { 0, "" };
                if (readName(keys[j], name, sizeof(name))) {
                    static const struct { const char* suffix; char kind; } KINDS[] = {
                        { ":PICKABLE:PickedUp", 'p' }, { ":DOOR:Opened", 'o' }, { ":PICKABLE:Unveiled", 'v' } };
                    size_t len = strlen(name);
                    for (auto& k : KINDS) {
                        size_t s = strlen(k.suffix);
                        if (len > s && !strcmp(name + len - s, k.suffix)) prop = { k.kind, std::string(name, len - s) };
                    }
                }
                it = g_props.emplace(keys[j], prop).first;
                fresh++;
            }
            if (!it->second.kind) continue;
            u8 value = 0;
            if (!chtRead(pvals + (u64)(g_propPos) * 0x18, &value, 1)) continue;
            bool want = it->second.kind == 'v' ? value == 0 : value != 0;
            if (want && g_building.size() < 0x4000)
                g_building += std::string(1, it->second.kind) + " " + it->second.actor + "\n";
        }
    }
    if (g_propPos >= count) {
        g_marks = g_building;
        g_building.clear();
        g_propPos = 0;
    }
}

// ---- HTTP ----
static void sendAll(int fd, const void* data, size_t len) {
    const char* p = (const char*)data;
    while (len) {
        ssize_t n = send(fd, p, len, 0);
        if (n <= 0) return;
        p += n;
        len -= n;
    }
}

static void reply(int fd, const char* type, const void* body, size_t len) {
    char h[192];
    int n = snprintf(h, sizeof(h), "HTTP/1.1 200 OK\r\nContent-Type: %s\r\nContent-Length: %zu\r\n"
                     "Cache-Control: no-store\r\nConnection: close\r\n\r\n", type, len);
    sendAll(fd, h, n);
    sendAll(fd, body, len);
}

static size_t encodeMap() {
    size_t out = 0;
    int i = 0;
    while (i < COLS * ROWS && out + 3 <= sizeof(g_rle)) {
        u8 v = g_cells[i];
        int n = 1;
        while (i + n < COLS * ROWS && n < 0xFFFF && g_cells[i + n] == v) n++;
        g_rle[out++] = n & 0xFF;
        g_rle[out++] = n >> 8;
        g_rle[out++] = v;
        i += n;
    }
    return out;
}

static int stateJson(char* j, size_t size) {
    return g_ok
        ? snprintf(j, size, "{\"ok\":true,\"build\":%s,\"area\":\"%s\",\"x\":%.1f,\"y\":%.1f,\"ox\":%.1f,\"oy\":%.1f}",
                   g_build ? "true" : "false", g_area, g_x, g_y, g_ox, g_oy)
        : snprintf(j, size, "{\"ok\":false,\"msg\":\"%s\"}", g_msg);
}

// Surekli konum akisi (Server-Sent Events)
static int g_events = -1;

static void pushState() {
    if (g_events < 0) return;
    char j[256], m[288];
    stateJson(j, sizeof(j));
    int n = snprintf(m, sizeof(m), "data: %s\n\n", j);
    // Gonderilemiyorsa baglantiyi kapat; tarayici kendisi yeniden baglanir
    if (send(g_events, m, n, MSG_DONTWAIT) != n) {
        close(g_events);
        g_events = -1;
    }
}

// system.pkg parcalari (HTTP Range)
static void servePkg(int fd, const char* req, const char* path) {
    static char buf[0x4000];
    unsigned long long from = 0, to = 0;
    const char* r = strstr(req, "bytes=");
    FILE* f = fopen(path, "rb");
    if (!f || !r || sscanf(r, "bytes=%llu-%llu", &from, &to) != 2 || to < from ||
        to - from >= 0x1000000ULL || fseek(f, (long)from, SEEK_SET)) {
        const char* e = f ? "HTTP/1.1 416 Range Not Satisfiable\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"
                          : "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
        sendAll(fd, e, strlen(e));
        if (f) fclose(f);
        return;
    }
    size_t left = to - from + 1;
    fseek(f, 0, SEEK_END);
    long total = ftell(f);
    fseek(f, (long)from, SEEK_SET);
    int n = snprintf(buf, sizeof(buf), "HTTP/1.1 206 Partial Content\r\nContent-Type: application/octet-stream\r\n"
                     "Content-Length: %zu\r\nX-Size: %ld\r\nCache-Control: no-store\r\nConnection: close\r\n\r\n", left, total);
    sendAll(fd, buf, n);
    while (left) {
        size_t got = fread(buf, 1, left < sizeof(buf) ? left : sizeof(buf), f);
        if (!got) break;
        sendAll(fd, buf, got);
        left -= got;
    }
    fclose(f);
}

// true donerse baglanti acik kalir
static bool serve(int fd) {
    timeval tv = { 1, 0 };
    setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
    setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
    int one = 1;
    setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));
    char req[2048] = {};
    if (recv(fd, req, sizeof(req) - 1, 0) <= 0) return false;
    if (!strncmp(req, "GET /events", 11)) {
        const char* h = "HTTP/1.1 200 OK\r\nContent-Type: text/event-stream\r\nCache-Control: no-store\r\n\r\nretry: 500\n\n";
        sendAll(fd, h, strlen(h));
        if (g_events >= 0) close(g_events);
        g_events = fd;
        return true;
    }
    if (!strncmp(req, "GET /state", 10)) {
        char j[256];
        int n = stateJson(j, sizeof(j));
        reply(fd, "application/json", j, n);
    } else if (!strncmp(req, "GET /map", 8)) {
        size_t len = encodeMap();
        reply(fd, "application/octet-stream", g_rle, len);
    } else if (!strncmp(req, "GET /marks", 10)) {
        reply(fd, "text/plain", g_marks.data(), g_marks.size());
    } else if (!strncmp(req, "GET /icons", 10)) {
        servePkg(fd, req, DATA_DIR "icons.bctex");
    } else if (!strncmp(req, "GET /pkg", 8)) {
        servePkg(fd, req, DATA_DIR "system.pkg");
    } else {
        reply(fd, "text/html; charset=utf-8", PAGE, sizeof(PAGE) - 1);
    }
    return false;
}

static int listenSocket() {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) return -1;
    int one = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
    sockaddr_in a = {};
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = INADDR_ANY;
    a.sin_port = htons(8080);
    if (bind(fd, (sockaddr*)&a, sizeof(a)) || listen(fd, 4)) { close(fd); return -1; }
    return fd;
}

int main() {
    Result rc = pmdmntInitialize();
    if (R_SUCCEEDED(rc)) rc = pminfoInitialize();
    if (R_SUCCEEDED(rc)) rc = smGetService(&g_cht, "dmnt:cht");
    if (R_FAILED(rc)) diagAbortWithResult(rc);
    int server = -1;
    u64 last = 0, lastCells = 0;
    int errors = 0;
    while (true) {
        if (server < 0) {
            server = listenSocket();
            if (server < 0) { svcSleepThread(2'000'000'000ULL); continue; }
        }
        if (armTicksToNs(armGetSystemTick() - last) > 30'000'000ULL) {
            last = armGetSystemTick();
            poll();
            pushState();
            if (armTicksToNs(armGetSystemTick() - lastCells) > 100'000'000ULL) {
                lastCells = armGetSystemTick();
                pollCells();
                if (g_ok) scanMarks(g_game);
            }
        }
        fd_set set;
        FD_ZERO(&set);
        FD_SET(server, &set);
        timeval tv = { 0, 15000 };
        int n = select(server + 1, &set, nullptr, nullptr, &tv);
        int client = n > 0 ? accept(server, nullptr, nullptr) : -1;
        if (client >= 0) {
            if (!serve(client)) close(client);
            errors = 0;
        } else if (n != 0 && ++errors > 5) {  // uyku modundan sonra soketi yenile
            close(server);
            server = -1;
            errors = 0;
            svcSleepThread(1'000'000'000ULL);
        }
    }
}
