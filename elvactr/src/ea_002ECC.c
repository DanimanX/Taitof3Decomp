/* ROM 0x002ECC: tick the 4x8 effect-slot table at A5+0x9EAE. For every slot
 * whose countdown is positive, decrement it; when it hits zero take the byte in
 * the parallel table A5+0x9E8F (the effect kind), clear it and queue the
 * 6-byte record 0x58F (group, slot, kind) through the A5-0x7E2C staging block
 * and 0x002E8C. All registers are saved/restored, only the sprite write
 * pointer at 0xC00480 and the tables change. */
#include "ea_auto.h"

int Ea_002ECC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t e_d0 = r->d[0], e_d1 = r->d[1], e_d2 = r->d[2];
    uint32_t e_d3 = r->d[3], e_d4 = r->d[4];
    uint32_t e_a0 = r->a[0], e_a1 = r->a[1], e_a2 = r->a[2];
    uint16_t d1, d2, d3, d4, ctr;

    /* 0x002ED0 lea.l $c00000.l,a1 ; 0x002ED6 move.w $480(a1),d1 ; lsr.w #$1,d1 */
    r->a[1] = 0x00C00000u;
    d1 = (uint16_t)(rd16(m, 0x00C00480u) >> 1);
    r->d[1] = set_word(r->d[1], d1);
    d2 = 1u;                                       /* 0x002EDC move.w #$1,d2 */
    d4 = 4u;                                       /* 0x002EE0 move.w #$4,d4 */
    ctr = d4;                                      /* 0x002EE4 bra.b $2f2a */

    for (;;) {
        uint32_t a2;
        uint16_t d0;

        ctr = (uint16_t)(ctr - 1u);                /* 0x002F2A dbra d4,$2ee6 */
        if (ctr == 0xFFFFu)
            break;
        d3 = 1u;                                   /* 0x002EE6 moveq #$1,d3 */
        for (;;) {
            d0 = (uint16_t)(d2 - 1u);              /* 0x002EE8 move.w d2,d0 ; subi.w #$1,d0 */
            d0 = (uint16_t)(d0 << 3);              /* 0x002EEE asl.w #$3,d0 */
            d0 = (uint16_t)((d0 & 0xFF00u) | (uint8_t)((uint8_t)d0 + (uint8_t)d3)); /* 0x002EF0 add.b d3,d0 */
            a2 = a5 - 0x6152u + (uint32_t)(int32_t)(int16_t)d0 * 2u; /* 0x002EF2 lea.l $9eae(a5,d0.w*2) */
            if (rd16(m, a2) != 0u && (int16_t)rd16(m, a2) >= 0) { /* 0x002EF8 tst.w ; beq ; 0x002EFC bmi */
                wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u)); /* 0x002EFE subq.w #$1,(a2) */
                if (rd16(m, a2) == 0u) {           /* 0x002F00 bne.b $2f20 */
                    uint32_t a2b = a5 - 0x6171u +
                                   (uint32_t)(int32_t)(int16_t)d0; /* 0x002F02 lea.l $9e8f(a5,d0.w) */
                    d0 = (uint16_t)((d0 & 0xFF00u) | rd8(m, a2b)); /* 0x002F08 move.b (a2),d0 */
                    if ((uint8_t)d0 != 0u) {       /* 0x002F0A beq.b $2f20 */
                        wr8(m, a2b, 0x00u);        /* 0x002F0C clr.b (a2) */
                        a2 = a5 - 0x7E2Cu;         /* 0x002F0E lea.l -$7e2c(a5),a2 */
                        wr16(m, a2, 0x058Fu); a2 += 2u; /* 0x002F12 move.w #$58f,(a2)+ */
                        wr8(m, a2, (uint8_t)d2); a2 += 1u; /* 0x002F16 */
                        wr8(m, a2, (uint8_t)d3); a2 += 1u; /* 0x002F18 */
                        wr8(m, a2, (uint8_t)d0); a2 += 1u; /* 0x002F1A */
                        r->a[2] = a2;
                        r->a[1] = 0x00C00000u;
                        r->d[1] = set_word(r->d[1], d1);
                        push_long(m, r, 0x002F20u);    /* 0x002F1C bsr.w $2e8c */
                        (void)Ea_002E8C(m, r);
                        d1 = (uint16_t)r->d[1];        /* the callee advanced the index */
                    }
                }
            }
            d3 = (uint16_t)(d3 + 1u);              /* 0x002F20 addq.w #$1,d3 */
            if (d3 > 8u)                           /* 0x002F22 cmpi.w #$8,d3 ; bls.b $2ee8 */
                break;
        }
        d2 = (uint16_t)(d2 + 1u);                  /* 0x002F28 addq.w #$1,d2 */
    }

    d1 = (uint16_t)(d1 + d1);                      /* 0x002F2E add.w d1,d1 */
    wr16(m, 0x00C00480u, d1);                      /* 0x002F30 move.w d1,$480(a1) */

    /* 0x002F34 movem.l (a7)+,d0-d4/a0-a2 : everything is restored */
    r->d[0] = e_d0; r->d[1] = e_d1; r->d[2] = e_d2; r->d[3] = e_d3; r->d[4] = e_d4;
    r->a[0] = e_a0; r->a[1] = e_a1; r->a[2] = e_a2;
    r->a[7] = sp + 4u;                             /* 0x002F38 rts */
    return 0;
}
