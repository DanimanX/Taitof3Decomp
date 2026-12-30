/* ROM 0x0605B8: enqueue (arg0 | 0xD0), 10 ASCII bytes from arg1 (padded with spaces after NUL) via 0x060722, and 0xFF into ring buffer A5-0x8000 via 0x06077C. */
#include "pb_auto.h"

/* ROM 0x06077C: enqueue one byte from SP+4 into ring buffer A5-0x8000 (write idx A5-0x7F80, read idx A5-0x7F7E), returning 1 on success or 0 if full. */
static int sPb_06077C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x8000u;                     /* 0x06077C lea.l -$8000(a5), a0 */
    uint16_t d0w = rd16(m, a5 - 0x7F80u);           /* 0x060780 move.w -$7f80(a5), d0 */

    r->a[0] = a0;
    wr8(m, a0 + (uint32_t)(int32_t)(int16_t)d0w, rd8(m, r->a[7] + 4u)); /* 0x060784 move.b $4(a7), (a0, d0.w) */
    d0w = (uint16_t)(d0w + 1u);                     /* 0x06078A addq.w #$1, d0 */
    if (d0w == 0x0080u) {                           /* 0x06078C..0x060790 cmpi.w #$80, d0 ; bne.b $60794 */
        r->d[0] = 0u;                               /* 0x060792 moveq #$0, d0 */
        d0w = 0u;
    } else {
        r->d[0] = set_word(r->d[0], d0w);
    }

    if (d0w == rd16(m, a5 - 0x7F7Eu)) {             /* 0x060794..0x060798 cmp.w -$7f7e(a5), d0 ; bne.b $6079e */
        r->d[0] = 0u;                               /* 0x06079A moveq #$0, d0 */
    } else {
        wr16(m, a5 - 0x7F80u, d0w);                 /* 0x06079E move.w d0, -$7f80(a5) */
        r->d[0] = 1u;                               /* 0x0607A2 moveq #$1, d0 */
    }

    r->a[7] += 4u;                                  /* 0x0607A4 rts */
    return 0;
}

/* ROM 0x0607A6: format unsigned 32-bit value at SP+4 as padded ASCII decimal digits into buffer at SP+8. */
static int sPb_0607A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t d7, a0, d5, d4;
    uint16_t d1w;
    int16_t d2s, d3s;

    wr32(m, a6, r->a[6]);                           /* 0x0607A6 link.w a6, #$0 */
    r->a[6] = a6;
    r->a[7] = a6 - 28u;                             /* 0x0607AA movem.l d1-d5/d7/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->d[4]);
    wr32(m, r->a[7] + 16u, r->d[5]);
    wr32(m, r->a[7] + 20u, r->d[7]);
    wr32(m, r->a[7] + 24u, r->a[0]);

    d7 = rd32(m, a6 + 8u);                          /* 0x0607AE move.l $8(a6), d7 */
    a0 = rd32(m, a6 + 0xCu);                        /* 0x0607B2 movea.l $c(a6), a0 */
    d1w = rd16(m, a6 + 0x10u);                      /* 0x0607B6 move.w $10(a6), d1 */
    d2s = (int16_t)rd16(m, a6 + 0x12u);             /* 0x0607BA move.w $12(a6), d2 */

    if (d7 / 10000u <= 0xFFFFu) {                   /* 0x0607BE divu.w #$2710, d7 */
        uint32_t q = d7 / 10000u;
        uint32_t rem = d7 % 10000u;
        d7 = (rem << 16) | q;
    }
    d5 = d7 & 0xFFFFu;                              /* 0x0607C2..0x0607C4 clr.l d5 ; move.w d7, d5 */
    d7 >>= 16;                                      /* 0x0607C6..0x0607C8 clr.w d7 ; swap d7 */
    d3s = 8;                                        /* 0x0607CA moveq #$8, d3 */
    d4 = 0x000003E8u;                               /* 0x0607CC move.l #$3e8, d4 */

    for (;;) {                                      /* 0x0607D2..0x060800 */
        uint16_t divw = (uint16_t)d4;
        if (divw != 0u && (d5 / divw) <= 0xFFFFu) { /* 0x0607D2 divu.w d4, d5 */
            d5 = ((d5 % divw) << 16) | (d5 / divw);
        }
        if ((uint16_t)d5 > 0u) {                    /* 0x0607D4..0x0607D8 cmpi.w #$0, d5 ; bhi.b $60802 */
            break;
        }
        if (d3s <= 1) {                             /* 0x0607DA..0x0607DE cmpi.w #$1, d3 ; ble.b $60802 */
            break;
        }
        d3s--;                                      /* 0x0607E0 subq.w #$1, d3 */
        if (d3s == 4) {                             /* 0x0607E2..0x0607E6 cmpi.w #$4, d3 ; bne.b $607f2 */
            d4 = 0x000003E8u;                       /* 0x0607E8 move.l #$3e8, d4 */
            d5 = d7;                                /* 0x0607EE move.l d7, d5 */
        } else {
            d4 = ((d4 % 10u) << 16) | (d4 / 10u);   /* 0x0607F2 divu.w #$a, d4 */
            d4 &= 0xFFFFu;                          /* 0x0607F6 andi.l #$ffff, d4 */
            d5 >>= 16;                              /* 0x0607FC..0x0607FE clr.w d5 ; swap d5 */
        }
    }

    d2s = (int16_t)(d2s - d3s);                     /* 0x060802 sub.w d3, d2 */
    while (d2s > 0) {                               /* 0x060804..0x06080E cmpi.w #$0, d2 ; ble.b $60810 */
        wr8(m, a0++, (uint8_t)d1w);                 /* 0x06080A move.b d1, (a0)+ */
        d2s--;                                      /* 0x06080C subq.w #$1, d2 */
    }

    for (;;) {                                      /* 0x060810..0x06083E */
        uint16_t divw;
        d5 = (d5 & 0xFFFF0000u) | ((uint16_t)d5 | 0x0030u); /* 0x060810 ori.w #$30, d5 */
        wr8(m, a0++, (uint8_t)d5);                  /* 0x060814 move.b d5, (a0)+ */
        if (d3s <= 1) {                             /* 0x060816..0x06081A cmpi.w #$1, d3 ; ble.b $60840 */
            break;
        }
        d3s--;                                      /* 0x06081C subq.w #$1, d3 */
        if (d3s == 4) {                             /* 0x06081E..0x060822 cmpi.w #$4, d3 ; bne.b $6082e */
            d4 = 0x000003E8u;                       /* 0x060824 move.l #$3e8, d4 */
            d5 = d7;                                /* 0x06082A move.l d7, d5 */
        } else {
            d4 = ((d4 % 10u) << 16) | (d4 / 10u);   /* 0x06082E divu.w #$a, d4 */
            d4 &= 0xFFFFu;                          /* 0x060832 andi.l #$ffff, d4 */
            d5 >>= 16;                              /* 0x060838..0x06083A clr.w d5 ; swap d5 */
        }
        divw = (uint16_t)d4;
        if (divw != 0u && (d5 / divw) <= 0xFFFFu) { /* 0x06083C divu.w d4, d5 */
            d5 = ((d5 % divw) << 16) | (d5 / divw);
        }
    }

    wr8(m, a0++, 0u);                               /* 0x060840 move.b #$0, (a0)+ */
    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x060844 movem.l (a7)+, d1-d5/d7/a0 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->d[4] = rd32(m, r->a[7] + 12u);
    r->d[5] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[7] = a6;                                   /* 0x060848 unlk a6 */
    r->a[6] = rd32(m, a6);
    r->a[7] = sp + 4u;                              /* 0x06084A rts */
    return 0;
}

/* ROM 0x060722: format 32-bit value at SP+4 into 2*count ASCII digits at A5-0x7F7C, pack into BCD bytes, and enqueue via 0x06077C. */
static int sPb_060722(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint16_t d0w, d2w;
    uint32_t a0;

    wr32(m, a6, r->a[6]);                           /* 0x060722 link.w a6, #$0 */
    r->a[6] = a6;
    r->a[7] = a6 - 4u;                              /* 0x060726 movem.l d2, -(a7) */
    wr32(m, r->a[7], r->d[2]);

    d0w = (uint16_t)(rd16(m, a6 + 0xCu) << 1);      /* 0x06072A..0x06072E move.w $c(a6), d0 ; asl.w #$1, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_word(m, r, d0w);                           /* 0x060730 move.w d0, -(a7) */
    push_word(m, r, 0x0030u);                       /* 0x060732 move.w #$30, -(a7) */
    push_long(m, r, a5 - 0x7F7Cu);                  /* 0x060736 pea.l -$7f7c(a5) */
    push_long(m, r, rd32(m, a6 + 8u));              /* 0x06073A move.l $8(a6), -(a7) */
    push_long(m, r, 0x00060742u);                   /* 0x06073E bsr.w $607a6 */
    if (sPb_0607A6(m, r) < 0) {
        return -1;
    }
    r->a[7] += 12u;                                 /* 0x060742 lea.l $c(a7), a7 */

    a0 = a5 - 0x7F7Cu;                              /* 0x060746 lea.l -$7f7c(a5), a0 */
    r->a[0] = a0;
    d2w = (uint16_t)(rd16(m, a6 + 0xCu) - 1u);      /* 0x06074A..0x06074E move.w $c(a6), d2 ; subq.w #$1, d2 */

    do {                                            /* 0x060750..0x060770 */
        uint8_t d0b = (uint8_t)((rd8(m, a0) - 0x30u) << 4); /* 0x060750..0x060756 */
        uint8_t d1b;
        a0++;
        d1b = (uint8_t)(rd8(m, a0) - 0x30u);        /* 0x060758..0x06075A */
        a0++;
        d0b |= d1b;                                 /* 0x06075E or.b d1, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        r->a[0] = a0;

        push_long(m, r, a0);                        /* 0x060760 movem.l a0, -(a7) */
        r->a[7] -= 2u;                              /* 0x060764 move.b d0, -(a7) */
        wr8(m, r->a[7], d0b);
        push_long(m, r, 0x0006076Au);               /* 0x060766 bsr.w $6077c */
        if (sPb_06077C(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                              /* 0x06076A addq.l #$2, a7 */
        a0 = rd32(m, r->a[7]);                      /* 0x06076C movem.l (a7)+, a0 */
        r->a[7] += 4u;
        r->a[0] = a0;
    } while (d2w-- != 0u);                          /* 0x060770 dbra d2, $60750 */

    r->d[2] = rd32(m, r->a[7]);                     /* 0x060774 movem.l (a7)+, d2 */
    r->a[7] += 4u;
    r->a[7] = a6;                                   /* 0x060778 unlk a6 */
    r->a[6] = rd32(m, a6);
    r->a[7] = sp + 4u;                              /* 0x06077A rts */
    return 0;
}

int Pb_0605B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint8_t d0b;
    uint16_t d1w;
    uint32_t a0;

    wr32(m, a6, r->a[6]);                           /* 0x0605B8 link.w a6, #$0 */
    r->a[6] = a6;
    r->a[7] = a6;

    d0b = (uint8_t)(rd8(m, a6 + 8u) | 0xD0u);       /* 0x0605BC..0x0605C0 move.b $8(a6), d0 ; ori.b #$d0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->a[7] -= 2u;                                  /* 0x0605C4 move.b d0, -(a7) */
    wr8(m, r->a[7], d0b);
    push_long(m, r, 0x000605CAu);                   /* 0x0605C6 bsr.w $6077c */
    if (sPb_06077C(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                  /* 0x0605CA addq.l #$2, a7 */

    r->d[1] = 9u;                                   /* 0x0605CC moveq #$9, d1 */
    d1w = 9u;
    a0 = rd32(m, a6 + 0xAu);                        /* 0x0605CE movea.l $a(a6), a0 */
    r->a[0] = a0;

    for (;;) {
        d0b = rd8(m, a0++);                         /* 0x0605D2 move.b (a0)+, d0 */
        r->a[0] = a0;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b == 0u) {                            /* 0x0605D4 beq.w $605f6 */
            do {
                r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)((r->d[0] & 0xFF00u) | 0x20u); /* 0x0605F6..0x0605FA */
                push_long(m, r, r->d[1]);           /* 0x0605FC movem.l d1, -(a7) */
                push_word(m, r, 1u);                /* 0x060600 move.w #$1, -(a7) */
                push_long(m, r, r->d[0]);           /* 0x060604 move.l d0, -(a7) */
                push_long(m, r, 0x0006060Au);       /* 0x060606 bsr.w $60722 */
                if (sPb_060722(m, r) < 0) {
                    return -1;
                }
                r->a[7] += 6u;                      /* 0x06060A addq.l #$6, a7 */
                r->d[1] = rd32(m, r->a[7]);         /* 0x06060C movem.l (a7)+, d1 */
                r->a[7] += 4u;
                d1w = (uint16_t)(r->d[1] - 1u);     /* 0x060610 dbra d1, $605f6 */
                r->d[1] = set_word(r->d[1], d1w);
            } while (d1w != 0xFFFFu);
            break;
        }
        r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x0605D8 ext.l d0 */
        r->a[7] -= 8u;                              /* 0x0605DA movem.l d1/a0, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[1]);
        wr32(m, r->a[7] + 4u, r->a[0]);
        push_word(m, r, 1u);                        /* 0x0605DE move.w #$1, -(a7) */
        push_long(m, r, r->d[0]);                   /* 0x0605E2 move.l d0, -(a7) */
        push_long(m, r, 0x000605E8u);               /* 0x0605E4 bsr.w $60722 */
        if (sPb_060722(m, r) < 0) {
            return -1;
        }
        r->a[7] += 6u;                              /* 0x0605E8 addq.l #$6, a7 */
        r->d[1] = rd32(m, r->a[7] + 0u);            /* 0x0605EA movem.l (a7)+, d1/a0 */
        r->a[0] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        a0 = r->a[0];
        d1w = (uint16_t)(r->d[1] - 1u);             /* 0x0605EE dbra d1, $605d2 */
        r->d[1] = set_word(r->d[1], d1w);
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    r->a[7] -= 2u;                                  /* 0x060614 move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x0006061Cu);                   /* 0x060618 bsr.w $6077c */
    if (sPb_06077C(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                  /* 0x06061C addq.l #$2, a7 */

    r->a[7] = a6;                                   /* 0x06061E unlk a6 */
    r->a[6] = rd32(m, a6);
    r->a[7] = sp + 4u;                              /* 0x060620 rts */
    return 0;
}
