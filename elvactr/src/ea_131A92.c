/* ROM 0x131A92: seed the six-word table at A5+0x34EE and clear 0xA0 word slots
 * spaced 0x20 bytes apart starting at A5-0x4F70.  D0 = 0x20, D1 = -1 (dbra
 * underflow), A0 one past the last slot. */
#include "ea_auto.h"

int Ea_131A92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;

    wr16(m, a5 + 0x34EEu, 0x0000u);                /* 0x131A92 */
    wr16(m, a5 + 0x34F0u, 0x0000u);                /* 0x131A98 */
    wr16(m, a5 + 0x34F2u, 0xFFFFu);                /* 0x131A9E */
    wr16(m, a5 + 0x34F4u, 0x0001u);                /* 0x131AA4 */
    wr16(m, a5 + 0x34F6u, 0x0002u);                /* 0x131AAA */
    wr16(m, a5 + 0x34F8u, 0x0003u);                /* 0x131AB0 */

    a0 = a5 - 0x4F70u;                             /* 0x131AB6 lea */
    r->d[0] = 0x00000020u;                         /* 0x131ABA moveq #$20 */
    r->d[1] = set_word(r->d[1], 0x009Fu);          /* 0x131ABC move.w #$9F */
    for (;;) {                                     /* 0x131AC0 clr.w / adda.l d0 */
        wr16(m, a0, 0x0000u);
        a0 += r->d[0];
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u)); /* 0x131AC4 dbra d1 */
        if ((uint16_t)r->d[1] == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x131AC8 rts */
    return 0;
}
