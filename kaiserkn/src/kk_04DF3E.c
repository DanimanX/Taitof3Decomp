/* ROM 0x04DF3E: tick randomized-timer stage script object (A2) via 0x04DC7C, step timer via 0x04DB2C, and draw via 0x04DBA4. */
#include "kk_auto.h"

int Kk_04DF3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6 = rd32(m, a2 - 8u);                                /* 0x04DF3E movea.l -$8(a2), a6 */

    r->a[6] = a6;
    r->a[4] = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)rd16(m, a2)); /* 0x04DF42..0x04DF44 movea.l a6, a4 ; adda.w (a2), a4 */

    push_long(m, r, 0x0004DF4Au);                                  /* 0x04DF46 jsr $4dc7c(pc) */
    r->a[7] += 4u;                                                 /* 0x04DC7A / 0x04DCA8 rts, 0x04DC94 addq.l #$4, a7 */
    if (rd8(m, a5 + 0x5EA0u) != 0u) {                              /* 0x04DC7C..0x04DC80 tst.b $5ea0(a5) ; beq */
        /* 0x04DC82 */
        uint16_t d0w = rd16(m, a2 + 2u);
        uint32_t a0 = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d0w);
        uint32_t a1 = rd32(m, a0);

        r->d[0] = set_word(r->d[0], d0w);
        r->a[0] = a0;
        r->a[1] = a1;
        if (a1 == 1u) {
            wr16(m, a2 + 2u, (uint16_t)(d0w + 4u));
        } else {
            r->a[4] = a0;
            r->a[0] = a0 + 4u;
            wr16(m, a2, d0w);
            d0w = (uint16_t)(d0w + 4u);
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a2 + 2u, d0w);
            switch (a1) {
            case 0x0004DCAAu:
                return Kk_04DCAA(m, r);
            case 0x0004DEACu:
                return Kk_04DEAC(m, r);
            default:
                r->pc = a1;                                        /* 0x04DCA2 jmp (a1): the dispatcher goes on there */
                return 0;
            }
        }
    }

    r->d[2] = 0u;                                                  /* 0x04DF4A moveq #0, d2 */
    r->d[3] = 0u;                                                  /* 0x04DF4C moveq #0, d3 */
    r->d[4] = (uint32_t)rd16(m, a6 + 8u);                          /* 0x04DF4E..0x04DF50 moveq #0, d4 ; move.w $8(a6), d4 */
    r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));              /* 0x04DF54 move.w $a(a6), d5 */
    if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                       /* 0x04DF58..0x04DF5E btst.b #0, $13a9(a5) ; bne */
        push_long(m, r, 0x0004DF66u);                              /* 0x04DF62 jsr $4db2c(pc) */
        if (Kk_04DB2C(m, r) < 0) return -1;
    }
    return Kk_04DBA4(m, r);                                    /* 0x04DF66 bra.w $4dba4 */
}
