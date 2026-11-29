/* ROM 0x132418: age the five 0x20-byte records at A5-0x4F70 - kill the record
 * whose +6 timer has run down to -0x30 or below (clear (A0)), else count down
 * its +4 (reload 2) and +2 (reload 1) delays and integrate its +0xE / +0x12
 * velocities into +6 / +0xA, accelerating +0x12 by 0x4000. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

int Ea_132418(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x4F70u;                 /* 0x132418 lea.l -$4f70(a5),a0 */
    uint32_t d0 = 0x00000020u;                       /* 0x13241C moveq #$20,d0 */
    uint32_t d1 = wset(r->d[1], 4u);                 /* 0x13241E move.w #$4,d1 */
    uint32_t d7 = r->d[7];

    for (;;) {
        if (rd16(m, a0) != 0u) {                     /* 0x132422 tst.w (a0) */
            if ((int16_t)rd16(m, a0 + 0x06u) > (int16_t)0xFFD0) { /* 0x132428 cmpi.w #$ffd0 */
                uint16_t v = (uint16_t)(rd16(m, a0 + 0x04u) - 1u); /* 0x13243A subq.w #1,$4(a0) */
                wr16(m, a0 + 0x04u, v);
                if ((int16_t)v <= 0) {               /* 0x13243E bgt */
                    wr16(m, a0 + 0x04u, 2u);         /* 0x132442 */
                    v = (uint16_t)(rd16(m, a0 + 0x02u) - 1u); /* 0x132448 subq.w #1,$2(a0) */
                    wr16(m, a0 + 0x02u, v);
                    if ((int16_t)v < 0)              /* 0x13244C bpl */
                        wr16(m, a0 + 0x02u, 1u);     /* 0x132450 */
                }

                /* 0x132456 */
                d7 = rd32(m, a0 + 0x000Eu);
                wr32(m, a0 + 0x0006u, rd32(m, a0 + 0x0006u) + d7);
                d7 = rd32(m, a0 + 0x0012u);
                wr32(m, a0 + 0x000Au, rd32(m, a0 + 0x000Au) + d7);
                wr32(m, a0 + 0x0012u, rd32(m, a0 + 0x0012u) + 0x4000u); /* 0x132466 */
            } else {
                wr16(m, a0, 0u);                     /* 0x132432 move.w #$0,(a0) */
            }
        }
        a0 += d0;                                    /* 0x13246E adda.l d0,a0 */
        d1 = wset(d1, (uint16_t)(d1 - 1u));          /* 0x132470 dbra d1,$132422 */
        if ((uint16_t)d1 == 0xFFFFu)
            break;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[7] += 4u;                                   /* 0x132474 rts */
    return 0;
}
