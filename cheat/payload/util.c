#include "devo.h"

// Freestanding libc replacements (no CRT in the payload image).

void* dv_memcpy(void* dst, const void* src, u64 n)
{
    u8* d = (u8*)dst;
    const u8* s = (const u8*)src;
    if (n >= 16)
    {
        // 8-byte aligned fast path where possible
        while (((u64)d & 7) && n) { *d++ = *s++; n--; }
        u64* d8 = (u64*)d; const u64* s8 = (const u64*)s;
        while (n >= 8) { *d8++ = *s8++; n -= 8; }
        d = (u8*)d8; s = (const u8*)s8;
    }
    while (n) { *d++ = *s++; n--; }
    return dst;
}

void* dv_memset(void* dst, int v, u64 n)
{
    u8* d = (u8*)dst;
    const u8 b = (u8)v;
    if (n >= 16)
    {
        while (((u64)d & 7) && n) { *d++ = b; n--; }
        u64 v8 = b; v8 |= v8 << 8; v8 |= v8 << 16; v8 |= v8 << 32;
        u64* d8 = (u64*)d;
        while (n >= 8) { *d8++ = v8; n -= 8; }
        d = (u8*)d8;
    }
    while (n) { *d++ = b; n--; }
    return dst;
}

int dv_memcmp(const void* a, const void* b, u64 n)
{
    const u8* x = (const u8*)a;
    const u8* y = (const u8*)b;
    for (u64 i = 0; i < n; i++)
    {
        if (x[i] != y[i]) return x[i] < y[i] ? -1 : 1;
    }
    return 0;
}

void* dv_memmove(void* dst, const void* src, u64 n)
{
    u8* d = (u8*)dst;
    const u8* s = (const u8*)src;
    if (d == s || n == 0) return dst;
    if (d < s) return dv_memcpy(dst, src, n);
    for (u64 i = n; i > 0; i--) d[i-1] = s[i-1];
    return dst;
}

u64 dv_ascii_len(const char* s, u64 cap)
{
    u64 n = 0;
    while (n < cap && s[n]) n++;
    return n;
}

static char dv_lower(char c)
{
    if (c >= 'A' && c <= 'Z') return (char)(c + 32);
    return c;
}

int dv_ieq_ascii(const char* a, const char* b, u64 cap)
{
    for (u64 i = 0; i < cap; i++)
    {
        char x = dv_lower(a[i]);
        char y = dv_lower(b[i]);
        if (x != y) return 0;
        if (!x) return 1;
    }
    return 1;
}

u64 dv_wto_ascii(const wchar_t* w, char* out, u64 cap)
{
    u64 n = 0;
    while (n < cap && w[n])
    {
        wchar_t c = w[n];
        out[n] = (c < 128) ? (char)dv_lower((char)c) : '?';
        n++;
    }
    if (n < cap) out[n] = 0;
    return n;
}

int dv_ieq_ascii_wide(const wchar_t* w, const char* ascii, u64 asciiCap)
{
    for (u64 i = 0; i < asciiCap; i++)
    {
        char y = dv_lower(ascii[i]);
        char x = (w[i] < 128) ? dv_lower((char)w[i]) : '?';
        if (x != y) return 0;
        if (!x) return 1;
    }
    return 1;
}
