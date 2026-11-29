/* ROM 0x147398: step the animated text stream held on the elevator-car/credits
 * struct at A4 (A4 = 0x401F90, set by the subsystem init at 0x14665E): once the
 * A4+0x2C 16.16 delay counter has a positive high word it reveals the next
 * NUL-terminated run of the string at A4+0x30, one glyph record per byte through
 * 0x147620 (cursor pair D0/D1 = 0x7E0000/0x1380000), stores the advanced cursor
 * back (and clears it when the following byte is also NUL), then always runs the
 * 0x1479B2 record emitter:
 *
 *   147398  tst.l $30(a4) ; beq 1473e0
 *   1473A0  A4+0x2C += 0x600 ; tst.w A4+0x2C ; ble 1473e0
 *   1473B0  A4+0x2C.w -= 1 ; A0 = long(A4+0x30) ; D0/D1 = 0x7E0000/0x1380000
 *   1473C4  D2 = next byte (0 ends) ; bsr 147620 ; repeat
 *   1473D2  long(A4+0x30) = A0 ; clear it when the next byte is 0 too
 *   1473E0  bsr 1479b2 ; rts */
#include "ea_auto.h"

int Ea_147398(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0;

    /* 0x147398 tst.l $30(a4) ; 0x14739C beq.w $1473e0 */
    if (rd32(m, a4 + 0x0030u) != 0u) {
        /* 0x1473A0 addi.l #$600,$2c(a4) ; 0x1473A8 tst.w $2c(a4) ;
         * 0x1473AC ble.w $1473e0  (the test is the HIGH word of the long) */
        wr32(m, a4 + 0x002Cu, rd32(m, a4 + 0x002Cu) + 0x00000600u);
        if ((int16_t)rd16(m, a4 + 0x002Cu) > 0) {
            /* 0x1473B0 subq.w #$1,$2c(a4) ; 0x1473B4 movea.l $30(a4),a0 ;
             * 0x1473B8 move.l #$7e0000,d0 ; 0x1473BE move.l #$1380000,d1 */
            wr16(m, a4 + 0x002Cu, (uint16_t)(rd16(m, a4 + 0x002Cu) - 1u));
            a0 = rd32(m, a4 + 0x0030u);
            r->d[0] = 0x007E0000u;
            r->d[1] = 0x01380000u;

            for (;;) {
                uint8_t b = rd8(m, a0);            /* 0x1473C4 clr.w d2 ;
                                                    * 0x1473C6 move.b (a0)+,d2 */
                a0 += 1u;
                r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint32_t)b;
                if (b == 0u)                       /* 0x1473C8 beq.w $1473d2 */
                    break;
                push_long(m, r, 0x001473D0u);      /* 0x1473CC bsr.w $147620 */
                (void)Ea_147620(m, r);
                /* 0x1473D0 bra.b $1473c4 */
            }

            /* 0x1473D2 move.l a0,$30(a4) ; 0x1473D6 tst.b (a0) ;
             * 0x1473D8 bne.w $1473e0 ; 0x1473DC clr.l $30(a4) */
            wr32(m, a4 + 0x0030u, a0);
            if (rd8(m, a0) == 0u)
                wr32(m, a4 + 0x0030u, 0u);
            r->a[0] = a0;
        }
    }

    /* 0x1473E0 bsr.w $1479b2 ; 0x1473E4 rts */
    push_long(m, r, 0x001473E4u);
    (void)Ea_1479B2(m, r);
    r->a[7] = sp + 4u;                             /* the rts pops the caller's PC */
    return 0;
}
