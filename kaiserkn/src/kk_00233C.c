/* ROM 0x00233C: divide D4 by D7.w and write one digit tile to -(A0): quotient + '0', or the fill byte D5.b while the quotient is 0. D4 = remainder. */
#include "kk_auto.h"

int Kk_00233C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t div = (uint16_t)r->d[7], q = r->d[4] / (div ? div : 1u);
    int zero = 0;                                                  /* on overflow D4 stays and Z is clear, as after the moveq #$64 / #$a of the callers */

    if (div == 0u) return -1;                                      /* zero divide exception */ /* a zero divide is an endless trap of the game */
    if (q <= 0xFFFFu) {                                            /* 0x00233C divu.w d7,d4 */
        r->d[4] = ((r->d[4] % div) << 16) | q;
        zero = q == 0u;
    }
    if (!zero) {                                                   /* 0x00233E bne.b $2344 */
        r->d[5] = set_word(r->d[5], 0x0030u);                      /* 0x002344 move.w #$30,d5 */
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)r->d[4];      /* 0x002348 move.b d4,d6 */
        r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + r->d[5])); /* 0x00234A add.w d5,d6 */
    } else {
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)r->d[5];      /* 0x002340 move.b d5,d6 ; 0x002342 bra.b $234c */
    }
    r->a[0] -= 2u;
    wr16(m, r->a[0], (uint16_t)r->d[6]);                           /* 0x00234C move.w d6,-(a0) */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                   /* 0x00234E swap d4 */
    r->d[4] = (uint32_t)(int32_t)(int16_t)r->d[4];                 /* 0x002350 ext.l d4 */
    r->a[7] += 4u;                                                 /* 0x002352 rts */
    return 0;
}
