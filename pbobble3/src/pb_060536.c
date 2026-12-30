/* ROM 0x060536: enqueue (arg0 | 0xC8), three 2-digit BCD words from *arg1, two 0x00 bytes, 4-digit BCD arg2, and 0xFF into ring buffer A5-0x8000 via 0x06077C/0x060722. */
#include "pb_auto.h"

/* ROM 0x06077C: push one byte from SP+4 into 128-byte ring buffer at A5-0x8000 (head A5-0x7F80, tail A5-0x7F7E), returning 1 on success or 0 if full. */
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
        uint8_t d0b = (uint8_t)((rd8(m, a0) - 0x30u) << 4);
        uint8_t d1b;
        a0++;
        d1b = (uint8_t)(rd8(m, a0) - 0x30u);
        a0++;
        d0b |= d1b;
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

int Pb_060536(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint8_t d0b;
    uint32_t a0;
    int rc;

    wr32(m, a6_frame, r->a[6]);                       /* 0x060536 link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = a6_frame;

    d0b = (uint8_t)(rd8(m, a6_frame + 8u) | 0xC8u);   /* 0x06053A..0x06053E move.b $8(a6), d0 ; ori.b #$c8, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->a[7] -= 2u;                                    /* 0x060542 move.b d0, -(a7) */
    wr8(m, r->a[7], d0b);
    push_long(m, r, 0x00060548u);                     /* 0x060544 bsr.w $6077c */
    if ((rc = sPb_06077C(m, r)) < 0) return rc;
    r->a[7] += 2u;                                    /* 0x060548 addq.l #$2, a7 */

    a0 = rd32(m, a6_frame + 10u);                     /* 0x06054A movea.l $a(a6), a0 */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], rd16(m, a0));         /* 0x06054E move.w (a0), d0 */
    push_word(m, r, 0x0001u);                         /* 0x060550 move.w #$1, -(a7) */
    push_long(m, r, r->d[0]);                         /* 0x060554 move.l d0, -(a7) */
    push_long(m, r, 0x0006055Au);                     /* 0x060556 bsr.w $60722 */
    if ((rc = sPb_060722(m, r)) < 0) return rc;
    r->a[7] += 6u;                                    /* 0x06055A addq.l #$6, a7 */

    a0 = rd32(m, a6_frame + 10u);                     /* 0x06055C movea.l $a(a6), a0 */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 2u));    /* 0x060560 move.w $2(a0), d0 */
    push_word(m, r, 0x0001u);                         /* 0x060564 move.w #$1, -(a7) */
    push_long(m, r, r->d[0]);                         /* 0x060568 move.l d0, -(a7) */
    push_long(m, r, 0x0006056Eu);                     /* 0x06056A bsr.w $60722 */
    if ((rc = sPb_060722(m, r)) < 0) return rc;
    r->a[7] += 6u;                                    /* 0x06056E addq.l #$6, a7 */

    a0 = rd32(m, a6_frame + 10u);                     /* 0x060570 movea.l $a(a6), a0 */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 4u));    /* 0x060574 move.w $4(a0), d0 */
    push_word(m, r, 0x0001u);                         /* 0x060578 move.w #$1, -(a7) */
    push_long(m, r, r->d[0]);                         /* 0x06057C move.l d0, -(a7) */
    push_long(m, r, 0x00060582u);                     /* 0x06057E bsr.w $60722 */
    if ((rc = sPb_060722(m, r)) < 0) return rc;
    r->a[7] += 6u;                                    /* 0x060582 addq.l #$6, a7 */

    r->d[0] &= 0xFFFFFF00u;                           /* 0x060584 clr.b d0 */
    r->a[7] -= 2u;                                    /* 0x060586 move.b d0, -(a7) */
    wr8(m, r->a[7], 0u);
    push_long(m, r, 0x0006058Cu);                     /* 0x060588 bsr.w $6077c */
    if ((rc = sPb_06077C(m, r)) < 0) return rc;
    r->a[7] += 2u;                                    /* 0x06058C addq.l #$2, a7 */

    r->d[0] &= 0xFFFFFF00u;                           /* 0x06058E clr.b d0 */
    r->a[7] -= 2u;                                    /* 0x060590 move.b d0, -(a7) */
    wr8(m, r->a[7], 0u);
    push_long(m, r, 0x00060596u);                     /* 0x060592 bsr.w $6077c */
    if ((rc = sPb_06077C(m, r)) < 0) return rc;
    r->a[7] += 2u;                                    /* 0x060596 addq.l #$2, a7 */

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a6_frame + 14u); /* 0x060598..0x06059C move.w $e(a6), d0 ; ext.l d0 */
    push_word(m, r, 0x0002u);                         /* 0x06059E move.w #$2, -(a7) */
    push_long(m, r, r->d[0]);                         /* 0x0605A2 move.l d0, -(a7) */
    push_long(m, r, 0x000605A8u);                     /* 0x0605A4 bsr.w $60722 */
    if ((rc = sPb_060722(m, r)) < 0) return rc;
    r->a[7] += 6u;                                    /* 0x0605A8 addq.l #$6, a7 */

    r->a[7] -= 2u;                                    /* 0x0605AA move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000605B2u);                     /* 0x0605AE bsr.w $6077c */
    if ((rc = sPb_06077C(m, r)) < 0) return rc;
    r->a[7] += 2u;                                    /* 0x0605B2 addq.l #$2, a7 */

    r->a[7] = a6_frame;                               /* 0x0605B4 unlk a6 */
    r->a[6] = rd32(m, a6_frame);
    r->a[7] = sp + 4u;                                /* 0x0605B6 rts */
    return 0;
}
