/* ROM 0x13707C: step the countdown word at A4+6 down by 0xFF, then store the
 * new value once into playfield RAM - at 0x6262F0 counting up when A5-0x7EC2 is
 * clear, or at 0x6263CE (the `move.w d2,-(a0)` after lea 0x6263D0) counting
 * down when it is set - and continue in the banner animator Ea_137010 (tail
 * call, no return address pushed). */
#include "ea_auto.h"

int Ea_13707C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2, a0;
    uint16_t v;

    /* 0x13707C subi.w #$ff,$6(a4) ; 0x137082 move.w $6(a4),d0 */
    v = (uint16_t)(rd16(m, a4 + 0x0006u) - 0x00FFu);
    wr16(m, a4 + 0x0006u, v);
    d0 = set_word(r->d[0], v);
    d1 = set_word(r->d[1], 0u);                     /* 0x137094 move.w #$0,d1 */
    d2 = set_word(r->d[2], v);                      /* 0x137098 move.w d0,d2 */

    if (rd16(m, a5 - 0x7EC2u) == 0u) {              /* 0x137086 tst.w ; bne.b */
        a0 = 0x006262F0u;                           /* 0x13708E */
        wr16(m, a0, (uint16_t)d2);                  /* 0x13709A move.w d2,(a0)+ */
        a0 += 2u;
    } else {
        a0 = 0x006263D0u;                           /* 0x1370A4 */
        a0 -= 2u;                                   /* 0x1370B0 move.w d2,-(a0) */
        wr16(m, a0, (uint16_t)d2);
    }
    d1 = set_word(d1, 0xFFFFu);                     /* 0x13709C/0x1370B2 dbra d1 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    return Ea_137010(m, r);                          /* 0x1370B6 bra.w $137010 */
}
