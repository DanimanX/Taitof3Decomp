/* ROM 0x007722: D0.w = distance to the opponent in front of A2, 0x7FFF when it is behind. */
#include "kk_auto.h"

int Kk_007722(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u));              /* 0x007722 move.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, rd32(m, r->a[2] + 0x6Cu) + 4u))); /* 0x007726 sub.w ([$6c, a2], $4), d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_00774C;                      /* 0x00772E beq.b $774c */
    if ((int16_t)((uint16_t)r->d[0] + rd16(m, rd32(m, r->a[2] + 0x6Cu) + 4u)) > (int16_t)rd16(m, rd32(m, r->a[2] + 0x6Cu) + 4u)) goto L_00773E; /* 0x007730 bgt.b $773e */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) != 0u) goto L_007748;          /* 0x007732 btst.b #$0, $c(a2) ; 0x007738 bne.b $7748 */
    r->d[0] = set_word(r->d[0], (uint16_t)-(int32_t)r->d[0]);        /* 0x00773A neg.w d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00773C rts */
    r->a[7] += 4u;
    return 0;
L_00773E:
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_007748;          /* 0x00773E btst.b #$0, $c(a2) ; 0x007744 beq.b $7748 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x007746 rts */
    r->a[7] += 4u;
    return 0;
L_007748:
    r->d[0] = set_word(r->d[0], 0x7FFFu);                            /* 0x007748 move.w #$7fff, d0 */
L_00774C:
    r->pc = rd32(m, r->a[7]);                                        /* 0x00774C rts */
    r->a[7] += 4u;
    return 0;
}
