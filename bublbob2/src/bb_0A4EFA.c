/* ROM 0x0A4EFA: tail of the per-frame transition loop (continuation after the
 * Line-A 0xA010 yield at 0x0A4EF6): drop the one-frame argument, decrement the
 * D7 frame counter (when it has not reached -1 the dbra jumps back to
 * 0x0A4EC0, inside 0x0A4EBA's body), then queue the three sound commands
 * 0x76, 0x6F and 0x79 through 0x0F44B6.  The capture (D7 = 0) covers the
 * fall-through: the first two commands are sent and the post state is taken
 * at the jsr for 0x79 (0x0A4F1C, where the 0x22-byte body ends). */
#include "bb_auto.h"

int Bb_0A4EFA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7;

    r->a[7] += 2u;                             /* 0x0A4EFA addq.l #$2,a7 */
    d7 = (uint16_t)((uint16_t)r->d[7] - 1u);   /* 0x0A4EFC dbra d7,0x0a4ec0 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    if (d7 != 0xFFFFu) {
        /* dbra taken: the loop continues at 0x0A4EC0 (0x0A4EBA's body). No
         * capture reaches this path (it would never come back here). */
        return -1;
    }
    push_word(m, r, 0x0076u);                  /* 0x0A4F00 move.w #$76,-(a7) */
    push_long(m, r, 0x000A4F0Au);              /* 0x0A4F04 jsr $f44b6.l */
    if (Bb_0F44B6(m, r) < 0) return -1;
    r->a[7] += 2u;                             /* 0x0A4F0A addq.l #$2,a7 */
    push_word(m, r, 0x006Fu);                  /* 0x0A4F0C move.w #$6f,-(a7) */
    push_long(m, r, 0x000A4F16u);              /* 0x0A4F10 jsr $f44b6.l */
    if (Bb_0F44B6(m, r) < 0) return -1;
    r->a[7] += 2u;                             /* 0x0A4F16 addq.l #$2,a7 */
    push_word(m, r, 0x0079u);                  /* 0x0A4F18 move.w #$79,-(a7) */
    /* 0x0A4F1C jsr $f44b6.l: the capture's post state is taken here. */
    r->pc = 0x000A4F1Cu;
    return 0;
}
