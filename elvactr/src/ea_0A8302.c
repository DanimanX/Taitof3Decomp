/* ROM 0x0A8302: retire the linked child at A4+4 when it is not "kept", then
 * arm the A4+0x56 count with 1 (or 2 when the A4+0x5E bit field {14:1} is set):
 *
 *   0A8302  D0 = long[A4+4] ; if 0 -> rts
 *   0A8308  A0 = D0
 *   0A830A  btst.b #5,$10(A0) ; if clear -> clr.w $10(A0)
 *   0A8316  w[A4+0x56] = 1
 *   0A831C  bftst $5E(A4){14:1} (= bit 1 of the word) ; if set -> addq.w #1,w[A4+0x56]
 *   0A8328  rts
 *
 * D0/A0 end as the child pointer; only +0x10 of the child and +0x56 of A4 are
 * written. */
#include "ea_auto.h"

int Ea_0A8302(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x04u);

    r->d[0] = d0;                                   /* 0x0A8302 move.l $4(a4),d0 */
    if (d0 == 0u) {                                 /* 0x0A8306 beq.b 0x0A8328 */
        r->a[7] += 4u;
        return 0;
    }

    r->a[0] = d0;                                   /* 0x0A8308 movea.l d0,a0 */
    /* 0x0A830A btst.b #$5,$10(a0) ; 0x0A8310 bne.b 0x0A8316 */
    if ((rd8(m, r->a[0] + 0x10u) & 0x20u) == 0u)
        wr16(m, r->a[0] + 0x10u, 0u);               /* 0x0A8312 clr.w $10(a0) */

    wr16(m, a4 + 0x56u, 1u);                        /* 0x0A8316 */

    /* 0x0A831C bftst $5e(a4){14:1}: bit 1 of w[A4+0x5E] ; 0x0A8322 beq.b 0x0A8328 */
    if ((rd16(m, a4 + 0x5Eu) & 0x0002u) != 0u)
        wr16(m, a4 + 0x56u, (uint16_t)(rd16(m, a4 + 0x56u) + 1u)); /* 0x0A8324 */

    r->a[7] += 4u;                                  /* 0x0A8328 rts */
    return 0;
}
