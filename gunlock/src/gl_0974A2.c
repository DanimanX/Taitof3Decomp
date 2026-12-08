/* ROM 0x0974A2: map the phase counter A4+0xA4 to the four per-axis step
 * words A4+0xC0..0xC6: 0 clears them, 0x3F loads the single-byte tail values
 * 5/6/8/6, any other phase stores phase*0x14, *0x18, *0x21, *0x18.  The whole
 * body is skipped when the counter already equals A4+0xA6. */
#include "gl_auto.h"

int Gl_0974A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;

    /* 0x0974A2 move.w $a4(a4), d0 ; 0x0974A6 cmp.w $a6(a4), d0 ; 0x0974AA beq $9750e */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0xA4u);
    d1 = r->d[1];
    if ((uint16_t)d0 == rd16(m, a4 + 0xA6u)) {
        r->d[0] = d0;
        r->a[7] += 4u;                          /* 0x09750E rts */
        return 0;
    }

    /* 0x0974AC tst.w d0 ; 0x0974AE beq $974e4 */
    if ((uint16_t)d0 == 0u) {
        /* 0x0974E4 clr.w $c0(a4) ; 0x0974E8 clr.w $c2(a4) ;
         * 0x0974EC clr.w $c4(a4) ; 0x0974F0 clr.w $c6(a4) */
        wr16(m, a4 + 0xC0u, 0u);
        wr16(m, a4 + 0xC2u, 0u);
        wr16(m, a4 + 0xC4u, 0u);
        wr16(m, a4 + 0xC6u, 0u);
        r->d[0] = d0;
        r->d[1] = d1;
        r->a[7] += 4u;                          /* 0x09750E rts */
        return 0;
    }

    /* 0x0974B0 cmpi.w #$3f, d0 ; 0x0974B4 beq $974f6 */
    if ((uint16_t)d0 == 0x003Fu) {
        /* 0x0974F6 move.b #$5, $c0(a4) ; 0x0974FC move.b #$6, $c2(a4) ;
         * 0x097502 move.b #$8, $c4(a4) ; 0x097508 move.b #$6, $c6(a4) */
        wr8(m, a4 + 0xC0u, 5u);
        wr8(m, a4 + 0xC2u, 6u);
        wr8(m, a4 + 0xC4u, 8u);
        wr8(m, a4 + 0xC6u, 6u);
        r->d[0] = d0;
        r->d[1] = d1;
        r->a[7] += 4u;                          /* 0x09750E rts */
        return 0;
    }

    /* 0x0974B6 move.w $a4(a4), d0 ; 0x0974BA move.w d0, d1 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0xA4u);
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)d0;

    /* 0x0974BC muls.w #$14, d0 ; 0x0974C0 move.w d0, $c0(a4) */
    d0 = (uint32_t)((int32_t)(int16_t)d0 * 0x14);
    wr16(m, a4 + 0xC0u, (uint16_t)d0);
    /* 0x0974C4 move.w d1, d0 ; 0x0974C6 muls.w #$18, d0 ; 0x0974CA move.w d0, $c2(a4) */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)d1;
    d0 = (uint32_t)((int32_t)(int16_t)d0 * 0x18);
    wr16(m, a4 + 0xC2u, (uint16_t)d0);
    /* 0x0974CE move.w d1, d0 ; 0x0974D0 muls.w #$21, d0 ; 0x0974D4 move.w d0, $c4(a4) */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)d1;
    d0 = (uint32_t)((int32_t)(int16_t)d0 * 0x21);
    wr16(m, a4 + 0xC4u, (uint16_t)d0);
    /* 0x0974D8 move.w d1, d0 ; 0x0974DA muls.w #$18, d0 ; 0x0974DE move.w d0, $c6(a4) */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)d1;
    d0 = (uint32_t)((int32_t)(int16_t)d0 * 0x18);
    wr16(m, a4 + 0xC6u, (uint16_t)d0);

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                              /* 0x09750E rts */
    return 0;
}
