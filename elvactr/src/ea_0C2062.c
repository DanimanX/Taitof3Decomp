/* ROM 0x0C2062: refresh the camera/view block based at A4 (16.16 fixed point).
 *
 *   0C2062  tst.w 0x82A(A4) ; bpl 0x0C205A      (bpl -> clr.w 0x814(A4))
 *   0C2068  tst.w 0x80(A4) ; beq 0x0C2080
 *   0C206E  bftst ([0x9C,A4],0x20){13:1} ; seq.b d0 ; ext.w d0 ; -> 0x814(A4)
 *   0C2080  d2 = w[A4+0xA0], d3 = w[A4+0xA4]; four 16.16 adds of d2/d3 into
 *           0xE6/0xEA -> 0x816/0x81A and 0xEE/0xF2 -> 0x81E/0x822
 *   0C20C8  clr.w 0x826(A4) ; clr.l 0x5A(A4) ; clr.b 0x828(A4) ; rts
 */
#include "ea_auto.h"

int Ea_0C2062(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    uint16_t d2, d3;
    unsigned i;

    /* 0x0C2062 tst.w $82a(a4) ; 0x0C2066 bpl.b $c205a */
    if ((int16_t)rd16(m, a4 + 0x82Au) < 0) {
        /* 0x0C2068 tst.w $80(a4) ; 0x0C206C beq.b $c2080 */
        if (rd16(m, a4 + 0x80u) != 0u) {
            /* 0x0C206E bftst ([$9c,a4],$20){13:1}: memory-indirect EA, the
             * long at A4+0x9C plus the outer displacement 0x20; bit 13 of the
             * byte at that address (bit 5 of its second byte). */
            uint32_t ea = rd32(m, a4 + 0x9Cu) + 0x20u;
            unsigned one = (unsigned)((rd8(m, ea + 1u) >> 2) & 1u);   /* field offset 13 = bit 2 of byte 1 */
            /* 0x0C2078 seq.b d0: 0xFF when the field is zero */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (one ? 0x00u : 0xFFu);
            /* 0x0C207A ext.w d0 -> 0xFFFF / 0x0000 in the low word */
            r->d[0] = (r->d[0] & 0xFFFF0000u) |
                      (uint32_t)(uint16_t)(int16_t)(int8_t)r->d[0];
            /* 0x0C207C move.w d0, $814(a4) */
            wr16(m, a4 + 0x814u, (uint16_t)r->d[0]);
        }
    } else {
        wr16(m, a4 + 0x814u, 0u);              /* 0x0C205A clr.w $814(a4) */
    }

    /* 0x0C2080 move.w $a0(a4),d2 ; 0x0C2084 move.w $a4(a4),d3 */
    d2 = rd16(m, a4 + 0xA0u);
    d3 = rd16(m, a4 + 0xA4u);

    for (i = 0; i < 2u; i++) {                 /* 0x0C2088..0x0C20C4 */
        uint32_t src = (i == 0u) ? 0xE6u : 0xEEu;
        uint32_t dst = (i == 0u) ? 0x816u : 0x81Eu;

        d0 = rd32(m, a4 + src);                /* 0x0C2088 / 0x0C20A8 */
        d1 = rd32(m, a4 + src + 4u);           /* 0x0C208C / 0x0C20AC */
        d0 = (d0 & 0xFFFF0000u) | ((d0 + d2) & 0xFFFFu);   /* 0x0C2090 add.w d2,d0 */
        d1 = (d1 & 0xFFFF0000u) | ((d1 + d3) & 0xFFFFu);   /* 0x0C2092 add.w d3,d1 */
        d0 = (d0 << 16) | (d0 >> 16);                      /* 0x0C2094 swap d0 */
        d1 = (d1 << 16) | (d1 >> 16);                      /* 0x0C2096 swap d1 */
        d0 = (d0 & 0xFFFF0000u) | ((d0 + d2) & 0xFFFFu);   /* 0x0C2098 add.w d2,d0 */
        d1 = (d1 & 0xFFFF0000u) | ((d1 + d3) & 0xFFFFu);   /* 0x0C209A add.w d3,d1 */
        d0 = (d0 << 16) | (d0 >> 16);                      /* 0x0C209C swap d0 */
        d1 = (d1 << 16) | (d1 >> 16);                      /* 0x0C209E swap d1 */
        wr32(m, a4 + dst, d0);                 /* 0x0C20A0 / 0x0C20C0 */
        wr32(m, a4 + dst + 4u, d1);            /* 0x0C20A4 / 0x0C20C4 */
    }

    wr16(m, a4 + 0x826u, 0u);                  /* 0x0C20C8 clr.w */
    wr32(m, a4 + 0x5Au, 0u);                   /* 0x0C20CC clr.l */
    wr8(m, a4 + 0x828u, 0u);                   /* 0x0C20D0 clr.b */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint32_t)d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)d3;
    r->a[7] += 4u;                             /* 0x0C20D4 rts */
    return 0;
}
