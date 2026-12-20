// Loaded in front of the cluster's Launcher (LD_PRELOAD). Launcher itself is not modified.
//  1. Registers /etc/theme/theme.rcc just before Launcher's own resources, so the theme's files are found first.
//  2. For layouts the theme replaces (listed in /etc/theme/layouts.txt), hides Launcher's compiled copy.
//  3. Supplies extra compiled layouts (the 6WB style) from /etc/theme/units.bin.
// If any theme file is missing or malformed, it does nothing and the original interface is shown.
#include <dlfcn.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#define DIR "/etc/theme/"
typedef unsigned char u8; typedef unsigned int u32;
typedef bool (*RegisterData)(int, const u8*, const u8*, const u8*);
typedef int (*QmlRegister)(int, void*);
struct QStr { struct D { int ref, size; u32 alloc; long offset; } *d; ~QStr() {} }; // Qt 5 QString layout; never freed (a few bytes per layout)
typedef QStr (*UrlPath)(const void*, int);
typedef const void* (*Lookup)(const void*);
struct Hook { int version; Lookup fn; };

static const u8* mapFile(const char* name, size_t* size) {
    int f = open(name, O_RDONLY | O_CLOEXEC); if (f < 0) return 0;
    struct stat s; void* p = MAP_FAILED;
    if (!fstat(f, &s) && s.st_size > 0) p = mmap(0, s.st_size, PROT_READ, MAP_PRIVATE, f, 0);
    close(f); if (p == MAP_FAILED) return 0;
    *size = s.st_size; return (const u8*)p;
}
static u32 be(const u8* p) { return (u32)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }

static bool active; static const char* layouts; static size_t layoutsSize;
// units.bin: "JLYUNIT1", count, then per layout { path offset, path length, data offset, data size }, all little endian
struct Entry { u32 path, pathSize, data, dataSize; };
struct Unit { const void* data; void* a; void* b; };
static const u8* units; static size_t unitsSize; static u32 unitCount; static Unit* served;
static void loadUnits() {
    size_t n = 0; const u8* f = mapFile(DIR "units.bin", &n); if (!f || n < 16 || memcmp(f, "JLYUNIT1", 8)) return;
    u32 c = *(const u32*)(f + 8); if (!c || c > 2000 || 16 + (size_t)c * sizeof(Entry) > n) return;
    const Entry* e = (const Entry*)(f + 16);
    for (u32 i = 0; i < c; i++)
        if ((size_t)e[i].path + e[i].pathSize > n || (size_t)e[i].data + e[i].dataSize > n || e[i].data % 16 || e[i].dataSize < 128 || memcmp(f + e[i].data, "qv4cdata", 8)) return;
    void* m = mmap(0, c * sizeof(Unit), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0); if (m == MAP_FAILED) return;
    served = (Unit*)m; for (u32 i = 0; i < c; i++) { served[i].data = f + e[i].data; served[i].a = served[i].b = 0; }
    units = f; unitsSize = n; unitCount = c;
}
static void loadTheme(RegisterData reg) {
    size_t n = 0; const u8* r = mapFile(DIR "theme.rcc", &n);
    if (!r || n < 24 || memcmp(r, "qres", 4)) return;
    u32 v = be(r + 4), tree = be(r + 8), data = be(r + 12), names = be(r + 16);
    if (v < 1 || v > 3 || tree >= n || data >= n || names >= n) return;
    if (!reg(v, r + tree, r + names, r + data)) return;
    layouts = (const char*)mapFile(DIR "layouts.txt", &layoutsSize); loadUnits(); active = true;
}
extern "C" __attribute__((constructor)) void jlytheme_init() { unsetenv("LD_PRELOAD"); } // keep it out of programs Launcher starts

extern "C" __attribute__((visibility("default"))) bool hookRegisterData(int v, const u8* t, const u8* n, const u8* d) asm("_Z21qRegisterResourceDataiPKhS0_S0_");
bool hookRegisterData(int v, const u8* t, const u8* n, const u8* d) {
    static RegisterData real; 
    if (!real) { real = (RegisterData)dlsym(RTLD_NEXT, "_Z21qRegisterResourceDataiPKhS0_S0_"); if (!real) return false; loadTheme(real); }
    return real(v, t, n, d);
}

static Lookup launcherLookup; static UrlPath urlPath;
static bool same(const unsigned short* c, int len, const char* t, size_t n) { if ((size_t)len != n || !len) return false; for (int k = 0; k < len; k++) if (c[k] != (u8)t[k]) return false; return true; }
static bool themed(const unsigned short* c, int len) {
    for (size_t i = 0; i < layoutsSize;) { // one path per line
        size_t e = i; while (e < layoutsSize && layouts[e] != '\n') e++;
        if (same(c, len, layouts + i, e - i)) return true;
        i = e + 1;
    }
    return false;
}
static const void* filteredLookup(const void* url) {
    QStr s = urlPath(url, 0); if (!s.d) return launcherLookup(url);
    const unsigned short* c = (const unsigned short*)((const char*)s.d + s.d->offset); int len = s.d->size;
    if (themed(c, len)) return 0;
    const Entry* e = (const Entry*)(units + 16);
    for (u32 i = 0; i < unitCount; i++) if (same(c, len, (const char*)units + e[i].path, e[i].pathSize)) return served + i;
    return launcherLookup(url);
}

extern "C" __attribute__((visibility("default"))) int hookQmlRegister(int type, void* data) asm("_ZN11QQmlPrivate11qmlregisterENS_16RegistrationTypeEPv");
int hookQmlRegister(int type, void* data) {
    static QmlRegister real;
    if (!real) real = (QmlRegister)dlsym(RTLD_NEXT, "_ZN11QQmlPrivate11qmlregisterENS_16RegistrationTypeEPv");
    if (!real) return -1;
    const int UnitCacheHook = 6; // QQmlPrivate::QmlUnitCacheHookRegistration in Qt 5.14.2
    if (type == UnitCacheHook && active && (layouts || unitCount) && !launcherLookup) {
        urlPath = (UrlPath)dlsym(RTLD_DEFAULT, "_ZNK4QUrl4pathE6QFlagsINS_25ComponentFormattingOptionEE");
        if (urlPath) { Hook h = *(Hook*)data; launcherLookup = h.fn; h.fn = filteredLookup; return real(type, &h); }
    }
    return real(type, data);
}
