/* ROM 0x09215E: scan 12 words at A4+0x80 (stride $10) for a negative one;
 * D0 = 0 as soon as a word is >= 0, D0 = 1 if all 12 are negative.
 *
 *   09215E  lea.l    $80(a4),a0
 *   092162  move.w   #$b,d6          ; WORD move: only the low word of D6 changes
 *   092166  tst.w    (a0)
 *   092168  bpl.b    $92176          ; word >= 0 -> done, D0 = 0
 *   09216A  adda.w   #$10,a0
 *   09216E  dbra     d6,$92166       ; 12 passes, D6 low word is the counter
 *   092172  moveq    #$1,d0
 *   092174  rts
 *   092176  moveq    #$0,d0
 *   092178  rts
 *
 * Capture check: A4 = 0x00418888 -> A0 = 0x00418908 on return (first word is
 * non-negative, loop leaves at once) and D6 = 0xFFFF000B, i.e. the high word
 * 0xFFFF of the entry D6 survives the move.w #$b. */
#include "gl_auto.h"

int Gl_09215E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x80u;                        /* 0x09215E lea.l $80(a4),a0 */
    uint32_t d6 = (r->d[6] & 0xFFFF0000u) | 0x000Bu;      /* 0x092162 move.w #$b,d6 */
    int k;

    for (k = 0; k < 12; k++) {
        int16_t v = (int16_t)rd16(m, a0);                 /* 0x092166 tst.w (a0) */
        if (v >= 0) {                                     /* 0x092168 bpl.b $92176 */
            r->d[6] = d6;
            r->a[0] = a0;
            r->d[0] = 0u;                                 /* 0x092176 moveq #$0,d0 */
            r->a[7] = r->a[7] + 4u;                       /* 0x092178 rts */
            return 0;
        }
        a0 += 0x10u;                                      /* 0x09216A adda.w #$10,a0 */
        d6 = (d6 & 0xFFFF0000u) | ((d6 - 1u) & 0xFFFFu);  /* 0x09216E dbra d6 */
        if ((d6 & 0xFFFFu) == 0xFFFFu) break;             /* counter hit -1 */
    }

    r->d[6] = d6;                                         /* 0x092170 (fall-through) */
    r->a[0] = a0;
    r->d[0] = 1u;                                         /* 0x092172 moveq #$1,d0 */
    r->a[7] = r->a[7] + 4u;                               /* 0x092174 rts */
    return 0;
}
