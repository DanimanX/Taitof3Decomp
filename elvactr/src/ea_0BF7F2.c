/* ROM 0x0BF7F2: save D0-D7/A0-A4, then tail-call one of the two type-0x179
 * spawn stages depending on the word at A4+4: 0x16ABC8 (tag +0x5C = 1) when
 * it is zero, 0x16ABEE (tag +0x5C = 2) otherwise. Both are indirect only by
 * register; A0-A4 and D0-D7 are restored, A6 is left as the callee set it.
 *
 *   0BF7F2  movem.l d0-d7/a0-a4,-(a7)
 *   0BF7F6  a0 = 0x16ABC8 ; tst.w $4(a4) ; beq $bf808 ; a0 = 0x16ABEE
 *   0BF808  jsr (a0) ; movem.l (a7)+,d0-d7/a0-a4 ; rts */
#include "ea_auto.h"

int Ea_0BF7F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;

    /* 0x0BF7F2 movem.l d0-d7/a0-a4,-(a7) (13 longs) */
    push_movem(m, r, 0x1FFFu);

    a0 = 0x0016ABC8u;                            /* 0x0BF7F6 movea.l #$16abc8,a0 */
    if (rd16(m, r->a[4] + 0x0004u) != 0u)        /* 0x0BF7FC tst.w $4(a4) ; beq.b $bf808 */
        a0 = 0x0016ABEEu;                        /* 0x0BF802 movea.l #$16abee,a0 */
    r->a[0] = a0;

    push_long(m, r, 0x000BF80Au);                /* 0x0BF808 jsr (a0) */
    if (a0 == 0x0016ABC8u)
        (void)Ea_16ABC8(m, r);
    else
        (void)Ea_16ABEE(m, r);

    /* 0x0BF80A movem.l (a7)+,d0-d7/a0-a4 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[3] = rd32(m, r->a[7] + 44u);
    r->a[4] = rd32(m, r->a[7] + 48u);
    r->a[7] += 52u;

    r->a[7] += 4u;                               /* 0x0BF80E rts */
    return 0;
}
