/* ROM 0x0B1F0A: spawn pop particle and score popup for bubble cell A0, add 1 point, clear cell via 0x0B206C, and increment popped counter. */
#include "pb_auto.h"

/* ROM 0x0B206C: copy bubble cell A1 to particle slot *0x41F768, update board state/flags, and clear cell A1. */
static int sub_0B206C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2;
    uint8_t flags0, type2;

    push_long(m, r, r->d[4]);                       /* 0x0B206C movem.l d4, -(a7) */
    a2 = rd32(m, 0x0041F768u);                      /* 0x0B2070 movea.l $41f768.l, a2 */
    r->a[2] = a2;

    wr32(m, a2 + 0x00u, rd32(m, a1 + 0x00u));       /* 0x0B2076 move.l (a1), (a2) */
    wr32(m, a2 + 0x04u, rd32(m, a1 + 0x04u));       /* 0x0B2078 move.l $4(a1), $4(a2) */
    wr32(m, a2 + 0x08u, rd32(m, a1 + 0x08u));       /* 0x0B207E move.l $8(a1), $8(a2) */
    wr32(m, a2 + 0x0Cu, rd32(m, a1 + 0x0Cu));       /* 0x0B2084 move.l $c(a1), $c(a2) */
    wr8(m, a2 + 0x06u, 0u);                         /* 0x0B208A clr.b $6(a2) */
    wr8(m, a2 + 0x07u, 0u);                         /* 0x0B208E clr.b $7(a2) */
    wr8(m, a2 + 0x04u, 0u);                         /* 0x0B2092 clr.b $4(a2) */
    wr8(m, a2 + 0x05u, 0u);                         /* 0x0B2096 clr.b $5(a2) */

    flags0 = rd8(m, a1 + 0x00u);                    /* 0x0B209A btst.b #$4, (a1) */
    if ((flags0 & 0x10u) != 0u) {                   /* 0x0B209E beq.b $b210c */
        type2 = rd8(m, a1 + 0x02u);                 /* 0x0B20A0 cmpi.b #$9, $2(a1) */
        if (type2 < 9u) {                           /* 0x0B20A6 bcc.b $b20b2 */
            wr8(m, a2 + 0x04u, rd8(m, a2 + 0x08u)); /* 0x0B20A8 move.b $8(a2), $4(a2) */
            wr8(m, a2 + 0x08u, 0u);                 /* 0x0B20AE clr.b $8(a2) */
        }
        if (type2 == 0x20u) {                       /* 0x0B20B2..0x0B20B8 cmpi.b #$20, $2(a1) ; bne.b $b210c */
            uint8_t col = rd8(m, a1 + 0x04u);
            uint8_t row = rd8(m, a1 + 0x05u);
            int set_ff = 0;

            if (row == 0u) {                        /* 0x0B20BA..0x0B20BE tst.b $5(a1) ; beq.b $b2104 */
                set_ff = 1;
            } else {
                int odd_row_shift;
                if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) { /* 0x0B20C0..0x0B20DA */
                    odd_row_shift = ((row & 0x01u) != 0u);
                } else {
                    odd_row_shift = ((row & 0x01u) == 0u);
                }
                if (!odd_row_shift) {
                    uint8_t d4b = (uint8_t)(rd8(m, 0x0041F828u) - 1u); /* 0x0B20DC..0x0B20EA */
                    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
                    if (col == d4b) {
                        set_ff = 1;
                    }
                } else {
                    if (col == 0u) {                /* 0x0B20EE..0x0B20F2 */
                        set_ff = 1;
                    } else {
                        uint8_t d4b = (uint8_t)(rd8(m, 0x0041F828u) - 1u); /* 0x0B20F4..0x0B2102 */
                        r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
                        if (col == d4b) {
                            set_ff = 1;
                        }
                    }
                }
            }
            if (set_ff) {
                wr8(m, a1 + 0x02u, 0xFFu);          /* 0x0B2104 move.b #$ff, $2(a1) */
            }
        }
    } else {
        wr8(m, a1 + 0x02u, 0u);                     /* 0x0B210C move.b #$0, $2(a1) */
    }

    if ((flags0 & 0x10u) != 0u) {                   /* 0x0B2112..0x0B2140 */
        wr8(m, 0x0041F867u, rd8(m, 0x0041F867u) | 0x01u); /* 0x0B2118 bset.b #$0, $41f867.l */
    } else if ((flags0 & 0x20u) != 0u) {
        wr8(m, 0x0041F867u, rd8(m, 0x0041F867u) | 0x02u); /* 0x0B212A bset.b #$1, $41f867.l */
    } else if ((flags0 & 0x08u) != 0u) {
        wr8(m, 0x0041F867u, rd8(m, 0x0041F867u) | 0x04u); /* 0x0B213C bset.b #$2, $41f867.l */
    }

    wr8(m, a1 + 0x00u, 0u);                         /* 0x0B2144 clr.b (a1) */
    wr8(m, a1 + 0x01u, 0u);                         /* 0x0B2146 clr.b $1(a1) */
    wr8(m, a1 + 0x02u, 0u);                         /* 0x0B214A clr.b $2(a1) */

    r->d[4] = rd32(m, r->a[7]);                     /* 0x0B214E movem.l (a7)+, d4 */
    r->a[7] += 4u;
    wr16(m, 0x0041F7B2u, (uint16_t)(rd16(m, 0x0041F7B2u) + 1u)); /* 0x0B2152 addi.w #$1, $41f7b2.l */
    wr32(m, 0x0041F768u, rd32(m, 0x0041F768u) + 0x10u);          /* 0x0B215A addi.l #$10, $41f768.l */
    r->a[7] += 4u;                                  /* 0x0B2164 rts */
    return 0;
}

int Pb_0B1F0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save1_sp, save2_sp;
    uint32_t a0_player;
    uint8_t d4b;

    r->a[7] -= 8u;                                  /* 0x0B1F0A movem.l a0-a1, -(a7) */
    save1_sp = r->a[7];
    wr32(m, save1_sp + 0u, r->a[0]);
    wr32(m, save1_sp + 4u, r->a[1]);

    r->a[1] = r->a[0];                              /* 0x0B1F0E movea.l a0, a1 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | 0x48u;      /* 0x0B1F10 move.b #$48, d4 */
    push_long(m, r, 0x000B1F18u);                   /* 0x0B1F14 bsr.w $b2166 */
    if (Pb_0B2166(m, r) < 0) return -1;

    r->a[7] -= 12u;                                 /* 0x0B1F18 movem.l a0-a2, -(a7) */
    save2_sp = r->a[7];
    wr32(m, save2_sp + 0u, r->a[0]);
    wr32(m, save2_sp + 4u, r->a[1]);
    wr32(m, save2_sp + 8u, r->a[2]);

    a0_player = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x00413510u : 0x00413410u; /* 0x0B1F1C..0x0B1F30 */
    r->a[0] = a0_player;
    r->a[2] = a0_player + 0x7Cu;                    /* 0x0B1F32..0x0B1F34 movea.l a0, a2 ; adda.l #$7c, a2 */
    wr32(m, r->a[2], 1u);                           /* 0x0B1F3A move.l #$1, (a2) */
    push_long(m, r, 0x000B1F46u);                   /* 0x0B1F40 jsr $b4752.l */
    if (Pb_0B4752(m, r) < 0) return -1;

    r->a[0] = rd32(m, save2_sp + 0u);               /* 0x0B1F46 movem.l (a7)+, a0-a2 */
    r->a[1] = rd32(m, save2_sp + 4u);
    r->a[2] = rd32(m, save2_sp + 8u);
    r->a[7] = save2_sp + 12u;

    d4b = rd8(m, r->a[1] + 2u);                     /* 0x0B1F4A move.b $2(a1), d4 */
    if (rd16(m, 0x0041F76Cu) == 1u && rd16(m, 0x0041F76Eu) != 2u) { /* 0x0B1F4E..0x0B1F60 */
        d4b = (uint8_t)(d4b + 0x3Fu);               /* 0x0B1F62 addi.b #$3f, d4 */
    } else {
        d4b = (uint8_t)(d4b + 0x30u);               /* 0x0B1F68 addi.b #$30, d4 */
    }
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;

    push_long(m, r, 0x000B1F70u);                   /* 0x0B1F6C bsr.w $b2166 */
    if (Pb_0B2166(m, r) < 0) return -1;

    push_long(m, r, 0x000B1F74u);                   /* 0x0B1F70 bsr.w $b206c */
    if (sub_0B206C(m, r) < 0) return -1;

    r->a[7] -= 12u;                                 /* 0x0B1F74 movem.l a0-a2, -(a7) */
    save2_sp = r->a[7];
    wr32(m, save2_sp + 0u, r->a[0]);
    wr32(m, save2_sp + 4u, r->a[1]);
    wr32(m, save2_sp + 8u, r->a[2]);

    a0_player = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x00413510u : 0x00413410u; /* 0x0B1F78..0x0B1F8C */
    r->a[0] = a0_player;
    wr16(m, a0_player + 0x3Au, (uint16_t)(rd16(m, a0_player + 0x3Au) + 1u)); /* 0x0B1F8E addq.w #$1, $3a(a0) */

    r->a[0] = rd32(m, save2_sp + 0u);               /* 0x0B1F92 movem.l (a7)+, a0-a2 */
    r->a[1] = rd32(m, save2_sp + 4u);
    r->a[2] = rd32(m, save2_sp + 8u);
    r->a[7] = save2_sp + 12u;

    r->a[0] = rd32(m, save1_sp + 0u);               /* 0x0B1F96 movem.l (a7)+, a0-a1 */
    r->a[1] = rd32(m, save1_sp + 4u);
    r->a[7] = save1_sp + 8u;
    r->a[7] += 4u;                                  /* 0x0B1F9A rts */
    return 0;
}
