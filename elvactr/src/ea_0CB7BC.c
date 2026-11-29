/* ROM 0x0CB7BC: derive two scroll/offset words for the next stage band.
 * D1 = (A5+0x1BC8 >> 1) + (A5+0x1C4A arithmetic >> 6) lands at A5-0x7F12, and
 * ((A5+0x1BCC - 0x3A0) >> 2) lands at A5-0x7F0E. Both shifts are arithmetic
 * word shifts; the add/subi wrap in 16 bits.
 *
 *   0CB7BC  move.w $1c4a(a5),d0 ; asr.w #$6,d0
 *   0CB7C2  move.w $1bc8(a5),d1 ; asr.w #$1,d1
 *   0CB7C8  add.w d0,d1 ; move.w d1,-$7f12(a5)
 *   0CB7CE  move.w #$fc60,d0 ; add.w $1bcc(a5),d0 ; asr.w #$2,d0
 *   0CB7D8  subi.w #$80,d0 ; move.w d0,-$7f0e(a5) ; rts */
#include "ea_auto.h"

int Ea_0CB7BC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d0, d1;

    d0 = (uint16_t)((int16_t)rd16(m, a5 + 0x1C4Au) >> 6);    /* 0x0CB7BC/0x0CB7C0 */
    r->d[0] = set_word(r->d[0], d0);
    d1 = (uint16_t)((int16_t)rd16(m, a5 + 0x1BC8u) >> 1);    /* 0x0CB7C2/0x0CB7C6 */
    r->d[1] = set_word(r->d[1], d1);
    d1 = (uint16_t)(d1 + d0);                                /* 0x0CB7C8 add.w d0,d1 */
    r->d[1] = set_word(r->d[1], d1);
    wr16(m, a5 - 0x7F12u, d1);                               /* 0x0CB7CA */

    d0 = (uint16_t)(0xFC60u + rd16(m, a5 + 0x1BCCu));        /* 0x0CB7CE/0x0CB7D2 */
    d0 = (uint16_t)((int16_t)d0 >> 2);                       /* 0x0CB7D6 asr.w #$2 */
    d0 = (uint16_t)(d0 - 0x0080u);                           /* 0x0CB7D8 subi.w #$80 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a5 - 0x7F0Eu, d0);                               /* 0x0CB7DC */

    r->a[7] += 4u;                                           /* 0x0CB7E0 rts */
    return 0;
}
