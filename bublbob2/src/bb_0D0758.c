/* ROM 0x0D0758: dispatch boss part action by *(A0+0x74) (charge/attack/return/reset) and handle hit flag via 0x0D1748.
 * Fixed (stack pass 2): d0/d1 values live into 0x0BDC16 frames.
 * Fix (stack check): case 4 must leave D0/D1 = (x,y)<<16 before the
 * Bb_0BDC16 call (its movem save shows those registers).
 * Fixed (stack compare): case 4 left D0/D1 stale before the Bb_0BDC16 call (frame wants (x,y)<<16); fixed. Residual only Bb_0BDC16's movem frame (p3 case 3, p8 case 4), 14/14 with that frame written
 */
#include "bb_auto.h"

/* ROM 0x042694: spawn effect/object via table 0x0426DE[d0]. */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv[9] = { r->d[0], r->d[1], r->d[2], r->d[3], r->d[4],
                       r->a[0], r->a[1], r->a[2], r->a[6] };
    uint32_t a6 = rd32(m, sp + 6u);                            /* 0x042698 */
    uint16_t d0 = rd16(m, sp + 4u);                            /* 0x04269C */
    uint32_t entry = 0x000426DEu + (uint32_t)(int32_t)(int16_t)d0 * 8u; /* 0x0426A0 */
    uint32_t a1 = rd32(m, entry);                              /* 0x0426A4 */
    uint32_t callee = rd32(m, entry + 4u);
    uint32_t d1 = rd32(m, sp + 0x0Eu);                         /* 0x0426A6 */
    uint32_t d2 = rd32(m, sp + 0x0Au);                         /* 0x0426AA */
    uint32_t a2 = sp + 0x12u;                                  /* 0x0426AE */
    uint16_t d4 = 0x0012u;                                     /* 0x0426B2 */
    uint16_t d3 = rd16(m, a2);                                 /* 0x0426B6 */

    r->a[7] -= 36u;                                            /* 0x042694 movem.l d0-d4/a0-a2/a6,-(a7) */
    for (int i = 0; i < 9; i++)
        wr32(m, r->a[7] + 4u * (uint32_t)i, sv[i]);
    if (d3 != 0u) {                                            /* 0x0426B8-0x0426C4 */
        uint32_t p = a2 + 2u + (uint32_t)d3 * 2u;
        for (uint16_t k = 0; k < d3; k++) {
            p -= 2u;
            push_word(m, r, rd16(m, p));
            d4 = (uint16_t)(d4 + 2u);
        }
    }
    push_long(m, r, a6);                                       /* 0x0426C8 */
    push_long(m, r, a1);                                       /* 0x0426CA */
    push_long(m, r, d1);                                       /* 0x0426CC */
    push_long(m, r, d2);                                       /* 0x0426CE */
    push_word(m, r, d0);                                       /* 0x0426D0 */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = 0x0000FFFFu;
    r->d[4] = set_word(r->d[4], d4);
    r->a[0] = entry + 4u;
    r->a[1] = a1;
    r->a[2] = a2 + 2u;
    r->a[6] = a6;
    push_long(m, r, 0x000426D6u);                              /* 0x0426D2 jsr ([a0]) */
    if (callee == 0x000C5C2Au) {
        if (Bb_0C5C2A(m, r) < 0)
            return -1;
    } else {
        return -1;
    }
    r->a[7] += (uint32_t)(int32_t)(int16_t)d4;                 /* 0x0426D6 */
    for (int i = 0; i < 5; i++)
        r->d[i] = sv[i];
    r->a[0] = sv[5]; r->a[1] = sv[6]; r->a[2] = sv[7]; r->a[6] = sv[8];
    r->a[7] = sp + 4u;                                         /* 0x0426D8-0x0426DC movem.l (a7)+ ; rts */
    return 0;
}

/* ROM 0x0D1748: if bit 4 of A6+3 is set, mark parent +0x6F = 4, decrement A5+0x6F0C and A0+0x60, and clear bit 4. */
static void h_0D1748(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0], a5 = r->a[5];

    r->d[0] = 0u;                                              /* 0x0D1748 moveq #0,d0 */
    if (rd8(m, a6 + 3u) & 0x10u) {                             /* 0x0D174A-0x0D1750 */
        wr8(m, a0 + 0x6Fu, 4u);                                /* 0x0D1752 */
        wr16(m, a5 + 0x6F0Cu, (uint16_t)(rd16(m, a5 + 0x6F0Cu) - 1u)); /* 0x0D1758 */
        wr16(m, a0 + 0x60u, (uint16_t)(rd16(m, a0 + 0x60u) - 1u));     /* 0x0D175C */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~0x10u)); /* 0x0D1760 */
    }
    r->a[7] += 4u;                                             /* 0x0D1766 rts */
}

int Bb_0D0758(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0], a5 = r->a[5];
    uint32_t st;

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x40u));      /* 0x0D0758 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) & ~0x80u));      /* 0x0D075E */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x04u));       /* 0x0D0764 */
    st = (uint32_t)rd8(m, a0 + 0x74u);                         /* 0x0D076A-0x0D076C */
    r->d[0] = st;
    push_long(m, r, 0x000D0776u);                              /* 0x0D0770 jsr ([$d077e, pc, d0.w*4]) */

    switch (st) {
    case 0u:
        r->a[7] += 4u;                                         /* 0x0D079A rts */
        break;
    case 1u:
        if (rd32(m, a6 + 0x66u) != 0x000CDE8Cu) {              /* 0x0D079C-0x0D07A4 */
            wr32(m, a6 + 0x26u, 0x000CDE8Cu);                  /* 0x0D07A6 */
            wr32(m, a6 + 0x2Au, 0x000CDE8Cu);                  /* 0x0D07AE */
            wr16(m, a6 + 0x2Eu, 0u);                           /* 0x0D07B4 */
            wr32(m, a6 + 0x66u, 0x000CDE8Cu);                  /* 0x0D07B8 */
        }
        r->a[7] += 4u;                                         /* 0x0D07BE rts */
        break;
    case 2u:
        r->a[7] += 4u;                                         /* 0x0D07C0 rts */
        break;
    case 3u:
        if (rd8(m, a5 + 0x6F00u) & 0x02u) {                    /* 0x0D07C2-0x0D07C8 */
            uint32_t a1 = rd32(m, a0 + 0x7Cu);                 /* 0x0D07CA */
            uint16_t d0_w;

            r->a[1] = a1;
            push_long(m, r, rd32(m, a1 + 6u));                 /* 0x0D07CE */
            push_long(m, r, rd32(m, a1 + 0x0Au));              /* 0x0D07D2 */
            push_long(m, r, rd32(m, a6 + 6u));                 /* 0x0D07D6 */
            push_long(m, r, rd32(m, a6 + 0x0Au));              /* 0x0D07DA */
            push_word(m, r, 0u);                               /* 0x0D07DE */
            push_long(m, r, 0u);                               /* 0x0D07E2 */
            push_long(m, r, 0x000D07EEu);                      /* 0x0D07E8 jsr 0x0BDC16 */
            if (Bb_0BDC16(m, r) < 0)
                return -1;
            d0_w = (uint16_t)(rd16(m, r->a[7] + 4u) >> 8);     /* 0x0D07EE, 0x0D07F8 */
            r->d[1] = rd32(m, r->a[7]);                        /* 0x0D07F2 */
            r->a[7] += 0x16u;                                  /* 0x0D07F4 */
            r->d[0] = set_word(r->d[0], d0_w);
            wr8(m, a5 + 0x6F09u, (uint8_t)d0_w);               /* 0x0D07FA */
            if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) { /* 0x0D07FE-0x0D081E */
                wr16(m, a5 - 0x32B4u, 0x004Eu);                /* 0x0D0820 */
                push_word(m, r, 0x004Eu);                      /* 0x0D0826 */
                push_long(m, r, 0x000D0830u);                  /* 0x0D082A jsr 0x0F42E6 */
                if (Bb_0F42E6(m, r) < 0)
                    return -1;
                r->a[7] += 2u;                                 /* 0x0D0830 */
            }
        }
        r->a[7] += 4u;                                         /* 0x0D0832 rts */
        break;
    case 4u:
        if (!(rd8(m, a6 + 0x6Au) & 0x04u)) {                   /* 0x0D0834-0x0D083A */
            uint16_t cnt;

            if ((rd8(m, a6 + 1u) & 0x02u) || (rd8(m, a6 + 1u) & 0x01u)) { /* 0x0D083E-0x0D084C */
                uint16_t tx = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u)); /* 0x0D0854-0x0D0858 */
                uint16_t ty = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D085C-0x0D0860 */
                uint32_t d0 = (uint32_t)tx << 16;              /* 0x0D0864-0x0D0866 */
                uint32_t d1 = (uint32_t)ty << 16;              /* 0x0D0868-0x0D086A */
                uint16_t ang;

                r->d[0] = d0;                                  /* 0x0D0864 lsl.l #8,d0 x2 */
                r->d[1] = d1;                                  /* 0x0D0868 lsl.l #8,d1 x2 */
                wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0D084E */
                push_long(m, r, d0);                           /* 0x0D086C */
                push_long(m, r, d1);                           /* 0x0D086E */
                push_long(m, r, rd32(m, a6 + 6u));             /* 0x0D0870 */
                push_long(m, r, rd32(m, a6 + 0x0Au));          /* 0x0D0874 */
                push_word(m, r, 0u);                           /* 0x0D0878 */
                push_long(m, r, 0u);                           /* 0x0D087C */
                push_long(m, r, 0x000D0888u);                  /* 0x0D0882 jsr 0x0BDC16 */
                if (Bb_0BDC16(m, r) < 0)
                    return -1;
                ang = (uint16_t)(rd16(m, r->a[7] + 4u) >> 8);  /* 0x0D0888, 0x0D0892 */
                r->d[0] = set_word(d0, ang);
                r->d[1] = rd32(m, r->a[7]);                    /* 0x0D088C */
                r->a[7] += 0x16u;                              /* 0x0D088E */
                wr8(m, a5 + 0x6F09u, (uint8_t)ang);            /* 0x0D0894 */
                wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) | 0x10u)); /* 0x0D0898 */
            }
            r->d[0] = (uint32_t)rd8(m, a5 + 0x6F09u);          /* 0x0D089E-0x0D08A0 */
            push_word(m, r, (uint16_t)r->d[0]);                /* 0x0D08A4 */
            push_word(m, r, 0x0040u);                          /* 0x0D08A6 */
            push_long(m, r, 0u);                               /* 0x0D08AA */
            push_long(m, r, 0u);                               /* 0x0D08B0 */
            push_long(m, r, 0x000D08BCu);                      /* 0x0D08B6 jsr 0x0BDD3E */
            if (Bb_0BDD3E(m, r) < 0)
                return -1;
            r->d[0] = rd32(m, r->a[7] + 4u);                   /* 0x0D08BC */
            r->d[1] = rd32(m, r->a[7]);                        /* 0x0D08C0 */
            r->a[7] += 0x0Cu;                                  /* 0x0D08C2 */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[0]);      /* 0x0D08C6 */
            wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + r->d[1]); /* 0x0D08CA */
            cnt = (uint16_t)(rd16(m, a6 + 0x6Cu) - 1u);        /* 0x0D08CE */
            wr16(m, a6 + 0x6Cu, cnt);
            if (cnt & 0x8000u) {                               /* 0x0D08D2 bpl */
                wr16(m, a6 + 0x6Cu, 8u);                       /* 0x0D08D4 */
                push_word(m, r, 0u);                           /* 0x0D08DA */
                push_long(m, r, rd32(m, a6 + 6u));             /* 0x0D08DE */
                push_long(m, r, rd32(m, a6 + 0x0Au));          /* 0x0D08E2 */
                push_long(m, r, a6);                           /* 0x0D08E6 */
                push_word(m, r, 0x0037u);                      /* 0x0D08E8 */
                push_long(m, r, 0x000D08F2u);                  /* 0x0D08EC jsr 0x042694 */
                if (h_042694(m, r) < 0)
                    return -1;
                r->a[7] += 0x10u;                              /* 0x0D08F2 */
            }
            if (rd8(m, a6 + 0x6Au) & 0x10u) {                  /* 0x0D08F6-0x0D08FC */
                uint16_t d0_w = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u) - rd16(m, a6 + 6u)); /* 0x0D08FE-0x0D0906 */

                if (d0_w & 0x8000u)                            /* 0x0D090A-0x0D090C */
                    d0_w = (uint16_t)-d0_w;
                r->d[0] = set_word(r->d[0], d0_w);
                if ((int16_t)d0_w <= 8) {                      /* 0x0D090E-0x0D0912 */
                    d0_w = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u) - rd16(m, a6 + 0x0Au)); /* 0x0D0914-0x0D091C */
                    if (d0_w & 0x8000u)                        /* 0x0D0920-0x0D0922 */
                        d0_w = (uint16_t)-d0_w;
                    r->d[0] = set_word(r->d[0], d0_w);
                    if ((int16_t)d0_w <= 8) {                  /* 0x0D0924-0x0D0928 */
                        d0_w = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u)); /* 0x0D092A-0x0D092E */
                        wr16(m, a6 + 6u, d0_w);                /* 0x0D0932 */
                        d0_w = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D0936-0x0D093A */
                        wr16(m, a6 + 0x0Au, d0_w);             /* 0x0D093E */
                        r->d[0] = set_word(r->d[0], d0_w);
                        wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) | 0x04u)); /* 0x0D0942 */
                        wr8(m, a5 + 0x6F00u, (uint8_t)(rd8(m, a5 + 0x6F00u) | 0x08u)); /* 0x0D0948 */
                        wr32(m, a6 + 0x26u, 0x000CDE54u);      /* 0x0D094E */
                        wr32(m, a6 + 0x2Au, 0x000CDE54u);      /* 0x0D0956 */
                        wr16(m, a6 + 0x2Eu, 0u);               /* 0x0D095C */
                        wr32(m, a6 + 0x66u, 0x000CDE54u);      /* 0x0D0960 */
                    }
                }
            }
        }
        r->a[7] += 4u;                                         /* 0x0D0966 rts */
        break;
    case 5u:
        wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) & ~0x04u)); /* 0x0D0968 */
        wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) & ~0x10u)); /* 0x0D096E */
        r->a[7] += 4u;                                         /* 0x0D0974 rts */
        break;
    case 6u:
        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u));   /* 0x0D0976 */
        wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u));   /* 0x0D097C */
        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x04u));  /* 0x0D0982 */
        r->a[7] += 4u;                                         /* 0x0D0988 rts */
        break;
    default:
        return -1;
    }

    push_long(m, r, 0x000D077Cu);                              /* 0x0D0778 bsr.w 0x0D1748 */
    h_0D1748(m, r);
    r->a[7] += 4u;                                             /* 0x0D077C rts */
    return 0;
}
