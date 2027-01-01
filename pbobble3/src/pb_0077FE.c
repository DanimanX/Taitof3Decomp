/* ROM 0x0077FE: monitor test color-bar palette ramp & tilemap screen loop (mid-0x007760 entry through 0x0010F2 task yields to 0x0078DA rts). */
#include "pb_auto.h"

/* ROM 0x0010F2: push format-0 exception frame for task yield and jump to 0x001108 dispatcher. */
static int sub_0010F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t sr = (uint16_t)r->sr;
    uint32_t ret_pc = rd32(m, sp);

    wr16(m, a5 - 0x250Cu, sr);                     /* 0x0010F2 move.w sr,-$250c(a5) */
    r->sr |= 0x0700u;                               /* 0x0010F6 ori.w #$700,sr */
    wr32(m, sp - 2u, ret_pc);                       /* 0x0010FA move.l (a7),-$2(a7) */
    wr16(m, sp + 2u, 0u);                           /* 0x0010FE clr.w $2(a7) */
    r->a[7] = sp - 2u;                              /* 0x001102 subq.l #2,a7 */
    push_word(m, r, rd16(m, a5 - 0x250Cu));         /* 0x001104 move.w -$250c(a5),-(a7) */
    r->pc = 0x00001108u;                            /* 0x001108 scheduler entry */
    return 0;
}

/* ROM 0x0075B4: draw monitor test crosshatch & color-bar border pattern onto tilemap 0x61C000. */
static int sub_0075B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 12u;
    uint32_t a2 = 0x0061C000u;
    int32_t d1 = 0, d2, d3;
    uint32_t a0 = r->a[0], a1 = r->a[1];

    r->a[7] = save_sp;                              /* 0x0075B4 movem.l d2-d3/a2,-(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);
    wr32(m, save_sp + 8u, r->a[2]);

    r->a[2] = a2;                                   /* 0x0075B8 movea.l #$61c000,a2 */
    push_long(m, r, 0x000075C4u);                   /* 0x0075BE jsr $5830.l */
    if (Pb_005830(m, r) < 0) {
        return -1;
    }

    for (d3 = 0; d3 < 14; d3++) {                   /* 0x0075C4..0x00762A */
        for (d2 = 0; d2 < 40; d2++) {
            uint32_t off = ((uint32_t)d3 << 7) + ((uint32_t)d2 << 1);
            uint32_t base = (d3 < 2 && (d2 < 2 || d2 > 37)) ? 0x00031660u : 0x00031658u;
            a0 = (uint32_t)(d2 & 1) << 1;
            d1 = d3 & 1;
            wr16(m, a2 + off, rd16(m, base + a0 + ((uint32_t)d1 << 2)));
        }
    }
    for (d3 = 14; d3 < 15; d3++) {                  /* 0x00762C..0x007656 */
        for (d2 = 0; d2 < 40; d2++) {
            uint32_t off = ((uint32_t)d3 << 7) + ((uint32_t)d2 << 1);
            d1 = d2 & 1;
            wr16(m, a2 + off, rd16(m, 0x00031668u + ((uint32_t)d1 << 1)));
        }
    }
    for (d3 = 15; d3 < 29; d3++) {                  /* 0x007658..0x0076C6 */
        for (d2 = 0; d2 < 40; d2++) {
            uint32_t off = ((uint32_t)d3 << 7) + ((uint32_t)d2 << 1);
            uint32_t base = (d3 > 26 && (d2 < 2 || d2 > 37)) ? 0x00031660u : 0x00031658u;
            a1 = off;
            d1 = (1 + d3) & 1;
            a0 = (uint32_t)(d2 & 1) << 1;
            wr16(m, a2 + a1, rd16(m, base + a0 + ((uint32_t)d1 << 2)));
        }
    }

    r->d[0] = 0x0000001Du;                          /* final loop cmp value */
    r->d[1] = (uint32_t)d1;
    r->a[0] = a0;
    r->a[1] = a1;

    push_word(m, r, 0x0005u);                       /* 0x0076C8 move.w #5,-(a7) */
    push_long(m, r, a2 + 0x0D10u);                  /* 0x0076CC pea $d10(a2) */
    push_long(m, r, 0x000316DCu);                   /* 0x0076D0 pea $316dc.l */
    push_long(m, r, 0x000076DCu);                   /* 0x0076D6 jsr $5688.l */
    if (Pb_005688(m, r) < 0) {
        return -1;
    }
    r->sr &= ~0x001Fu;                              /* Pb_005688 add.w d7,d7 clears X; move.l a1,d0 clears N,Z,V,C */
    r->a[7] += 10u;                                 /* 0x0076DC lea $a(a7),a7 */

    r->d[2] = rd32(m, save_sp + 0u);                /* 0x0076E0..0x0076E4 */
    r->d[3] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[7] = save_sp + 12u;
    r->a[7] += 4u;                                  /* 0x0076E6 rts */
    return 0;
}

/* ROM 0x0076E8: draw monitor test 7-row color gradient bars onto tilemap 0x61C008. */
static int sub_0076E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 20u;
    int32_t d2 = 0, d3, d4, d5, d6 = 0x20;
    uint32_t d0 = 0, d1 = 0, a0 = 0;

    r->a[7] = save_sp;                              /* 0x0076E8 movem.l d2-d6,-(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);
    wr32(m, save_sp + 8u, r->d[4]);
    wr32(m, save_sp + 12u, r->d[5]);
    wr32(m, save_sp + 16u, r->d[6]);

    push_long(m, r, 0x000076F2u);                   /* 0x0076EC jsr $5830.l */
    if (Pb_005830(m, r) < 0) {
        return -1;
    }

    for (d4 = 0; d4 < 7; d4++) {                    /* 0x0076F6..0x00773E */
        for (d5 = 0; d5 < 32; d5++) {
            for (d3 = 0; d3 < 4; d3++) {
                uint16_t tile = (uint16_t)(((uint32_t)d6 << 9) + (uint32_t)d2 + 0x0066u);
                a0 = ((uint32_t)d3 + ((uint32_t)d4 << 2)) << 7;
                d1 = a0;
                wr16(m, 0x0061C008u + a0 + ((uint32_t)d5 << 1), tile); /* 0x007714 */
            }
            d2++;                                   /* 0x007724 */
            if (d2 >= 15) {
                d6++;                               /* 0x00772C */
                d2 = 0;
            }
        }
    }
    d0 = 7u;                                        /* 0x00773A..0x00773C */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;

    push_word(m, r, 0x0005u);                       /* 0x007740 move.w #5,-(a7) */
    push_long(m, r, 0x0061CD10u);                   /* 0x007744 pea $61cd10.l */
    push_long(m, r, 0x000316DCu);                   /* 0x00774A pea $316dc.l */
    push_long(m, r, 0x00007756u);                   /* 0x007750 jsr $5688.l */
    if (Pb_005688(m, r) < 0) {
        return -1;
    }
    r->sr &= ~0x001Fu;                              /* Pb_005688 add.w d7,d7 clears X; move.l a1,d0 clears N,Z,V,C */
    r->a[7] += 10u;                                 /* 0x007756 lea $a(a7),a7 */

    r->d[2] = rd32(m, save_sp + 0u);                /* 0x00775A movem.l (a7)+,d2-d6 */
    r->d[3] = rd32(m, save_sp + 4u);
    r->d[4] = rd32(m, save_sp + 8u);
    r->d[5] = rd32(m, save_sp + 12u);
    r->d[6] = rd32(m, save_sp + 16u);
    r->a[7] = save_sp + 20u;
    r->a[7] += 4u;                                  /* 0x00775E rts */
    return 0;
}

int Pb_0077FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1, d2, d3, d4, d5, d6, d7;
    uint32_t a2 = r->a[2], a3 = r->a[3], a6 = r->a[6];

    switch (r->pc) {
    case 0x0077FEu:
        goto L_0077FE;
    case 0x007884u:
        goto L_0078B8;                              /* 0x007884 bra.b $78b8 */
    case 0x00788Cu:
        goto L_00788C;
    default:
        return -1;
    }

L_0077C6:
    d6 = rd16(m, a2 + r->d[2] * 8u);                /* 0x0077C6..0x0077C8 move.w (a2,d2.l*8),d6 */
    d5 = rd16(m, a2 + r->d[2] * 8u + 2u);           /* 0x0077CC..0x0077CE move.w $2(a2,d2.l*8),d5 */
    d4 = rd16(m, a2 + r->d[2] * 8u + 4u);           /* 0x0077D2..0x0077D4 move.w $4(a2,d2.l*8),d4 */

    d0 = (uint32_t)rd16(m, a3 + r->d[2] * 8u) - d6; /* 0x0077D8..0x0077DE */
    if ((int32_t)d0 < 0) {
        d0 += 0x1Fu;                                /* 0x0077E2 */
    }
    wr32(m, a6 - 0x0Cu, (uint32_t)((int32_t)d0 >> 5)); /* 0x0077E8..0x0077EA */

    d0 = (uint32_t)rd16(m, a3 + r->d[2] * 8u + 2u) - d5; /* 0x0077EE..0x0077F4 */
    if ((int32_t)d0 < 0) {
        d0 += 0x1Fu;                                /* 0x0077F8 */
    }
    r->d[0] = d0;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;

L_0077FE:
    d4 = r->d[4];
    d5 = r->d[5];
    d6 = r->d[6];
    d7 = r->d[7];
    d2 = r->d[2];

    d0 = (uint32_t)((int32_t)r->d[0] >> 5);         /* 0x0077FE asr.l #5,d0 */
    wr32(m, a6 - 8u, d0);                           /* 0x007800 move.l d0,-$8(a6) */

    d0 = (uint32_t)rd16(m, a3 + d2 * 8u + 4u) - d4; /* 0x007804..0x00780A */
    if ((int32_t)d0 < 0) {
        d0 += 0x1Fu;                                /* 0x00780E */
    }
    d0 = (uint32_t)((int32_t)d0 >> 5);              /* 0x007814 asr.l #5,d0 */
    wr32(m, a6 - 4u, d0);                           /* 0x007816 move.l d0,-$4(a6) */

    d3 = 0u;                                        /* 0x00781A moveq #0,d3 */
    do {
        d0 = ((uint32_t)(d6 & 0xFF00u)) << 8;       /* 0x00781C..0x007824 */
        d1 = (uint32_t)(d5 & 0xFF00u);              /* 0x007826..0x00782A */
        d0 |= d1;                                   /* 0x00782E */
        d1 = (uint32_t)((int32_t)(uint32_t)(d4 & 0xFF00u) >> 8); /* 0x007830..0x007838 */
        d0 |= d1;                                   /* 0x00783A */
        wr32(m, 0x00440000u + d7 * 4u, d0);         /* 0x00783C move.l d0,$440000(d7.l*4) */
        d6 += rd32(m, a6 - 0x0Cu);                  /* 0x007844 add.l -$c(a6),d6 */
        d5 += rd32(m, a6 - 8u);                     /* 0x007848 add.l -$8(a6),d5 */
        d4 += rd32(m, a6 - 4u);                     /* 0x00784C add.l -$4(a6),d4 */
        wr32(m, a6 - 0x10u, rd32(m, a6 - 0x10u) + 1u); /* 0x007850 addq.l #1,-$10(a6) */
        d7++;                                       /* 0x007854 addq.l #1,d7 */
        d0 = 14u;                                   /* 0x007856 moveq #$e,d0 */
        if ((int32_t)rd32(m, a6 - 0x10u) > 14) {    /* 0x007858..0x00785C cmp.l -$10(a6),d0 ; bge.b */
            wr32(m, a6 - 0x10u, 0u);                /* 0x00785E clr.l -$10(a6) */
            d7++;                                   /* 0x007862 addq.l #1,d7 */
        }
        d3++;                                       /* 0x007864 addq.l #1,d3 */
        d0 = 0x20u;                                 /* 0x007866 moveq #$20,d0 */
    } while ((int32_t)d3 < 0x20);                   /* 0x007868..0x00786A */

    d2++;                                           /* 0x00786C addq.l #1,d2 */
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    if ((int32_t)(d2 - 7u) < 0) {                   /* 0x00786E..0x007872 */
        goto L_0077C6;
    }

    r->d[0] = d2 - 7u;
    r->d[1] = d1;
    wr32(m, a6 - 0x14u, 0u);                        /* 0x007876 clr.l -$14(a6) */
    push_long(m, r, 0x0000787Eu);                   /* 0x00787A jsr $75b4(pc) */
    if (sub_0075B4(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00007884u);                   /* 0x00787E jsr $10f2.l */
    return sub_0010F2(m, r);

L_007886:
    push_long(m, r, 0x0000788Cu);                   /* 0x007886 jsr $10f2.l */
    return sub_0010F2(m, r);

L_00788C:
    d1 = (uint32_t)rd8(m, 0x00407955u);             /* 0x00788C..0x00788E */
    d0 = d1 & 0x10u;                                /* 0x007894..0x007896 */
    d1 &= 0x80u;                                    /* 0x00789A */
    d0 |= d1;                                       /* 0x00789E */
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 != 0u) {                                 /* 0x0078A0 beq.b $78b8 */
        uint32_t v = rd32(m, a6 - 0x14u) + 1u;      /* 0x0078A2 addq.l #1,-$14(a6) */
        d0 = v & 1u;                                /* 0x0078A6..0x0078A8 */
        wr32(m, a6 - 0x14u, v);
        r->d[0] = d0;
        if (d0 == 0u) {                             /* 0x0078AC bne.b $78b4 */
            push_long(m, r, 0x000078B2u);           /* 0x0078AE jsr $75b4(pc) */
            if (sub_0075B4(m, r) < 0) {
                return -1;
            }
        } else {
            push_long(m, r, 0x000078B8u);           /* 0x0078B4 jsr $76e8(pc) */
            if (sub_0076E8(m, r) < 0) {
                return -1;
            }
        }
    }

L_0078B8:
    d1 = (uint32_t)rd8(m, 0x0040794Du);             /* 0x0078B8..0x0078BA */
    d0 = d1 & 0x10u;                                /* 0x0078C0..0x0078C2 */
    d1 &= 0x08u;                                    /* 0x0078C6 */
    d0 |= d1;                                       /* 0x0078CA */
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | ((d0 == 0u) ? 4u : 0u));
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 == 0u) {                                 /* 0x0078CC beq.b $7886 */
        goto L_007886;
    }

    push_long(m, r, 0x000078D4u);                   /* 0x0078CE jsr $5830.l */
    if (Pb_005830(m, r) < 0) {
        return -1;
    }

    {
        uint32_t sp = r->a[7];                      /* 0x0078D4 movem.l (a7)+,d2-d7/a2-a3 */
        r->d[2] = rd32(m, sp + 0u);
        r->d[3] = rd32(m, sp + 4u);
        r->d[4] = rd32(m, sp + 8u);
        r->d[5] = rd32(m, sp + 12u);
        r->d[6] = rd32(m, sp + 16u);
        r->d[7] = rd32(m, sp + 20u);
        r->a[2] = rd32(m, sp + 24u);
        r->a[3] = rd32(m, sp + 28u);
        sp += 32u;
        r->a[7] = a6;                               /* 0x0078D8 unlk a6 */
        r->a[6] = rd32(m, a6);
        r->a[7] = a6 + 4u;
        r->pc = 0x000078DAu;                        /* 0x0078DA rts */
        return 0;
    }
}
