/* ROM 0x0017B8: TRAP #12 handler (vector 0x2C) — sets the caller's flag bits
 * into the per-task word of the table at A5-0x7C80, indexed by the current
 * task slot, then rte's:
 *
 *   0017B8  ori.w #$700,sr         ; supervisor, mask IRQs
 *   0017BC  movem.l d2-d3/a4,-(a7)
 *   0017C0  move.w -$7d0e(a5),d2   ; current task slot  (A5-0x7D0E = 0x4002F2)
 *   0017C4  move.l $14(a7),d3      ; the long the caller pushed before TRAP #12
 *   0017C8  lea.l -$7c80(a5),a4    ; A5-0x7C80 = 0x400380
 *   0017CC  add.w d2,d2            ; slot*2 = word offset into the table
 *   0017CE  or.w d3,(a4,d2.w)      ; brief extension word: (A4,D2.w), scale 1
 *   0017D2  movem.l (a7)+,d2-d3/a4
 *   0017D6  rte
 *
 * Entry SP points at the 68020 format-0 frame {SR.w, PC.l, vector.w}. After the
 * 12-byte movem at 0x0017BC, A7 = entrySP-12 and 0x14(A7) = entrySP+8, i.e. the
 * long the caller pushed just below the frame.  Only D3's low word is ORed in.
 * The movem reloads D2/D3/A4 from the slots it saved them to, so they come out
 * unchanged; rte pops the 8-byte frame, restoring SR and PC from it. */
#include "ea_auto.h"

int Ea_0017B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d2 = r->d[2], d3 = r->d[3], a4 = r->a[4];
    uint32_t addr;
    uint16_t w;

    r->sr = (uint16_t)(r->sr | 0x0700u);           /* 0x0017B8 ori.w #$700,sr */

    /* 0x0017BC movem.l d2-d3/a4,-(a7) */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, d2);
    wr32(m, r->a[7] + 4u, d3);
    wr32(m, r->a[7] + 8u, a4);

    d2 = set_word(d2, rd16(m, a5 - 0x7D0Eu));      /* 0x0017C0 move.w -$7d0e(a5),d2 */
    d3 = rd32(m, r->a[7] + 0x14u);                 /* 0x0017C4 move.l $14(a7),d3 */
    a4 = a5 - 0x7C80u;                             /* 0x0017C8 lea.l -$7c80(a5),a4 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d2)); /* 0x0017CC add.w d2,d2 */

    /* 0x0017CE or.w d3,(a4,d2.w): the index word is sign-extended */
    addr = a4 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2;
    w = (uint16_t)(rd16(m, addr) | (uint16_t)d3);
    wr16(m, addr, w);

    r->d[2] = d2;
    r->d[3] = d3;
    r->a[4] = a4;

    /* 0x0017D2 movem.l (a7)+,d2-d3/a4 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[4] = rd32(m, r->a[7] + 8u);

    /* 0x0017D6 rte: pop the format-0 frame {SR.w, PC.l, vector.w} */
    r->sr = rd16(m, sp + 0u);
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}
