/* ROM 0x00077C: append the byte at SP+4 to a 128-entry byte ring buffer at
 * A5-0x8000 (0x400000), advancing the write index at A5-0x7F80 (0x400080) and
 * wrapping it at 0x80. Returns 1 when the byte was stored, 0 when the new
 * index equals the read/limit word at A5-0x7F7E (0x400082) or the index
 * wrapped to 0 without matching it.
 *
 *   00077C  lea.l  -$8000(a5),A0
 *   000780  move.w -$7F80(a5),D0        ; write index
 *   000784  move.b $4(a7),(A0,D0.w)     ; ring[index] = stack arg
 *   00078A  addq.w #1,D0
 *   00078C  cmpi.w #$80,D0
 *   000790  bne.b  $794
 *   000792  moveq  #0,D0                ; wrap to 0
 *   000794  cmp.w  -$7F7E(a5),D0        ; D0 - limit
 *   000798  bne.b  $79E
 *   00079A  moveq  #0,D0                ; at limit: report "not stored"
 *   00079C  bra.b  $7A4
 *   00079E  move.w D0,-$7F80(a5)        ; commit new index
 *   0007A2  moveq  #1,D0
 *   0007A4  rts
 *
 * A0 = base of the ring, D0 = return flag; every other register is untouched. */
#include "ea_auto.h"

int Ea_00077C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t index;

    r->a[0] = a5 - 0x8000u;                        /* 0x00077C lea.l */
    a0 = r->a[0];

    index = rd16(m, a5 - 0x7F80u);                 /* 0x000780 move.w */
    r->d[0] = set_word(r->d[0], index);

    wr8(m, a0 + (int16_t)index, rd8(m, r->a[7] + 4u)); /* 0x000784 move.b $4(a7) */

    index++;                                       /* 0x00078A addq.w #1 */
    if (index == 0x80)                             /* 0x00078C..0x000792 */
        index = 0;

    if (index == rd16(m, a5 - 0x7F7Eu)) {          /* 0x000794 cmp.w ; 0x000798 bne */
        r->d[0] = 0;                               /* 0x00079A moveq #0 */
    } else {
        wr16(m, a5 - 0x7F80u, index);              /* 0x00079E move.w D0 */
        r->d[0] = 1;                               /* 0x0007A2 moveq #1 */
    }

    r->a[7] += 4u;                                 /* 0x0007A4 rts */
    return 0;
}
