/* ROM 0x0CD450: check whether any active player (state == 2) lies within 0x78 px in front of A6 and within +-0x78 px vertically; returns D0 = 0 or -1.
 * Fixed (stack compare): push the 0x0CD450 movem.l d1-d5/a0-a1 frame and pop it at 0x0CD4AA. */
#include "bb_auto.h"

int Bb_0CD450(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t state_ptr = a5 - 0x3280u;         /* 0x0CD454 */
    uint32_t player_ptr = a5 - 0x36B8u;        /* 0x0CD458 */

    push_movem(m, r, 0x033Eu);                 /* 0x0CD450 movem.l d1-d5/a0-a1,-(a7) */

    for (int i = 3; i >= 0; --i) {             /* 0x0CD45C dbra d1 */
        if (rd8(m, state_ptr) == 2u) {         /* 0x0CD45E-0x0CD462 */
            int16_t dx, dy;

            if ((rd8(m, a6) & 2u) == 0u)       /* 0x0CD464-0x0CD468 */
                dx = (int16_t)(rd16(m, player_ptr + 6u) - rd16(m, a6 + 6u)); /* 0x0CD46A-0x0CD46E */
            else
                dx = (int16_t)(rd16(m, a6 + 6u) - rd16(m, player_ptr + 6u)); /* 0x0CD474-0x0CD478 */
            if (dx >= 0 && dx < 0x78) {        /* 0x0CD47C-0x0CD484 */
                dy = (int16_t)(rd16(m, a6 + 0x0Au) - rd16(m, player_ptr + 0x0Au)); /* 0x0CD486-0x0CD48A */
                if (dy < 0)                    /* 0x0CD48E */
                    dy = (int16_t)(-dy);       /* 0x0CD490 neg.w */
                if (dy < 0x78) {               /* 0x0CD492-0x0CD496 */
                    r->d[0] = 0u;              /* 0x0CD498 */
                    r->a[7] += 0x1Cu;          /* 0x0CD4AA-0x0CD4AE movem pop; rts */
                    r->a[7] += 4u;
                    return 0;
                }
            }
        }
        state_ptr += 1u;                       /* 0x0CD49C */
        player_ptr += 0x80u;                   /* 0x0CD4A0 */
    }
    r->d[0] = 0xFFFFFFFFu;                     /* 0x0CD4A8 moveq #$ff,d0 */
    r->a[7] += 0x1Cu;                          /* 0x0CD4AA movem.l (a7)+,d1-d5/a0-a1 */
    r->a[7] += 4u;                             /* 0x0CD4AE rts */
    return 0;
}
