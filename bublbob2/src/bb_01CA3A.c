/* ROM 0x01CA3A: queue a Line-A 0xA01F (0x0EA2BC -> 0x0ED85C) copy job for the
 * block at 0x001D1B0 (pc-relative source) into the buffer D0 points at: drop
 * the caller's word argument, take the destination from D0 (movea.l d0,a0) and
 * push src, dst, count 0x10, src step 0, dst step 2, mode 2.  The capture ends
 * at the trap 0x01CA56 (same frame); the following segment 0x01CA5A drops the
 * 16 argument bytes and yields. */
#include "bb_auto.h"

int Bb_01CA3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->d[0];                     /* 0x01CA3E movea.l d0,a0 */

    r->a[7] += 4u;                             /* 0x01CA3A adda.w #$4,a7 */
    r->a[0] = a0;
    push_long(m, r, 0x0001D1B0u);              /* 0x01CA40 pea.l $1d1b0(pc) */
    push_long(m, r, a0);                       /* 0x01CA44 pea.l (a0) */
    push_word(m, r, 0x0010u);                  /* 0x01CA46 move.w #$10,-(a7) */
    push_word(m, r, 0x0000u);                  /* 0x01CA4A move.w #$0,-(a7) */
    push_word(m, r, 0x0002u);                  /* 0x01CA4E move.w #$2,-(a7) */
    push_word(m, r, 0x0002u);                  /* 0x01CA52 move.w #$2,-(a7) */
    /* 0x01CA56 dc.w $a01f: queue the copy (0x0EA2BC); the capture's post state
     * is taken at this trap. */
    r->pc = 0x0001CA56u;                       /* post PC of the capture */
    return 0;
}
