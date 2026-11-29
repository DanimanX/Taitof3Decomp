/* ROM 0x159F14: refill the gfx band from the two words at A4+0xD8/A4+0xDA.
 * The pair is pushed (D0 first, D2 on top of it) together with the destination
 * pointer 0x626200, then 0x150F92 copies the band out of 0x41DB64; the three
 * arguments are dropped afterwards and A5+0x4DC8 is cleared.
 *
 *   159F14  move.w $d8(a4),d0 ; move.w $da(a4),d2
 *   159F1C  move.w d2,-(a7) ; move.w d0,-(a7) ; pea.l $626200.l
 *   159F26  jsr $150f92.l ; lea.l $8(a7),a7
 *   159F30  move.w #$0,$4dc8(a5) ; rts */
#include "ea_auto.h"

int Ea_159F14(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x00D8u));  /* 0x159F14 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x00DAu));  /* 0x159F18 */

    push_word(m, r, (uint16_t)r->d[2]);                  /* 0x159F1C */
    push_word(m, r, (uint16_t)r->d[0]);                  /* 0x159F1E */
    push_long(m, r, 0x00626200u);                        /* 0x159F20 pea.l */
    push_long(m, r, 0x159F2Cu);                          /* 0x159F26 jsr $150f92.l */
    (void)Ea_150F92(m, r);
    r->a[7] += 8u;                                       /* 0x159F2C lea.l $8(a7),a7 */

    wr16(m, r->a[5] + 0x4DC8u, 0x0000u);                 /* 0x159F30 */
    r->a[7] += 4u;                                       /* 0x159F36 rts */
    return 0;
}
