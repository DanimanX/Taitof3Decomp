/* ROM 0x09D95E: advance the 72 item slots at A5-0x55B8 by their velocities
 * (+0x38/+0x3C), deactivating any slot that leaves the playfield bounds and
 * decrementing the lifetime/frame bytes (+0x34/+0x11/+0x10). */
#include "bb_auto.h"

int Bb_09D95E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[5] - 0x55B8u;           /* 0x09D95E lea -$55B8(a5),a6 */
    uint16_t d6 = 0x47u;                       /* 0x09D966 move.w #$47,d6 */
    uint32_t d0 = r->d[0];

    for (;;) {
        if (rd8(m, a6) & 0x80u) {              /* 0x09D96A btst #7,(a6) */
            d0 = rd32(m, a6 + 0x38u) + rd32(m, a6 + 6u); /* 0x09D970-0x09D974 */
            if (!((d0 - 0x01700000u) & 0x80000000u) ||   /* 0x09D978 bpl */
                ((d0 - 0xFFD00000u) & 0x80000000u)) {    /* 0x09D980 bmi */
                wr8(m, a6, (uint8_t)(rd8(m, a6) & 0x7Fu)); /* 0x09D9C2 bclr #7 */
            } else {
                wr32(m, a6 + 6u, d0);          /* 0x09D988 */
                d0 = rd32(m, a6 + 0x3Cu) + rd32(m, a6 + 0xAu); /* 0x09D98C-0x09D990 */
                if (!((d0 - 0x01100000u) & 0x80000000u) || /* 0x09D994 bpl */
                    ((d0 - 0xFFD00000u) & 0x80000000u)) {  /* 0x09D99C bmi */
                    wr8(m, a6, (uint8_t)(rd8(m, a6) & 0x7Fu)); /* 0x09D9C2 bclr #7 */
                } else {
                    uint8_t b;

                    wr32(m, a6 + 0xAu, d0);    /* 0x09D9A4 */
                    b = (uint8_t)rd8(m, a6 + 0x34u); /* 0x09D9A8 */
                    if (b == 0u)               /* 0x09D9AC subi.b #1 ; bcc */
                        d0 = 0u;               /* 0x09D9B2 moveq #0,d0 */
                    else
                        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(b - 1u);
                    wr8(m, a6 + 0x34u, (uint8_t)d0); /* 0x09D9B4 */
                    wr8(m, a6 + 0x11u, (uint8_t)d0); /* 0x09D9B8 */
                    wr8(m, a6 + 0x10u, (uint8_t)d0); /* 0x09D9BC */
                }
            }
        }
        a6 += 0x40u;                           /* 0x09D9C6 adda.w #$40,a6 */
        d6 = (uint16_t)(d6 - 1u);              /* 0x09D9CA dbra d6 */
        if (d6 == 0xFFFFu)
            break;
    }
    r->d[0] = d0;
    r->d[6] = set_word(r->d[6], d6);
    r->a[6] = a6;
    r->a[7] += 4u;                             /* 0x09D9CE rts */
    return 0;
}
