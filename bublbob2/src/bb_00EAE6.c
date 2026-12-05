/* ROM 0x00EAE6: task body resumed after the Line-A 0xA010 yield at 0x00EAE2 —
 * drop the argument word, run the per-frame HUD/tilemap update 0x00EBA0 and
 * tick the countdown D7; while it has not borrowed (D7 != 0 before the
 * decrement) the task refreshes its tile A6+4 from the table at 0x00EBAA
 * (index = bit 29 of the long at A5-0x8000) and yields again through 0xA010.
 * The capture ends at the branch target 0x00EAD0 (post = same frame), so the
 * tile refresh and the 0x00EAE2 yield are written here but not counted. */
#include "bb_auto.h"

int Bb_00EAE6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7 = (uint16_t)r->d[7];

    r->a[7] += 2u;                                     /* 0x00EAE6 addq.l #2,a7 */
    push_long(m, r, 0x0000EAECu);                      /* 0x00EAE8 bsr.w 0x00EBA0 */
    if (Bb_00EBA0(m, r) < 0)
        return -1;
    d7 = (uint16_t)(d7 - 1u);                          /* 0x00EAEC subq.w #1,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    if (d7 != 0xFFFFu) {                               /* 0x00EAEE bcc 0x00EAD0 */
        /* 0x00EAD0 bfextu -$8000(a5){29:1},d0 ; 0x00EAD6 move.w
         * $ebaa(a16,d0.w*2),$4(a6) ; 0x00EADE move.w #$1,-(a7) ; 0x00EAE2
         * dc.w $a010 — no capture reaches these (the post state is taken at
         * the branch target, before them), not counted. */
        r->pc = 0x0000EAD0u;                           /* post PC of the capture */
        return 0;
    }
    /* 0x00EAF0 move.w #$1,-(a7) ; 0x00EAF4 dc.w $a010 — no capture reaches it
     * (it resumes at 0x00EAF8), not counted. */
    push_word(m, r, 1u);
    return -1;
}
