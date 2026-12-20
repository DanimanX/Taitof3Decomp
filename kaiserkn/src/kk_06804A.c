/* ROM 0x06804A: scripted screen task: spawn sprites 0x6F..0x74, start a motion path and effect tasks, wait on the A5+0x67C2 flags, then end.
 * The table address is inside the first instruction (move.l #$2006f,d0 starts at 0x068048), so entry here runs ori.b #$6f,d2. */
#include "kk_auto.h"

/* 0x05DE70: initialise a motion-path slot (negative D0 path only). */
static int s5de70_06804A(const f3mem_t *m, f3regs_t *r)
{
    static const int list[9] = { 2, 3, 4, 5, 6, 8, 9, 10, 11 };
    uint32_t sp = r->a[7] - 40u, a0, a1;
    uint32_t i;

    if ((int32_t)r->d[0] >= 0)
        return -1;                                       /* 0x05DE7A (no capture reaches it yet) */
    r->a[7] = sp;                                        /* 0x05DE70 movem.l d2-d6/a0-a4,-(a7) */
    for (i = 0; i < 5u; i++)
        wr32(m, sp + i * 4u, r->d[list[i]]);
    for (i = 0; i < 5u; i++)
        wr32(m, sp + 20u + i * 4u, r->a[i]);

    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFu) * 4u));    /* 0x05DE84..0x05DE8A */
    a0 = rd32(m, 0x0005E07Au + (uint16_t)r->d[0]);                      /* 0x05DE8C */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x05DE94 */
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFu) * 4u));    /* 0x05DE96..0x05DE9C */
    a1 = rd32(m, 0x0005E0BAu + (uint16_t)r->d[0]);                      /* 0x05DE9E */
    wr32(m, a0, a1);                                                    /* 0x05DEA6 */
    wr32(m, a0 + 6u, 0u);
    wr32(m, a0 + 10u, 0u);
    a1 = rd32(m, a1);                                                   /* 0x05DEB8 */
    wr8(m, a0 + 4u, rd8(m, a1 + 6u));
    wr8(m, a0 + 5u, rd8(m, a1 + 12u));
    wr16(m, a0 + 14u, rd16(m, a1 + 2u));
    r->d[0] = set_word(r->d[0], rd16(m, a1 + 2u));                      /* 0x05DECC */
    r->a[0] = a0;
    r->a[1] = a1;
    push_long(m, r, 0x0005DED6u);                                       /* 0x05DED0 jsr $5e04c.l */
    if (Kk_05E04C(m, r) < 0)
        return -1;
    wr32(m, a0 + 6u, rd32(m, r->a[5] + 0x67B2u));                       /* 0x05DED6 */
    wr32(m, a0 + 10u, rd32(m, r->a[5] + 0x67B6u));                      /* 0x05DEDC */

    for (i = 0; i < 5u; i++)
        r->d[list[i]] = rd32(m, sp + i * 4u);            /* 0x05DE7E */
    for (i = 0; i < 5u; i++)
        r->a[i] = rd32(m, sp + 20u + i * 4u);
    r->a[7] = sp + 44u;                                  /* 0x05DE82 rts */
    return 0;
}

static int effect_06804A(const f3mem_t *m, f3regs_t *r, uint32_t arg, uint32_t ret)
{
    push_long(m, r, arg);                                /* move.l #arg,-(a7) */
    push_word(m, r, 0x2Bu);                              /* move.w #$2b,-(a7) */
    push_long(m, r, ret);                                /* jsr $c56.w */
    if (Kk_000C56(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                       /* addq.l #$6,a7 */
    return 0;
}

static int sprite_06804A(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, ret);                                /* jsr $5fb48.l */
    return Kk_05FB48(m, r);
}

static int yield_06804A(const f3mem_t *m, f3regs_t *r, uint32_t resume)
{
    push_word(m, r, 1u);                                 /* move.w #$1,-(a7) */
    push_long(m, r, resume);                             /* jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

int Kk_06804A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t i;
    uint16_t n;

    switch (r->pc) {
    case 0x06804Au: goto L_6804A;
    case 0x0680C4u: goto L_680C4;
    case 0x068122u: goto L_68122;
    case 0x068140u: goto L_68140;
    default: return -1;
    }

L_6804A:
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(r->d[2] | 0x6Fu);  /* 0x06804A ori.b #$6f,d2 */
    if (sprite_06804A(m, r, 0x00068054u) < 0) return -1;             /* 0x06804E */
    for (i = 0; i < 5u; i++) {                                       /* 0x068054..0x06808A */
        r->d[0] = ((i + 3u) << 16) | (0x70u + i);
        if (sprite_06804A(m, r, 0x00068060u + i * 0x0Cu) < 0) return -1;
    }
    wr32(m, a5 + 0x6A48u, 0u);                                       /* 0x068090 */
    wr32(m, a5 + 0x6A4Cu, 0u);                                       /* 0x068098 */
    r->d[0] = 0xFF100001u;                                           /* 0x0680A0 */
    push_long(m, r, 0x000680ACu);                                    /* 0x0680A6 jsr $5de70.l */
    if (s5de70_06804A(m, r) < 0) return -1;
    if (effect_06804A(m, r, 0x00064050u, 0x000680BAu) < 0) return -1; /* 0x0680AC */
L_680BC:
    return yield_06804A(m, r, 0x000680C4u);                          /* 0x0680BC */

L_680C4:
    r->a[7] += 2u;                                                   /* 0x0680C4 */
    if (rd8(m, a5 + 0x67C2u) & 0x40u)                                /* 0x0680C6 */
        goto L_680BC;
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x40u));   /* 0x0680D0 */
    if (effect_06804A(m, r, 0x000683E8u, 0x000680E4u) < 0) return -1; /* 0x0680D6 */
    if (effect_06804A(m, r, 0x00068318u, 0x000680F4u) < 0) return -1; /* 0x0680E6 */
    if (effect_06804A(m, r, 0x00068366u, 0x00068104u) < 0) return -1; /* 0x0680F6 */
    if (effect_06804A(m, r, 0x000682C2u, 0x00068114u) < 0) return -1; /* 0x068106 */
    r->d[0] = set_word(r->d[0], 0x8Bu);                              /* 0x068116 */
L_6811A:
    return yield_06804A(m, r, 0x00068122u);                          /* 0x06811A */

L_68122:
    r->a[7] += 2u;                                                   /* 0x068122 */
    n = (uint16_t)(r->d[0] - 1u);                                    /* 0x068124 dbra d0 */
    r->d[0] = set_word(r->d[0], n);
    if (n != 0xFFFFu)
        goto L_6811A;
    if (effect_06804A(m, r, 0x00064074u, 0x00068136u) < 0) return -1; /* 0x068128 */
L_68138:
    return yield_06804A(m, r, 0x00068140u);                          /* 0x068138 */

L_68140:
    r->a[7] += 2u;                                                   /* 0x068140 */
    if (rd8(m, a5 + 0x67C2u) & 0x20u)                                /* 0x068142 */
        goto L_68138;
    push_word(m, r, 0x2Bu);                                          /* 0x06814A */
    push_long(m, r, 0x00068152u);                                    /*0x06814E jsr $b56.w (never returns) */
    r->pc = 0x00000B56u;
    return 0;
}
