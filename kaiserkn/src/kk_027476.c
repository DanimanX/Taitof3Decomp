/* ROM 0x027476: compute 0x100 - ((sin(D7.w) & 0xFFFF) >> 6), clamped to 0x00FF unsigned, into D0.w and D2.w. */
#include "kk_auto.h"

int Kk_027476(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[7];                              /* 0x027476 move.w d7, d0 */

    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x0002747Eu);                                  /* 0x027478 jsr $2a182.l */
    if (Kk_02A182(m, r) < 0) {
        return -1;
    }

    d0w = (uint16_t)((uint16_t)r->d[0] >> 6);                      /* 0x02747E lsr.w #6, d0 */
    d0w = (uint16_t)(0u - d0w);                                    /* 0x027480 neg.w d0 */
    d0w = (uint16_t)(d0w + 0x0100u);                               /* 0x027482 addi.w #$100, d0 */
    if (d0w > 0x00FFu) {                                           /* 0x027486..0x02748A cmpi.w #$ff, d0 ; bls.b $27490 */
        d0w = 0x00FFu;                                             /* 0x02748C move.w #$ff, d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[2] = set_word(r->d[2], d0w);                              /* 0x027490 move.w d0, d2 */
    r->a[7] += 4u;                                                 /* 0x027492 rts */
    return 0;
}
