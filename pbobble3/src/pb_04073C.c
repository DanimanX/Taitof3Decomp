/* ROM 0x04073C: dead task prompt routine (calls mid-function 00589C in Pb_005886, yields via trap #5, displays prompt string via Pb_040888, polls P1/P2 start bits, and calls mid-instruction 002856 in Pb_002830). */
#include "pb_auto.h"

int Pb_04073C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    int rc;

    switch (r->pc) {
    case 0x00040742u:
        goto L_040742;
    case 0x00040744u:
        goto L_040744;
    case 0x00040748u:
        goto L_040748;
    default:
        break;
    }

    push_long(m, r, 0x00040742u);                   /* 0x04073C jsr $589c.l (00589C skips movem.l save in Pb_005886) */
    r->pc = 0x0000589Cu;
    return 0;

L_040742:
    {
        uint32_t sp = r->a[7];                      /* 0x040742 trap #$5 -> 001108 */
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x00040744u);
        wr16(m, sp - 8u, (uint16_t)r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    }

L_040744:
    r->d[0] = 0u;                                   /* 0x040744 moveq #$0, d0 */
    r->pc = 0x00040746u;                            /* 0x040746 trap #$5 */
    return 0;

L_040748:
    push_long(m, r, r->d[0]);                       /* 0x040748 movem.l d0, -(a7) */
    d0w = rd16(m, a5 - 0x068Au);                    /* 0x04074C move.w -$68a(a5), d0 */
    d0w = (uint16_t)(d0w - 1u);                     /* 0x040750 subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    /* DATA 0x04079A-0x0407A9: 4-long pointer table read by 0x040752 movea.l $4079a(pc, d0.w * 4), a0. */
    r->a[0] = rd32(m, 0x0004079Au + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x040752 movea.l $4079a(pc, d0.w * 4), a0 */
    (void)0;                                        /* 0x040756 nop */
    (void)0;                                        /* 0x040758 nop */
    r->d[0] = set_word(r->d[0], 0x0018u);           /* 0x04075A move.w #$18, d0 */
    r->d[1] = set_word(r->d[1], 0x0070u);           /* 0x04075E move.w #$70, d1 */
    push_long(m, r, 0x00040766u);                   /* 0x040762 bsr.w $40888 */
    if ((rc = Pb_040888(m, r)) < 0) {
        return rc;
    }
    r->d[0] = rd32(m, r->a[7]);                     /* 0x040766 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    if ((rd8(m, a5 - 0x06ABu) & 0x80u) != 0u) {     /* 0x04076A..0x040770 btst.b #$7, -$6ab(a5) ; beq.b $40774 */
        r->d[0] = 1u;                               /* 0x040772 moveq #$1, d0 */
    }
    if (rd8(m, a5 - 0x0696u) == 0u) {               /* 0x040774..0x040778 tst.b -$696(a5) ; beq.b $40784 */
        goto L_040784;
    }
    if ((rd8(m, a5 - 0x06A7u) & 0x80u) != 0u) {     /* 0x04077A..0x040780 btst.b #$7, -$6a7(a5) ; beq.b $40784 */
        r->d[0] = 2u;                               /* 0x040782 moveq #$2, d0 */
    }

L_040784:
    if ((uint16_t)r->d[0] == 0u) {                  /* 0x040784 tst.w d0 */
        r->pc = 0x00040746u;                        /* 0x040786 beq.b $40746 */
        return 0;
    }
    wr16(m, a5 - 0x04E5u, (uint16_t)r->d[0]);       /* 0x040788 move.w d0, -$4e5(a5) */
    if (rd8(m, a5 - 0x0690u) != 0u) {               /* 0x04078C..0x040790 tst.b -$690(a5) ; bne.b $40798 */
        goto L_040798;
    }
    push_long(m, r, 0x00040798u);                   /* 0x040792 jsr $2856.l (002856 is mid-instruction inside 002854 in Pb_002830) */
    r->pc = 0x00002856u;
    return 0;

L_040798:
    r->pc = rd32(m, r->a[7]);                       /* 0x040798 rts */
    r->a[7] += 4u;
    return 0;
}
