/* ROM 0x087432: compute clamped inverse sine value from angle D7.w via 0x02A182 into D0.w and D2.w. */
#include "kk_auto.h"

int Kk_087432(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                /* 0x087432 move.w d7,d0 */
    push_long(m, r, 0x0008743Au);                                  /* 0x087434 jsr $2a182.l */
    Kk_02A182(m, r);

    d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    d0w >>= 6;                                                     /* 0x08743A lsr.w #$6,d0 */
    d0w = (uint16_t)(-(int16_t)d0w);                               /* 0x08743C neg.w d0 */
    d0w = (uint16_t)(d0w + 0x0100u);                               /* 0x08743E addi.w #$100,d0 */
    if (d0w > 0x00FFu) {                                           /* 0x087442..0x087446 cmpi.w #$ff,d0 ; bls.b $8744c */
        d0w = 0x00FFu;                                             /* 0x087448 move.w #$ff,d0 */
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[2] = set_word(r->d[2], d0w);                              /* 0x08744C move.w d0,d2 */
    r->a[7] += 4u;                                                 /* 0x08744E rts */
    return 0;
}
