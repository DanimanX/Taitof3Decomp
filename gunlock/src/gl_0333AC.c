/* ROM 0x0333AC: build 19 sprite command/tile records backwards from A0 in 4-entry groups walking A4 backwards then +0x10 per group, and append the final D5|0x900, D1, D4, -(A4) entry. */
#include "gl_auto.h"

int Gl_0333AC(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t cmd[5][4] = {
        { 0x7500u, 0x7D00u, 0x7D00u, 0xCD00u },        /* 0x0333B0..0x0333CE */
        { 0x7D00u, 0x7D00u, 0x7D00u, 0xCD00u },        /* 0x0333DC..0x0333FA */
        { 0x7D00u, 0x7D00u, 0x7D00u, 0xCD00u },        /* 0x033408..0x033426 */
        { 0x7D00u, 0x7D00u, 0x7D00u, 0xCD00u },        /* 0x033434..0x033452 */
        { 0x7D00u, 0x7D00u, 0x7D00u, 0x0000u }         /* 0x033460..0x033474 */
    };
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint16_t d5w = (uint16_t)r->d[5];
    int b, i;

    a4 += 8u;                                          /* 0x0333AC addq.l #$8,a4 */

    for (b = 0; b < 5; b++) {
        int n = (b == 4) ? 3 : 4;
        for (i = 0; i < n; i++) {
            a0 -= 8u;                                  /* subq.l #$8,a0 */
            wr16(m, a0, cmd[b][i]);                    /* move.w #imm,(a0) */
            a0 -= 8u;                                  /* subq.l #$8,a0 */
            a4 -= 2u;                                  /* move.w -(a4),(a0) */
            wr16(m, a0, rd16(m, a4));
        }
        if (b < 4) {
            a4 += 0x10u;                               /* 0x0333D6/033402/03342E/03345A lea $10(a4),a4 */
        }
    }

    a0 -= 8u;                                          /* 0x03347C subq.l #$8,a0 */
    d5w |= 0x0900u;                                    /* 0x03347E ori.w #$900,d5 */
    r->d[5] = set_word(r->d[5], d5w);
    wr16(m, a0, d5w);                                  /* 0x033482 move.w d5,(a0) */
    a0 -= 4u;                                          /* 0x033484 move.l d1,-(a0) */
    wr32(m, a0, r->d[1]);
    a0 -= 2u;                                          /* 0x033486 move.w d4,-(a0) */
    wr16(m, a0, (uint16_t)r->d[4]);
    a4 -= 2u;                                          /* 0x033488 move.w -(a4),-(a0) */
    a0 -= 2u;
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                     /* 0x03348A rts */
    return 0;
}
