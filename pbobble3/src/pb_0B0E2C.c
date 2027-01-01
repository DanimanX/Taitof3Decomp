/* ROM 0x0B0E2C: shift/scroll bubble grid rows by one row and adjust Y offsets by +/-8 pixels. */
#include "pb_auto.h"

int Pb_0B0E2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t a1, a2;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint16_t d0w, d1w;
    uint8_t flags38;

    flags38 = (uint8_t)(rd8(m, 0x0041F838u) ^ 0x02u); /* 0x0B0E2C bchg.b #$1, $41f838.l */
    wr8(m, 0x0041F838u, flags38);
    wr16(m, a0 + 0x1Au, 0u);                        /* 0x0B0E34 clr.w $1a(a0) */
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & ~0x80u)); /* 0x0B0E38 bclr.b #$7, $41f841.l */
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & ~0x40u)); /* 0x0B0E40 bclr.b #$6, $41f841.l */
    wr8(m, a0 + 0x16u, 0u);                         /* 0x0B0E48 clr.b $16(a0) */
    wr8(m, a0 + 0x17u, 0u);                         /* 0x0B0E4C clr.b $17(a0) */

    a2 = a4;                                        /* 0x0B0E50 movea.l a4, a2 */
    a1 = a4;                                        /* 0x0B0E52 movea.l a4, a1 */
    d1 = (uint32_t)rd8(m, 0x0041F828u);             /* 0x0B0E54..0x0B0E56 moveq #$0, d1 ; move.b $41f828.l, d1 */
    d1w = (uint16_t)(d1 << 4);                      /* 0x0B0E5C lsl.w #$4, d1 */
    d1 = set_word(d1, d1w);
    a1 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x0B0E5E adda.w d1, a1 */

    d0w = rd16(m, 0x0041F788u);                     /* 0x0B0E60 move.w $41f788.l, d0 */
    d1 = (uint32_t)rd8(m, 0x0041F828u);             /* 0x0B0E66..0x0B0E68 moveq #$0, d1 ; move.b $41f828.l, d1 */
    d0w = (uint16_t)(d0w - (uint16_t)d1);           /* 0x0B0E6E sub.w d1, d0 */

    for (;;) {
        uint8_t b5 = rd8(m, a2 + 5u);               /* 0x0B0E70 tst.b $5(a2) */

        if (b5 != 0u) {                             /* 0x0B0E74 bne.w $b0ed2 */
            goto L_0B0ED2;
        }
        if (rd16(m, 0x0041F76Eu) == 0u) {           /* 0x0B0E78..0x0B0E80 cmpi.w #$0, $41f76e.l ; beq.w $b0ed2 */
            goto L_0B0ED2;
        }
        if (rd16(m, 0x0041F76Eu) == 1u) {           /* 0x0B0E84..0x0B0E8C cmpi.w #$1, $41f76e.l ; beq.w $b0ed2 */
            goto L_0B0ED2;
        }

        if ((rd8(m, 0x0041F838u) & 0x02u) != 0u) {  /* 0x0B0E90..0x0B0E98 btst.b #$1, $41f838.l ; bne.b $b0eaa */
            goto L_0B0EAA;
        }
        {
            uint8_t lim = (uint8_t)(rd8(m, 0x0041F828u) - 1u); /* 0x0B0E9A..0x0B0EA0 move.b $41f828.l, d1 ; subi.b #$1, d1 */
            d1 = (d1 & 0xFFFFFF00u) | lim;
            if (rd8(m, a2 + 4u) == lim) {           /* 0x0B0EA4..0x0B0EA8 cmp.b $4(a2), d1 ; beq.b $b0ec4 */
                wr8(m, a2 + 2u, 0xFFu);             /* 0x0B0EC4 move.b #$ff, $2(a2) */
                wr8(m, a2, 0u);                     /* 0x0B0ECA clr.b (a2) */
                wr8(m, a2 + 1u, 0u);                /* 0x0B0ECC clr.b $1(a2) */
                goto L_0B0EB4;                      /* 0x0B0ED0 bra.b $b0eb4 */
            }
        }

L_0B0EAA:
        wr8(m, a2, 0x80u);                          /* 0x0B0EAA move.b #$80, (a2) */
        wr8(m, a2 + 2u, 0x20u);                     /* 0x0B0EAE move.b #$20, $2(a2) */
L_0B0EB4:
        wr8(m, a1 + 2u, 0u);                        /* 0x0B0EB4 move.b #$0, $2(a1) */
        wr8(m, a1, 0u);                             /* 0x0B0EBA clr.b (a1) */
        wr8(m, a1 + 1u, 0u);                        /* 0x0B0EBC clr.b $1(a1) */
        goto L_0B0F52;                              /* 0x0B0EC0 bra.w $b0f52 */

L_0B0ED2:
        wr32(m, a2, rd32(m, a1));                   /* 0x0B0ED2 move.l (a1), (a2) */
        wr16(m, a2 + 6u, rd16(m, a1 + 6u));         /* 0x0B0ED4 move.w $6(a1), $6(a2) */
        wr32(m, a2 + 8u, rd32(m, a1 + 8u));         /* 0x0B0EDA move.l $8(a1), $8(a2) */
        if (rd8(m, a2 + 2u) == 0xFFu) {             /* 0x0B0EE0..0x0B0EE6 cmpi.b #$ff, $2(a2) ; bne.b $b0eee */
            wr8(m, a2 + 2u, 0u);                    /* 0x0B0EE8 move.b #$0, $2(a2) */
        }
        wr8(m, a1 + 2u, 0u);                        /* 0x0B0EEE move.b #$0, $2(a1) */
        wr8(m, a1, 0u);                             /* 0x0B0EF4 clr.b (a1) */
        wr8(m, a1 + 1u, 0u);                        /* 0x0B0EF6 clr.b $1(a1) */

        if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {  /* 0x0B0EFA..0x0B0F02 btst.b #$1, $41f838.l ; bne.b $b0f0e */
            if ((rd8(m, a2 + 5u) & 0x01u) != 0u) {  /* 0x0B0F04..0x0B0F0A btst.b #$0, $5(a2) ; bne.b $b0f28 */
                goto L_0B0F28;
            }
            goto L_0B0F16;                          /* 0x0B0F0C bra.b $b0f16 */
        } else {
            if ((rd8(m, a2 + 5u) & 0x01u) == 0u) {  /* 0x0B0F0E..0x0B0F14 btst.b #$0, $5(a2) ; beq.b $b0f28 */
                goto L_0B0F28;
            }
        }

L_0B0F16:
        {
            uint8_t lim = (uint8_t)(rd8(m, 0x0041F828u) - 1u); /* 0x0B0F16..0x0B0F1C move.b $41f828.l, d1 ; subi.b #$1, d1 */
            d1 = (d1 & 0xFFFFFF00u) | lim;
            if (rd8(m, a2 + 4u) == lim) {           /* 0x0B0F20..0x0B0F24 cmp.b $4(a2), d1 ; beq.b $b0f46 */
                goto L_0B0F46;
            }
            goto L_0B0F52;                          /* 0x0B0F26 bra.b $b0f52 */
        }

L_0B0F28:
        if (rd8(m, a2 + 4u) == 0u) {                /* 0x0B0F28..0x0B0F2C tst.b $4(a2) ; beq.b $b0f3e */
            goto L_0B0F3E;
        }
        {
            uint8_t lim = (uint8_t)(rd8(m, 0x0041F828u) - 1u); /* 0x0B0F2E..0x0B0F34 move.b $41f828.l, d1 ; subi.b #$1, d1 */
            d1 = (d1 & 0xFFFFFF00u) | lim;
            if (rd8(m, a2 + 4u) != lim) {           /* 0x0B0F38..0x0B0F3C cmp.b $4(a2), d1 ; bne.b $b0f52 */
                goto L_0B0F52;
            }
        }

L_0B0F3E:
        if (rd8(m, a2 + 2u) == 0x20u) {             /* 0x0B0F3E..0x0B0F44 cmpi.b #$20, $2(a2) ; beq.b $b0f52 */
            goto L_0B0F52;
        }

L_0B0F46:
        wr8(m, a2 + 2u, 0xFFu);                     /* 0x0B0F46 move.b #$ff, $2(a2) */
        wr8(m, a2, 0u);                             /* 0x0B0F4C clr.b (a2) */
        wr8(m, a2 + 1u, 0u);                        /* 0x0B0F4E clr.b $1(a2) */

L_0B0F52:
        {
            uint8_t bit1_38 = (uint8_t)((rd8(m, 0x0041F838u) & 0x02u) != 0u);
            uint8_t bit0_5 = (uint8_t)((rd8(m, a2 + 5u) & 0x01u) != 0u);
            uint16_t y = rd16(m, a2 + 0x0Cu);
            if (bit1_38 == bit0_5) {                /* 0x0B0F52..0x0B0F6C */
                y = (uint16_t)(y + 8u);             /* 0x0B0F76 addi.w #$8, $c(a2) */
            } else {
                y = (uint16_t)(y - 8u);             /* 0x0B0F6E..0x0B0F74 subi.w #$8, $c(a2) ; bra.b $b0f7c */
            }
            wr16(m, a2 + 0x0Cu, y);
        }

        a1 += 0x10u;                                /* 0x0B0F7C adda.l #$10, a1 */
        a2 += 0x10u;                                /* 0x0B0F82 adda.l #$10, a2 */
        if (d0w-- == 0u) break;                     /* 0x0B0F88 dbra d0, $b0e70 */
    }

    d0 = (uint32_t)rd8(m, 0x0041F828u);             /* 0x0B0F8C..0x0B0F8E moveq #$0, d0 ; move.b $41f828.l, d0 */
    d0w = (uint16_t)(d0 - 1u);                      /* 0x0B0F94 subi.w #$1, d0 */
    for (;;) {
        uint8_t bit1_38 = (uint8_t)((rd8(m, 0x0041F838u) & 0x02u) != 0u);
        uint8_t bit0_5 = (uint8_t)((rd8(m, a2 + 5u) & 0x01u) != 0u);
        uint16_t y = rd16(m, a2 + 0x0Cu);
        if (bit1_38 == bit0_5) {                    /* 0x0B0F98..0x0B0FB2 */
            y = (uint16_t)(y + 8u);                 /* 0x0B0FBC addi.w #$8, $c(a2) */
        } else {
            y = (uint16_t)(y - 8u);                 /* 0x0B0FB4..0x0B0FBA subi.w #$8, $c(a2) ; bra.b $b0fc2 */
        }
        wr16(m, a2 + 0x0Cu, y);
        a2 += 0x10u;                                /* 0x0B0FC2 adda.l #$10, a2 */
        if (d0w-- == 0u) break;                     /* 0x0B0FC8 dbra d0, $b0f98 */
    }

    r->d[0] = set_word(d0, d0w);
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] = sp + 4u;                              /* 0x0B0FCC rts */
    return 0;
}
