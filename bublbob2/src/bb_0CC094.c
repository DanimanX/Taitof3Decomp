/* ROM 0x0CC094: choose spin direction +0x73 relative to target *(A6+0x7C),
 * spawn sparkle 0x103 at (0xA0, 0), play sfx 0x79, and advance state +0x67. */
#include "bb_auto.h"

int Bb_0CC094(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t a0 = rd32(m, a6 + 0x7Cu);
    uint16_t d0w;

    wr8(m, a6 + 0x73u, 0u);                    /* 0x0CC094 clr.b $73(a6) */
    r->a[0] = a0;                              /* 0x0CC098 movea.l $7c(a6),a0 */
    d0w = rd16(m, a0 + 6u);                    /* 0x0CC09C move.w $6(a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (d0w < rd16(m, a6 + 6u))                /* 0x0CC0A0-0x0CC0A4 cmp.w $6(a6),d0 ; bcc */
        wr8(m, a6 + 0x73u, 1u);                /* 0x0CC0A6 */

    r->a[7] -= 2u; wr16(m, r->a[7], 0x0103u);  /* 0x0CC0AC */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x00A0u);  /* 0x0CC0B0 */
    r->a[7] -= 2u; wr16(m, r->a[7], 0u);       /* 0x0CC0B4 */
    push_long(m, r, 0x000CC0BEu);              /* 0x0CC0B8 jsr 0x0AFC24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0CC0BE adda.w #6,a7 */

    if (rd8(m, a5 - 0x7E62u) == 0u &&          /* 0x0CC0C2 */
        rd8(m, a5 + 0x021Cu) != 0u &&          /* 0x0CC0C8 */
        rd8(m, a5 - 0x326Bu) != 2u) {          /* 0x0CC0CE (no capture reaches it yet, not counted) */
        /* 0x0CC0D6..0x0CC0E2 (no capture reaches it yet, not counted): 0x79 != 0x8B always skips sound */
    } else {
        wr16(m, a5 - 0x32B4u, 0x0079u);        /* 0x0CC0E4 */
        r->a[7] -= 2u; wr16(m, r->a[7], 0x0079u); /* 0x0CC0EA */
        push_long(m, r, 0x000CC0F4u);          /* 0x0CC0EE jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0CC0F4 addq.l #2,a7 */
    }
    wr8(m, a6 + 0x67u, (uint8_t)(rd8(m, a6 + 0x67u) + 1u)); /* 0x0CC0F6 */
    r->a[7] += 4u;                             /* 0x0CC0FA rts */
    return 0;
}
