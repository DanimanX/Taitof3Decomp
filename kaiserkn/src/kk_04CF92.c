/* ROM 0x04CF92: multi-stage palette fade task (4 RAM regions scaled by D6=0..5 via 0x04D060 and queued for DMA via Kk_002C70), yielding via 0x000A86 and continuing at 0x04D024. */
#include "kk_auto.h"

static uint32_t fade_long(uint32_t d1, int level, uint32_t *out_d2)
{
    uint8_t d2 = 0u;
    int i;
    for (i = 0; i < 3; i++) {
        d2 = (uint8_t)d1;
        switch (level) {
        case 0:                                                    /* 0x04D176 */
            d2 >>= 4;
            d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d1 - d2);
            break;
        case 1:                                                    /* 0x04D14C */
            d2 >>= 3;
            d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d1 - d2);
            break;
        case 2:                                                    /* 0x04D116 */
            d2 >>= 3;
            d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d1 - d2);
            d2 >>= 1;
            d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d1 - d2);
            break;
        case 3:                                                    /* 0x04D0EC */
            d2 >>= 2;
            d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d1 - d2);
            break;
        case 4:                                                    /* 0x04D0B6 */
            d2 >>= 2;
            d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d1 - d2);
            d2 >>= 2;
            d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d1 - d2);
            break;
        case 5:                                                    /* 0x04D080 */
            d2 >>= 2;
            d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d1 - d2);
            d2 >>= 1;
            d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d1 - d2);
            break;
        default:
            break;
        }
        if (i < 2)
            d1 = (d1 >> 8) | (d1 << 24);                           /* ror.l #$8, d1 */
        else
            d1 = (d1 >> 16) | (d1 << 16);                          /* swap d1 */
    }
    *out_d2 = (*out_d2 & 0xFFFFFF00u) | d2;
    return d1;
}

/* ROM 0x002CC2: allocate a DMA slot at A5-0x28C and queue copy routine 0x002DB2 via Kk_002C70; returns 1 if queued (Z=1), 0 if full (Z=0). */
static int sKk_002CC2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret = rd32(m, r->a[7]);                               /* 0x002CC2 bsr.b $2c92 */
    (void)ret;
    push_long(m, r, r->a[1]);                                      /* 0x002C94 movem.l a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, 0x00002CC4u);                                  /* 0x002C98 move.l d1, -(a7) */
    {
        uint32_t a0 = r->a[5] - 0x028Cu;                           /* 0x002C9A lea.l -$28c(a5), a0 */
        uint16_t d1w = 0x000Fu;                                    /* 0x002C9E moveq #$f, d1 */
        int found = 0;
        for (;;) {
            if (rd32(m, a0) == 0u) {                               /* 0x002CA0..0x002CA2 tst.l (a0) ; beq.b $2cac */
                found = 1;
                break;
            }
            a0 += 0x12u;                                           /* 0x002CA4 lea.l $12(a0), a0 */
            d1w = (uint16_t)(d1w - 1u);                            /* 0x002CA8 dbra d1, $2ca0 */
            if (d1w == 0xFFFFu)
                break;
        }
        r->a[0] = a0;
        r->d[1] = d1w;
        r->a[7] += 4u;                                             /* 0x002CAC rts */
        if (!found) {                                              /* 0x002CC4 bne.b $2c8c */
            r->a[0] = rd32(m, r->a[7]);                            /* 0x002C8C movem.l (a7)+, a0-a1 */
            r->a[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 12u;                                        /* pop a0/a1 + rts */
            return 0;
        }
    }
    r->a[1] = 0x00002DB2u;                                         /* 0x002CC6 lea.l $2db2(pc), a1 */
    if (Kk_002C70(m, r) < 0)                                       /* 0x002CCA bra.w $2c70 */
        return -1;
    return 1;
}

/* ROM 0x04D060: scale (D0.w + 1) palette longs from A2 into A0 using level D6.w (0..5), then queue DMA to A1 via sKk_002CC2. */
static int sKk_04D060(const f3mem_t *m, f3regs_t *r)
{
    int level = (int)(int16_t)(uint16_t)r->d[6];                   /* 0x04D060 jmp ([$4d068, pc, d6.w*4]): one loop per level, see fade_long */
    uint32_t a3 = r->a[0];                                         /* lea.l (a0), a3 */
    uint32_t a2 = r->a[2];
    uint16_t d3w = (uint16_t)r->d[0];                              /* move.w d0, d3 */
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];

    if (level < 0 || level > 5)
        return -1; /* not counted: impossible, the fade level runs from 0 to 5 */
    for (;;) {
        d1 = rd32(m, a2);                                          /* move.l (a2)+, d1 */
        a2 += 4u;
        d1 = fade_long(d1, level, &d2);
        wr32(m, a3, d1);                                           /* move.l d1, (a3)+ */
        a3 += 4u;
        d3w = (uint16_t)(d3w - 1u);                                /* dbra d3, loop */
        if (d3w == 0xFFFFu)
            break;
    }
    r->a[2] = a2;
    r->a[3] = a3;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;

    r->d[0] = (uint32_t)(uint16_t)r->d[0];                         /* 0x04D19C..0x04D1A0 swap/clr.w/swap d0 */
    push_long(m, r, 0x0004D1A6u);                                  /* 0x04D1A2 jsr $2cc2.w */
    {
        int q = sKk_002CC2(m, r);
        if (q < 0)
            return -1;
        if (q == 0) {
            push_word(m, r, 0x0001u);                              /* 0x04D1A8 move.w #$1, -(a7) */
            push_long(m, r, 0x0004D1B0u);                          /* 0x04D1AC jsr $a86.w: the task goes on in Kk_04D176 at 0x04D1B0 */
            r->pc = 0x00000A86u;
            return 1;
        }
    }
    r->a[7] += 4u;                                                 /* 0x04D1B4 rts */
    return 0;
}

int Kk_04CF92(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    switch (r->pc) {
    case 0x04CF92u: goto L_04CF92;
    case 0x04CFB8u: goto L_04CFB8;
    case 0x04CFE4u: goto L_04CFE4;
    case 0x04CFACu: goto L_04CFAC;
    case 0x04CFD8u: goto L_04CFD8;
    case 0x04D004u: goto L_04D004;
    case 0x04D022u: goto L_04D022;
    default: return -1;
    }

L_04CF92:
    r->a[1] = 0x00443800u;                                         /* 0x04CF92 lea.l $443800.l, a1 */
    r->a[0] = 0x0041C550u;                                         /* 0x04CF98 lea.l $41c550.l, a0 */
    r->a[2] = 0x0041AD50u;                                         /* 0x04CF9E lea.l $41ad50.l, a2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x01FFu;                   /* 0x04CFA4 move.w #$1ff, d0 */
    push_long(m, r, 0x0004CFACu);                                  /* 0x04CFA8 jsr $4d060(pc) */
    {
        const int k = sKk_04D060(m, r);
        if (k != 0) return k < 0 ? -1 : 0;                         /* 1: the DMA table is full, the task waits one frame */
    }
L_04CFAC:
    d0w = rd16(m, r->a[0]);                                        /* 0x04CFAC move.w (a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (d0w == 0u)                                                 /* 0x04CFAE beq.b $4cfbe */
        goto L_04CFBE;

L_04CFB0:
    push_word(m, r, 1u);                                           /* 0x04CFB0 move.w #$1, -(a7) */
    push_long(m, r, 0x0004CFB8u);                                  /* 0x04CFB4 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04CFB8:
    r->a[7] += 2u;                                                 /* 0x04CFB8 addq.l #$2, a7 */
    if ((uint16_t)r->d[0] == rd16(m, r->a[0]))                     /* 0x04CFBA..0x04CFBC cmp.w (a0), d0 ; beq.b $4cfb0 */
        goto L_04CFB0;

L_04CFBE:
    r->a[1] = 0x00444800u;                                         /* 0x04CFBE lea.l $444800.l, a1 */
    r->a[0] = 0x0041C550u;                                         /* 0x04CFC4 lea.l $41c550.l, a0 */
    r->a[2] = 0x0041B550u;                                         /* 0x04CFCA lea.l $41b550.l, a2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x017Fu;                   /* 0x04CFD0 move.w #$17f, d0 */
    push_long(m, r, 0x0004CFD8u);                                  /* 0x04CFD4 jsr $4d060(pc) */
    {
        const int k = sKk_04D060(m, r);
        if (k != 0) return k < 0 ? -1 : 0;                         /* 1: the DMA table is full, the task waits one frame */
    }
L_04CFD8:
    d0w = rd16(m, r->a[0]);                                        /* 0x04CFD8 move.w (a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (d0w == 0u)                                                 /* 0x04CFDA beq.b $4cfea */
        goto L_04CFEA;

L_04CFDC:
    push_word(m, r, 1u);                                           /* 0x04CFDC move.w #$1, -(a7) */
    push_long(m, r, 0x0004CFE4u);                                  /* 0x04CFE0 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04CFE4:
    r->a[7] += 2u;                                                 /* 0x04CFE4 addq.l #$2, a7 */
    if ((uint16_t)r->d[0] == rd16(m, r->a[0]))                     /* 0x04CFE6..0x04CFE8 cmp.w (a0), d0 ; beq.b $4cfdc */
        goto L_04CFDC;

L_04CFEA:
    r->a[1] = 0x00446C00u;                                         /* 0x04CFEA lea.l $446c00.l, a1 */
    r->a[0] = 0x0041C550u;                                         /* 0x04CFF0 lea.l $41c550.l, a0 */
    r->a[2] = 0x0041BD50u;                                         /* 0x04CFF6 lea.l $41bd50.l, a2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x00FFu;                   /* 0x04CFFC move.w #$ff, d0 */
    push_long(m, r, 0x0004D004u);                                  /* 0x04D000 jsr $4d060(pc) */
    {
        const int k = sKk_04D060(m, r);
        if (k != 0) return k < 0 ? -1 : 0;                         /* 1: the DMA table is full, the task waits one frame */
    }
L_04D004:
    r->a[4] = r->a[0];                                             /* 0x04D004 lea.l (a0), a4 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | rd16(m, r->a[4]);          /* 0x04D006 move.w (a4), d7 */
    r->a[1] = 0x00447C00u;                                         /* 0x04D008 lea.l $447c00.l, a1 */
    r->a[0] = 0x0041C950u;                                         /* 0x04D00E lea.l $41c950.l, a0 */
    r->a[2] = 0x0041C150u;                                         /* 0x04D014 lea.l $41c150.l, a2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x00FFu;                   /* 0x04D01A move.w #$ff, d0 */
    push_long(m, r, 0x0004D022u);                                  /* 0x04D01E jsr $4d060(pc) */
    {
        const int k = sKk_04D060(m, r);
        if (k != 0) return k < 0 ? -1 : 0;                         /* 1: the DMA table is full, the task waits one frame */
    }
L_04D022:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[0]);          /* 0x04D022 move.w (a0), d0 */
    r->pc = 0x04D024u;                                             /* fall through to FUN_0004d024 */
    return 0;
}
