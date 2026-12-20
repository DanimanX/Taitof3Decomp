/* ROM 0x03A36A: advance PRNG via 0x001FFA, pack ((D0 & 0xC) + 4) << 16, and tail-jump to 0x02ABAA. */
#include "kk_auto.h"

int Kk_03A36A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint32_t d0;
    uint16_t d2w;

    push_long(m, r, 0x0003A36Eu);                                  /* 0x03A36A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }

    d0w = (uint16_t)(r->d[0] & 0x000Cu);                           /* 0x03A36E andi.w #$c, d0 */
    d0w = (uint16_t)(d0w + 4u);                                    /* 0x03A372 addq.w #$4, d0 */
    d0 = set_word(r->d[0], d0w);
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x03A374 swap d0 */
    d0 &= 0xFFFF0000u;                                             /* 0x03A376 move.w #$0, d0 */
    r->d[0] = d0;

    /* 0x03A37A jmp $2abaa.l */
    /* ROM 0x02ABAA: take abs(D2.w) and compare against D0.w (0); returns -1 via 0x02A516 when D2.w == 0. */
    d2w = (uint16_t)(r->d[2] & 0xFFFFu);                           /* 0x02ABAA tst.w d2 */
    if ((d2w & 0x8000u) != 0u) {                                   /* 0x02ABAC bpl.b $2abb0 */
        d2w = (uint16_t)(-(int16_t)d2w);                           /* 0x02ABAE neg.w d2 */
        r->d[2] = set_word(r->d[2], d2w);
    }
    if (d2w == (uint16_t)(d0 & 0xFFFFu)) {                         /* 0x02ABB0..0x02ABB4 cmp.w d0,d2 ; bhi ; beq $2a516 */
        return Kk_02A516(m, r);
    }
    /* 0x02ABEC (no capture reaches it yet, not counted) */
    return -1;
}
