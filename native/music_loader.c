// Native library for the HM64 Custom Music mod.
//
// Enables the prebuilt .nrm to load .seq files from disk at runtime 
//
// Build:
//   Linux:   cc -shared -fPIC -O2 -fvisibility=hidden -o music_loader.so     music_loader.c
//   macOS:   cc -shared -fPIC -O2 -fvisibility=hidden -o music_loader.dylib  music_loader.c
//   Windows: cl /LD /O2 music_loader.c /Fe:music_loader.dll   (MSVC)
//        or  x86_64-w64-mingw32-gcc -shared -O2 -o music_loader.dll music_loader.c

#include "recomp_native.h"
#include <stdio.h>
#include <string.h>

#if defined(_WIN32)
#define EXPORT __declspec(dllexport)
#else
#define EXPORT __attribute__((visibility("default")))
#endif

EXPORT uint32_t recomp_api_version = 1;

static void read_cstr(uint8_t *rdram, gpr addr, char *out, int max) {

    int i;
    
    for (i = 0; i + 1 < max; i++) {
        char c = (char)MEM_BU(i, addr);
        if (c == '\0') break;
        out[i] = c;
    }
    
    out[i] = '\0';

}

static void join_dir(const char *nrm_path, const char *name, char *out, size_t outsz) {

    size_t cut = 0, i;
    int have_sep = 0;
    
    for (i = 0; nrm_path[i]; i++) {
        if (nrm_path[i] == '/' || nrm_path[i] == '\\') { cut = i; have_sep = 1; }
    }
    
    out[0] = '\0';
    
    if (have_sep) {
        size_t n = cut + 1;
        if (n >= outsz) n = outsz - 1;
        memcpy(out, nrm_path, n);
        out[n] = '\0';
    }
    
    strncat(out, name, outsz - strlen(out) - 1);

}

EXPORT void music_file_size(uint8_t *rdram, recomp_context *ctx) {
    
    char base[1024], name[256], path[1300];
    long sz = -1;
    FILE *f;
    
    read_cstr(rdram, ctx->r4, base, sizeof base);
    read_cstr(rdram, ctx->r5, name, sizeof name);
    join_dir(base, name, path, sizeof path);
    
    f = fopen(path, "rb");
    
    if (f) {
        if (fseek(f, 0, SEEK_END) == 0) sz = ftell(f);
        fclose(f);
    }
    
    ctx->r2 = (gpr)(int32_t)sz;  // v0

}

EXPORT void music_load_file(uint8_t *rdram, recomp_context *ctx) {

    char base[1024], name[256], path[1300];
    gpr dst;
    int32_t max, n = 0, c;
    FILE *f;

    read_cstr(rdram, ctx->r4, base, sizeof base);
    read_cstr(rdram, ctx->r5, name, sizeof name);
    
    dst = ctx->r6;
    max = (int32_t)(uint32_t)ctx->r7;
    
    join_dir(base, name, path, sizeof path);
    
    f = fopen(path, "rb");
    
    if (!f) { 
        ctx->r2 = (gpr)(int32_t)-1; 
        return; 
    }
    
    while (n < max && (c = fgetc(f)) != EOF) {
        MEM_BU(n, dst) = (uint8_t)c;
        n++;
    }
    
    fclose(f);
    ctx->r2 = (gpr)(uint32_t)n;  // v0

}
