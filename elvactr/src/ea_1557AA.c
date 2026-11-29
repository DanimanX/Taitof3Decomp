/* ROM 0x1557AA: when the gate words at A5+0x3790/0x3792/0x4DBA (and A5+0x4DBC
 * plus bit 3 of A5+0x376A) allow it, slide a 0x1E8-word window inside the
 * 0x40C968..0x40CD38 buffer by the signed offset at A5+0x3770, then blit 0x74
 * longs from A5+0x4A68 to 0x626200 + (signed word at A5-0x7EC0) and clear
 * A5+0x4DBA.  Registers D0/D1/D2/A0/A1 are the only ones it changes. */
#include "ea_auto.h"

/* subq.w #2,An / addq.w #2,An touch the LOW WORD of the address register only */
static uint32_t aw_add(uint32_t a, int32_t d)
{
    return (a & 0xFFFF0000u) | ((a + (uint32_t)d) & 0xFFFFu);
}

int Ea_1557AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t cnt;
    int16_t off;

    /* 0x1557AA tst.w $3790(A5) ; 0x1557AE bne.w $15583A */
    if ((int16_t)rd16(m, a5 + 0x3790u) != 0)
        goto out;

    /* 0x1557B2 tst.w $3792(A5) ; 0x1557B6 beq.w $15583A */
    if ((int16_t)rd16(m, a5 + 0x3792u) == 0)
        goto out;

    /* 0x1557BA tst.w $4DBA(A5) ; 0x1557BE beq.w $15583A */
    if ((int16_t)rd16(m, a5 + 0x4DBAu) == 0)
        goto out;

    /* 0x1557C2 tst.w $4DBC(A5) ; 0x1557C6 beq.w $1557D6 */
    if ((int16_t)rd16(m, a5 + 0x4DBCu) != 0) {
        /* 0x1557CA move.w $376A(A5),D2 (high word kept)
         * 0x1557CE btst.b #3,D2 ; 0x1557D2 beq.w $15583A */
        d2 = (d2 & 0xFFFF0000u) | (uint32_t)rd16(m, a5 + 0x376Au);
        if ((d2 & 8u) == 0)
            goto out;
    }

    /* 0x1557D6 move.w $3770(A5),D2 ; 0x1557DA bpl.w $155800 */
    d2 = (d2 & 0xFFFF0000u) | (uint32_t)rd16(m, a5 + 0x3770u);
    off = (int16_t)(uint16_t)(d2 & 0xFFFFu);

    if (off < 0) {
        /* Negative offset: copy the window backwards.
         * 0x1557DE move.w #$1E7,D1 ; 0x1557E2 add.w D2,D1 */
        d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)(0x01E7u + (uint16_t)d2);
        /* 0x1557E4 asl.w #1,D2 */
        d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d2 << 1);
        /* 0x1557E6 lea.l $40CD38,A0 ; 0x1557EC lea.l $40CD38,A1
         * 0x1557F2 adda.w D2,A1 (word sign-extended) */
        a0 = 0x0040CD38u;
        a1 = 0x0040CD38u + (uint32_t)(int32_t)(int16_t)(uint16_t)(d2 & 0xFFFFu);
        /* 0x1557F4 move.w (A1),(A0) ; 0x1557F6 subq.w #2,A0
         * 0x1557F8 subq.w #2,A1 ; 0x1557FA dbra D1 */
        cnt = (uint32_t)(uint16_t)d1 + 1u;
        do {
            wr16(m, a0, rd16(m, a1));
            a0 = aw_add(a0, -2);
            a1 = aw_add(a1, -2);
        } while (--cnt != 0u);
        d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;         /* dbra leaves D1 = -1 */
        /* 0x1557FE bra.b $15581C */
    } else {
        /* Non-negative offset: copy the window forwards.
         * 0x155800 move.w #$1E7,D1 ; 0x155804 sub.w D2,D1 */
        d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)(0x01E7u - (uint16_t)d2);
        /* 0x155806 asl.w #1,D2 */
        d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d2 << 1);
        /* 0x155808 lea.l $40C968,A0 ; 0x15580E lea.l $40C968,A1
         * 0x155814 adda.w D2,A1 (word sign-extended) */
        a0 = 0x0040C968u;
        a1 = 0x0040C968u + (uint32_t)(int32_t)(int16_t)(uint16_t)(d2 & 0xFFFFu);
        /* 0x155816 move.w (A1)+,(A0)+ ; 0x155818 dbra D1 */
        cnt = (uint32_t)(uint16_t)d1 + 1u;
        do {
            wr16(m, a0, rd16(m, a1));
            a0 = aw_add(a0, 2);
            a1 = aw_add(a1, 2);
        } while (--cnt != 0u);
        d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;         /* dbra leaves D1 = -1 */
    }

    /* 0x15581C move.w #$73,D0 ; 0x155820 lea.l $626200,A0
     * 0x155826 adda.w -$7EC0(A5),A0 (signed word at 0x400140) */
    d0 = (d0 & 0xFFFF0000u) | 0x0073u;
    a0 = 0x00626200u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EC0u);
    /* 0x15582A lea.l $4A68(A5),A1 */
    a1 = a5 + 0x4A68u;
    /* 0x15582E move.l (A1)+,(A0)+ ; 0x155830 dbra D0 */
    cnt = (uint32_t)(uint16_t)d0 + 1u;
    do {
        wr32(m, a0, rd32(m, a1));
        a0 += 4u;
        a1 += 4u;
    } while (--cnt != 0u);
    d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;             /* dbra leaves D0 = -1 */

    /* 0x155834 move.w #$0,$4DBA(A5) */
    wr16(m, a5 + 0x4DBAu, 0u);

out:
    /* 0x15583A rts: D0/D1/D2/A0/A1 as left above, a[7] pops the return PC. */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;
    return 0;
}
