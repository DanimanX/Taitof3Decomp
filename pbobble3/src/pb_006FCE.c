/* ROM 0x006FCE: interactive 8-bit DIP/flag viewer & toggle box in fix text VRAM (task body with trap #$5). */
#include "pb_auto.h"

/* ROM 0x005F96: draw a bordered box in fix text RAM (0x61C000) of size D2.w x D3.w with attr D4.w at *(A0). */
static int sub_005F96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint16_t d2w = rd16(m, sp + 4u);                /* 0x005F9A move.w $24(a7), d2 */
    uint16_t d3w = rd16(m, sp + 6u);                /* 0x005F9E move.w $26(a7), d3 */
    uint16_t d4w = rd16(m, sp + 8u);                /* 0x005FA2 move.w $28(a7), d4 */
    uint32_t a0 = rd32(m, sp + 10u);                /* 0x005FA6 movea.l $2a(a7), a0 */
    uint16_t d0w = rd16(m, a0);                     /* 0x005FAA move.w (a0)+, d0 */
    uint16_t d1w = rd16(m, a0 + 2u);                /* 0x005FAC move.w (a0)+, d1 */
    uint32_t a1;

    r->a[7] = save_sp;                              /* 0x005F96 movem.l d0-d5/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->a[0]);
    wr32(m, save_sp + 28u, r->a[1]);

    a0 = 0x0061C000u + (uint32_t)(int32_t)(int16_t)(d0w << 1) + (uint32_t)(int32_t)(int16_t)(d1w << 7); /* 0x005FAE..0x005FBA */
    d4w = (uint16_t)(d4w << 9);                     /* 0x005FBC..0x005FBE lsl.w #$8, d4 ; lsl.w #$1, d4 */
    d0w = (uint16_t)((d2w - 1u) << 1);              /* 0x005FC0..0x005FC8 */
    d1w = (uint16_t)((d3w - 1u) << 7);              /* 0x005FC2..0x005FCA */

    a1 = a0 + 2u;                                   /* 0x005FCC lea.l $2(a0), a1 */
    d2w = (uint16_t)(d2w - 3u);                     /* 0x005FD0 subq.w #$3, d2 */
    d4w = (d4w & 0xFF00u) | 0x06u;                  /* 0x005FD2 move.b #$6, d4 */
    do {
        uint16_t d5w = rd16(m, a1);                 /* 0x005FD6 move.w (a1), d5 */
        if ((int8_t)d5w < 0x20) {                   /* 0x005FD8..0x005FDC cmpi.b #$20, d5 ; bge.w $5fe2 */
            wr16(m, a1, d4w);                       /* 0x005FE0 move.w d4, (a1) */
        }
        wr16(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, d4w); /* 0x005FE2 move.w d4, (a1, d1.w) */
        a1 += 2u;                                   /* 0x005FE6 lea.l $2(a1), a1 */
        d2w = (uint16_t)(d2w - 1u);                 /* 0x005FEA dbra d2, $5fd6 */
    } while (d2w != 0xFFFFu);

    a1 = a0 + 0x80u;                                /* 0x005FEE lea.l $80(a0), a1 */
    d3w = (uint16_t)(d3w - 3u);                     /* 0x005FF2 subq.w #$3, d3 */
    d4w = (d4w & 0xFF00u) | 0x07u;                  /* 0x005FF4 move.b #$7, d4 */
    do {
        wr16(m, a1, d4w);                           /* 0x005FF8 move.w d4, (a1) */
        wr16(m, a1 + (uint32_t)(int32_t)(int16_t)d0w, d4w); /* 0x005FFA move.w d4, (a1, d0.w) */
        d2w = 2u;                                   /* 0x005FFE move.w #$2, d2 */
        while ((int16_t)d2w < (int16_t)d0w) {       /* 0x006008..0x00600A cmp.w d0, d2 ; blt.b $6002 */
            wr16(m, a1 + (uint32_t)(int32_t)(int16_t)d2w, 0u); /* 0x006002 clr.w (a1, d2.w) */
            d2w = (uint16_t)(d2w + 2u);             /* 0x006006 addq.w #$2, d2 */
        }
        a1 += 0x80u;                                /* 0x00600C lea.l $80(a1), a1 */
        d3w = (uint16_t)(d3w - 1u);                 /* 0x006010 dbra d3, $5ff8 */
    } while (d3w != 0xFFFFu);

    d4w = (d4w & 0xFF00u) | 0x08u;                  /* 0x006014 move.b #$8, d4 */
    wr16(m, a0, d4w);                               /* 0x006018 move.w d4, (a0) */
    d4w |= 0x8000u;                                 /* 0x00601A bset #$f, d4 */
    wr16(m, a0 + (uint32_t)(int32_t)(int16_t)d1w, d4w); /* 0x00601E move.w d4, (a0, d1.w) */
    d4w &= 0x7FFFu;                                 /* 0x006022 bclr #$f, d4 */
    a0 += (uint32_t)(int32_t)(int16_t)d0w;          /* 0x006026 adda.w d0, a0 */
    d4w = (d4w & 0xFF00u) | 0x09u;                  /* 0x006028 move.b #$9, d4 */
    d4w &= 0x7FFFu;                                 /* 0x00602C bclr #$f, d4 */
    if ((int8_t)rd16(m, a0) < 0x20) {               /* 0x006030..0x006036 move.w (a0), d5 ; cmpi.b #$20, d5 ; bge.w $603c */
        wr16(m, a0, d4w);                           /* 0x00603A move.w d4, (a0) */
    }
    d4w |= 0x8000u;                                 /* 0x00603C bset #$f, d4 */
    wr16(m, a0 + (uint32_t)(int32_t)(int16_t)d1w, d4w); /* 0x006040 move.w d4, (a0, d1.w) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x006044 movem.l (a7)+, d0-d5/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[1] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x006048 rts */
    return 0;
}

int Pb_006FCE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0w, d1w, d2w;
    uint32_t vram;
    int rc;

    switch (r->pc) {
    case 0x00006FCEu:
        goto L_006FCE;
    case 0x00006FD4u:
        goto L_006FD4;
    case 0x000070D2u:
        goto L_0070D2;
    default:
        return -1;
    }

L_006FCE:
    wr16(m, a5 - 0x04B0u, 0u);                      /* 0x006FCE clr.w -$4b0(a5) */
    r->pc = 0x00006FD2u;                            /* 0x006FD2 trap #$5 */
    return 0;

L_006FD4:
    a0 = rd32(m, a5 - 0x0562u);                     /* 0x006FD4 movea.l -$562(a5), a0 */
    r->a[0] = a0;
    push_long(m, r, a0);                            /* 0x006FD8 move.l a0, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x006FDA move.w #$6, -(a7) */
    push_word(m, r, 0x0005u);                       /* 0x006FDE move.w #$5, -(a7) */
    push_word(m, r, 0x000Au);                       /* 0x006FE2 move.w #$a, -(a7) */
    push_long(m, r, 0x00006FECu);                   /* 0x006FE6 jsr $5f96.l */
    if ((rc = sub_005F96(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x006FEC lea.l $a(a7), a7 */

    d1w = rd16(m, a0);                              /* 0x006FF0 move.w (a0)+, d1 */
    d2w = rd16(m, a0 + 2u);                         /* 0x006FF2 move.w (a0)+, d2 */
    a0 += 4u;
    r->a[0] = a0;
    d1w = (uint16_t)(d1w + 1u);                     /* 0x006FF4 addq.w #$1, d1 */
    d2w = (uint16_t)(d2w + 1u);                     /* 0x006FF6 addq.w #$1, d2 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    r->a[7] -= 8u;                                  /* 0x006FF8 movem.l d1-d2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    push_word(m, r, 0x0008u);                       /* 0x006FFC move.w #$8, -(a7) */
    d2w <<= 7;                                      /* 0x007000 lsl.w #$7, d2 */
    d1w <<= 1;                                      /* 0x007002 add.w d1, d1 */
    d1w = (uint16_t)(d1w + d2w);                    /* 0x007004 add.w d2, d1 */
    vram = 0x0061C000u + (uint32_t)(int32_t)(int16_t)d1w; /* 0x007006..0x007008 ext.l d1 ; addi.l #$61c000, d1 */
    r->d[1] = vram;
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, vram);                          /* 0x00700E move.l d1, -(a7) */
    push_long(m, r, 0x000070D4u);                   /* 0x007010 move.l #$70d4, -(a7) */
    push_long(m, r, 0x0000701Cu);                   /* 0x007016 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x00701C lea.l $a(a7), a7 */
    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x007020 movem.l (a7)+, d1-d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    d1w = (uint16_t)r->d[1];
    d2w = (uint16_t)(r->d[2] + 1u);                 /* 0x007024 addq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    a0 = rd32(m, a5 - 0x04B4u);                     /* 0x007026 movea.l -$4b4(a5), a0 */
    r->a[0] = a0;
    d0w = rd16(m, a0 + 6u);                         /* 0x00702A move.w $6(a0), d0 */
    if ((int16_t)d0w < 0) {                         /* 0x00702E bpl.w $7034 */
        d0w = (d0w & 0xFF00u) | (uint8_t)(~(uint8_t)d0w); /* 0x007032 not.b d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);

    r->a[7] -= 8u;                                  /* 0x007034 movem.l d1-d2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    push_word(m, r, 0x0008u);                       /* 0x007038 move.w #$8, -(a7) */
    d2w <<= 7;                                      /* 0x00703C lsl.w #$7, d2 */
    d1w <<= 1;                                      /* 0x00703E add.w d1, d1 */
    d1w = (uint16_t)(d1w + d2w);                    /* 0x007040 add.w d2, d1 */
    vram = 0x0061C000u + (uint32_t)(int32_t)(int16_t)d1w; /* 0x007042..0x007044 ext.l d1 ; addi.l #$61c000, d1 */
    r->d[1] = vram;
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, vram);                          /* 0x00704A move.l d1, -(a7) */
    push_word(m, r, 0x0008u);                       /* 0x00704C move.w #$8, -(a7) */
    push_long(m, r, r->d[0]);                       /* 0x007050 move.l d0, -(a7) */
    push_long(m, r, 0x00007058u);                   /* 0x007052 jsr $5702.l */
    if ((rc = Pb_005702(m, r)) < 0) return rc;
    r->a[7] += 12u;                                 /* 0x007058 lea.l $c(a7), a7 */
    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x00705C movem.l (a7)+, d1-d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x04B0u)); /* 0x007060 move.w -$4b0(a5), d0 */
    push_long(m, r, 0x00007068u);                   /* 0x007064 bsr.w $6d08 */
    if ((rc = Pb_006D08(m, r)) < 0) return rc;
    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w < 0) {                         /* 0x007068..0x00706C cmpi.w #$0, d0 ; bge.w $7078 */
        d0w = (uint16_t)(d0w + 8u);                 /* 0x007070..0x007076 addq.w #7, d0 ; subi.w #0, d0 ; addq.w #1, d0 */
    }
    if ((int16_t)d0w > 7) {                         /* 0x007078..0x00707C cmpi.w #$7, d0 ; ble.w $7088 */
        d0w = (uint16_t)(d0w - 8u);                 /* 0x007080..0x007086 subq.w #7, d0 ; addi.w #0, d0 ; subq.w #1, d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x04B0u, d0w);                     /* 0x007088 move.w d0, -$4b0(a5) */

    r->d[2] = set_word(r->d[2], 0x0002u);           /* 0x00708C move.w #$2, d2 */
    push_long(m, r, 0x00007094u);                   /* 0x007090 bsr.w $6d66 */
    if ((rc = Pb_006D66(m, r)) < 0) return rc;

    if ((rd8(m, a5 - 0x06ABu) & 0x10u) != 0u) {     /* 0x007094..0x00709A btst.b #$4, -$6ab(a5) ; beq.w $70ae */
        d0w = (uint16_t)(7u - rd16(m, a5 - 0x04B0u)); /* 0x00709E..0x0070A2 */
        r->d[0] = set_word(r->d[0], d0w);
        a0 = rd32(m, a5 - 0x04B4u);                 /* 0x0070A6 movea.l -$4b4(a5), a0 */
        r->a[0] = a0;
        wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) ^ (1u << (d0w & 7u)))); /* 0x0070AA bchg.b d0, $7(a0) */
    }

    if ((rd8(m, a5 - 0x06ABu) & 0x20u) == 0u) {     /* 0x0070AE..0x0070B4 btst.b #$5, -$6ab(a5) ; beq.w $6fd2 */
        r->pc = 0x00006FD2u;                        /* 0x006FD2 trap #$5 */
        return 0;
    }

    a0 = rd32(m, a5 - 0x0562u);                     /* 0x0070B8 movea.l -$562(a5), a0 */
    r->a[0] = a0;
    push_long(m, r, a0);                            /* 0x0070BC move.l a0, -(a7) */
    push_word(m, r, 0x0005u);                       /* 0x0070BE move.w #$5, -(a7) */
    push_word(m, r, 0x000Au);                       /* 0x0070C2 move.w #$a, -(a7) */
    push_long(m, r, 0x000070CCu);                   /* 0x0070C6 jsr $604a.l */
    if ((rc = Pb_00604A(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x0070CC lea.l $8(a7), a7 */
    r->pc = 0x000070D0u;                            /* 0x0070D0 trap #$5 */
    return 0;

L_0070D2:
    /* 0x0070D2 rts (no capture reaches it yet, not counted) */
    r->pc = 0x000070D2u;
    return 0;
}
