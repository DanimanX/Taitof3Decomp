/* ROM 0x00349A: coin and service switch polling step (mode 1): updates coin chutes 1 & 2 (0x003662, 0x00369A), service switch (0x003742), coin meters (0x0037E4, 0x003830), and lockout flags (0x003914). */
#include "gl_auto.h"

/* ROM 0x003A50: coin chute 1 jam timer; clears -$5D70(A5) when -$5D86(A5) != 2. */
static int sGl_003A50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x5D86u) == 2u) {          /* 0x003A50..0x003A56 (no capture reaches it yet, not counted) */
        return -1;
    }
    wr8(m, a5 - 0x5D70u, 0u);                   /* 0x003A68 clr.b -$5d70(a5) */
    r->a[7] += 4u;                              /* 0x003A6C rts */
    return 0;
}

/* ROM 0x003662: coin chute 1 handler (early exit path when -$5D86(A5) != 0). */
static int sGl_003662(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x00003666u);               /* 0x003662 jsr $3a50(pc) */
    if (sGl_003A50(m, r) < 0) {
        return -1;
    }
    if (rd16(m, a5 - 0x5D86u) == 0u) {          /* 0x00366E (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                              /* 0x003698 rts */
    return 0;
}

/* ROM 0x003A6E: coin chute 2 jam timer; clears -$5D6F(A5) when -$5D84(A5) != 2. */
static int sGl_003A6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x5D84u) == 2u) {          /* 0x003A6E..0x003A74 (no capture reaches it yet, not counted) */
        return -1;
    }
    wr8(m, a5 - 0x5D6Fu, 0u);                   /* 0x003A86 clr.b -$5d6f(a5) */
    r->a[7] += 4u;                              /* 0x003A8A rts */
    return 0;
}

/* ROM 0x00369A: coin chute 2 handler (early exit path when -$5D84(A5) != 0). */
static int sGl_00369A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0000369Eu);               /* 0x00369A jsr $3a6e(pc) */
    if (sGl_003A6E(m, r) < 0) {
        return -1;
    }
    if (rd16(m, a5 - 0x5D84u) == 0u) {          /* 0x0036A6 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                              /* 0x0036D0 rts */
    return 0;
}

/* ROM 0x003742: service switch credit 1 handler (idle path when -$5D7E(A5) != 0). */
static int sGl_003742(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[5] - 0x5D7Eu) == 0u) {     /* 0x00374A (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                              /* 0x003760 rts */
    return 0;
}

/* ROM 0x0037E4: coin meter 1 pulse driver (idle path when -$5D6C(A5) == 0). */
static int sGl_0037E4(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] - 0x5D6Cu) != 0u) {      /* 0x0037EA (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                              /* 0x00382E rts */
    return 0;
}

/* ROM 0x003830: coin meter 2 pulse driver (idle path when -$5D6B(A5) == 0). */
static int sGl_003830(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] - 0x5D6Bu) != 0u) {      /* 0x003836 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                              /* 0x00387A rts */
    return 0;
}

/* ROM 0x003914: update coin lockout bits 0 and 1 of -$5D87(A5) based on whether (A2) < 9. */
static int sGl_003914(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t flags = rd8(m, a5 - 0x5D87u);

    if (rd16(m, r->a[2]) < 9u) {                /* 0x003914..0x003918 cmpi.w #$9, (a2) ; bcs */
        flags |= 0x03u;                         /* 0x003928..0x00392E bset #0, bset #1 */
    } else {                                    /* 0x00391A (no capture reaches it yet, not counted) */
        flags &= (uint8_t)~0x03u;
    }
    wr8(m, a5 - 0x5D87u, flags);
    r->a[7] += 4u;                              /* 0x003926 / 0x003934 rts */
    return 0;
}

int Gl_00349A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[2] = a5 - 0x5D9Cu;                     /* 0x00349A */
    r->a[3] = a5 - 0x5D78u;                     /* 0x00349E */
    r->a[4] = a5 - 0x5D94u;                     /* 0x0034A2 */
    push_long(m, r, 0x000034AAu);               /* 0x0034A6 jsr $3662(pc) */
    if (sGl_003662(m, r) < 0) {
        return -1;
    }

    if (rd16(m, a5 - 0x5D5Cu) == 2u) {          /* 0x0034AA..0x0034B0 (no capture reaches it yet, not counted) */
        r->a[2] = a5 - 0x5D9Cu;                 /* 0x0034C4 */
        r->a[3] = a5 - 0x5D78u;                 /* 0x0034C8 */
        r->a[4] = a5 - 0x5D94u;                 /* 0x0034CC */
        push_long(m, r, 0x000034D4u);           /* 0x0034D0 jsr $369a(pc) */
        if (sGl_00369A(m, r) < 0) {
            return -1;
        }
    } else {
        r->a[2] = a5 - 0x5D9Cu;                 /* 0x0034B2 */
        r->a[3] = a5 - 0x5D76u;                 /* 0x0034B6 */
        r->a[4] = a5 - 0x5D90u;                 /* 0x0034BA */
        push_long(m, r, 0x000034C2u);           /* 0x0034BE jsr $369a(pc) */
        if (sGl_00369A(m, r) < 0) {
            return -1;
        }
    }

    push_long(m, r, 0x000034D8u);               /* 0x0034D4 jsr $3742(pc) */
    if (sGl_003742(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x000034DCu);               /* 0x0034D8 jsr $37e4(pc) */
    if (sGl_0037E4(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x000034E0u);               /* 0x0034DC jsr $3830(pc) */
    if (sGl_003830(m, r) < 0) {
        return -1;
    }

    r->a[2] = a5 - 0x5D9Cu;                     /* 0x0034E0 */
    push_long(m, r, 0x000034E8u);               /* 0x0034E4 jsr $3914(pc) */
    sGl_003914(m, r);

    r->a[7] += 4u;                              /* 0x0034E8 rts */
    return 0;
}
