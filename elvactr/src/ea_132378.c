/* ROM 0x132378: init the 5-entry 0x20-stride block at A5-0x4F70 and set the
 * stage/timer word A5+0x34EE to 0x46:
 *
 *   132378  move.w #$46,A5+0x34EE
 *   13237E  A0 = A5-0x4F70 ; D0 = 0x20 ; D1 = 4
 *   132388  clear.w (A0) ; A0 += D0 ; dbra D1 -> 5 words cleared
 *   132390  rts
 *
 * D0 keeps 0x20, D1 ends 0xFFFF, A0 ends base+0xA0. Only the 5 words and
 * A5+0x34EE change. */
#include "ea_auto.h"

int Ea_132378(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x4F70u;
    uint32_t d0 = 0x20u;
    int i;

    wr16(m, a5 + 0x34EEu, 0x0046u);                /* 0x132378 */
    r->d[0] = d0;                                  /* 0x132382 moveq #$20,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0004u;   /* 0x132384 move.w #$4,d1 */
    for (i = 0; i <= 4; i++) {                     /* 0x132388..0x13238C */
        wr16(m, a0, 0u);
        a0 += d0;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;   /* dbra termination */
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* rts */
    return 0;
}
