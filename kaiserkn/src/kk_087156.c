/* ROM 0x087156: compute scaled screen-space scroll deltas via Kk_029E20 from zoom D6.hi and store into A5-0x7EE4/A5-0x7EEC and A5+0x40C8..0x40C9. */
#include "kk_auto.h"

int Kk_087156(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d6 = r->d[6];

    r->d[6] = (d6 << 16) | (d6 >> 16);                             /* 0x087156 swap d6 */
    r->d[2] = (uint16_t)r->d[6];                                   /* 0x087158..0x08715C moveq #0,d2 ; swap d2 ; move.w d6,d2 */
    r->d[0] = set_word(r->d[0], 0x00A0u);                          /* 0x08715E move.w #$a0, d0 */
    r->d[1] = set_word(r->d[1], 0x0080u);                          /* 0x087162 move.w #$80, d1 */

    push_long(m, r, 0x0008716Cu);                                  /* 0x087166 jsr $29e20.l */
    if (Kk_029E20(m, r) < 0) {
        return -1;
    }

    wr32(m, a5 - 0x7EE4u, r->d[0]);                                /* 0x08716C move.l d0, -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[1]);                                /* 0x087170 move.l d1, -$7eec(a5) */
    wr8(m, a5 + 0x40C8u, (uint8_t)r->d[2]);                        /* 0x087174 move.b d2, $40c8(a5) */
    wr8(m, a5 + 0x40C9u, (uint8_t)r->d[3]);                        /* 0x087178 move.b d3, $40c9(a5) */
    r->d[6] = d6;                                                  /* 0x08717C swap d6 */
    r->a[7] += 4u;                                                 /* 0x08717E rts */
    return 0;
}
