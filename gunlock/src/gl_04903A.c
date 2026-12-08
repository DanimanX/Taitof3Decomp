/* ROM 0x04903A: index the long-pair table at $49078 by (-(byte)D0 + $C0 + D1)
 * and return the two entries negated: D1 = -T[0], D0 = -T[1], A0 = &T[1]. */
#include "gl_auto.h"

int Gl_04903A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t a0;

    /* 0x04903A  neg.b d0 : only the low byte of D0 changes */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)(uint8_t)(0u - (d0 & 0xFFu));

    /* 0x04903C  addi.b #$C0,d0 : only the low byte of D0 changes */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)(uint8_t)((d0 & 0xFFu) + 0xC0u);

    /* 0x049040  add.w d1,d0 : only the low word of D0 changes */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((d0 & 0xFFFFu) + (d1 & 0xFFFFu));

    /* 0x049042  lea.l $34(a16,d0.w),a0
     * Full-format PC-relative indexed: the base is the address of the FIRST
     * extension word of the instruction (0x049044), not the following
     * instruction, so EA = 0x049044 + 0x34 + sign_ext16(D0.W) = 0x049078 + D0.W.
     * (D0 = $B0, D1 = $280 -> index $290 -> A0 = $49308.) */
    a0 = 0x049078u + (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu);

    /* 0x049048  move.l (a0)+,d1  (post-increment: A0 = 0x04930C afterwards) */
    d1 = rd32(m, a0);
    a0 += 4u;

    /* 0x04904A  move.l (a0),d0  (no advance) */
    d0 = rd32(m, a0);

    /* 0x04904C  neg.l d0 */
    d0 = 0u - d0;

    /* 0x04904E  neg.l d1 */
    d1 = 0u - d1;

    r->d[0] = d0;                                   /* 0xFFFFF9E1 for the capture */
    r->d[1] = d1;                                   /* 0xFFFFF138 for the capture */
    r->a[0] = a0;                                   /* 0x0004930C for the capture */
    r->a[7] = sp + 4u;                              /* 0x049050 rts pops the PC */
    return 0;
}
