
typedef unsigned int u32;

#define RAM32(a) (*(volatile u32*)(a))
static u32 s_head[8] __attribute__((aligned(32)));
static u32 s_dol[64] __attribute__((aligned(32)));
static u32 s_fst;
static int s_step = 0;

static void flush(u32 at, u32 n) {
    for (u32 a = at & ~31u; a < at + n; a += 32) __asm__ volatile("dcbf 0,%0; sync; icbi 0,%0" : : "r"(a));
    __asm__ volatile("sync; isync");
}

static int ask(void** dst, u32* size, u32* offset, u32 to, u32 n, u32 from) {
    n = (n + 31) & ~31u;
    for (u32 a = to; a < to + n; a += 32) __asm__ volatile("dcbi 0,%0" : : "r"(a));
    __asm__ volatile("sync");
    *dst = (void*)to; *size = n; *offset = from;
    return 1;
}
static void init(void (*report)(const char*, ...)) { s_step = 0; (void)report; }
static int next(void** dst, u32* size, u32* offset) {
    for (;;) {
        const int k = s_step++;
        if (k == 0) return ask(dst, size, offset, (u32)s_head, 32, 0x420);
        if (k == 1) {
            const u32 end = 0x80000000u | RAM32(0x80000028);
            RAM32(0x800000E8) = 0; RAM32(0x800000EC) = end;
            u32 top = RAM32(0x800000EC);
            if (top <= 0x81700000u || top > 0x81800000u) top = 0x81800000u;
            s_fst = (top - s_head[3]) & ~31u;
            RAM32(0x800000F0) = RAM32(0x80000028); RAM32(0x800000F4) = s_fst - 0x2000;
            return ask(dst, size, offset, s_fst - 0x2000, 0x2000, 0x440);
        }
        if (k == 2) {
            RAM32(0x80000034) = s_fst; RAM32(0x80000038) = s_fst; RAM32(0x8000003C) = s_head[3];
            return ask(dst, size, offset, s_fst, s_head[2], s_head[1]);
        }
        if (k == 3) return ask(dst, size, offset, (u32)s_dol, 256, s_head[0]);

        if (k < 4 + 18) {
            const int i = k - 4;
            if (!s_dol[36 + i]) continue;
            return ask(dst, size, offset, s_dol[18 + i], s_dol[36 + i], s_head[0] + s_dol[i]);
        }
        RAM32(0x80000020) = 0x0D15EA5E; RAM32(0x80000024) = 1;
        return 0;
    }
}
static void* entry(void) {
    for (int i = 0; i < 18; i++) if (s_dol[36 + i]) flush(s_dol[18 + i], s_dol[36 + i]);
    return (void*)s_dol[56];
}
__attribute__((section(".text.start"))) void start(void (**i)(void (*)(const char*, ...)), int (**m)(void**, u32*, u32*), void* (**e)(void)) {
    *i = init; *m = next; *e = entry;
}
