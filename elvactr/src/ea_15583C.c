/* ROM 0x15583C: per-frame tick of an object's "scanline bar" state. Unless the
 * A5+0x4DC8 hold flag is set it counts down the delay word A4+0xD4; when that
 * goes negative the object's span is recomputed (0x1555AA fills the word span
 * at A5+0x4A68) and the next span descriptor is latched from (A1) — or, when
 * that descriptor is negative (end of the list), the script at A4+0x1C is
 * re-armed with 0x155230 and the render block A4+0x34/0x20/0x44/0x56 is reset.
 * Both exits tail-jump through the object's render slot. */
#include "ea_auto.h"

/* 0x1555AA: recompute the span bounds and paint the scanline at A5+0x4A68.
 *
 *   1555AA  D3 = $46(A4) ; D4 = $4A(A4) ; D0 = $DA(A4) ; D2 = $DC(A4)
 *   1555BA  D3 = 0 ; D1 = $376A(A5)   (the $46(A4) read is dead)
 *   1555C0  bit1 -> D3 = $376C(A5) ; bit2 -> D3 += $376E(A5) ;
 *           bit3 -> D3 += $3770(A5)
 *   1555E4  D0 += D3 ; D2 += D3 ; both -= $1BC6(A5) ; D0 -= 2 ; D2 += 4
 *   1555F4  A0 = $4A68(A5) ; A1 = $D6(A4) ; D1 = $2(A1)
 *   155600  push (A0, D0, D2, D1) ; jsr 0x1503C6 ; pop 0xA
 *   155612  word A5+0x4DBC = 0
 *
 * D5-D7 are untouched; D0-D4, A0 and A1 come back in their ROM values. */
static void s_1555AA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, d3, d4, a0, a1;

    d3 = set_word(r->d[3], rd16(m, a4 + 0x0046u));            /* 0x1555AA */
    d4 = set_word(r->d[4], rd16(m, a4 + 0x004Au));            /* 0x1555AE */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x00DAu));            /* 0x1555B2 */
    d2 = set_word(r->d[2], rd16(m, a4 + 0x00DCu));            /* 0x1555B6 */
    d3 = 0u;                                                 /* 0x1555BA moveq #0 */
    d1 = set_word(r->d[1], rd16(m, a5 + 0x376Au));            /* 0x1555BC */

    /* 0x1555C0 btst.b #1,d1 ; 0x1555C4 beq */
    if ((d1 & 0x02u) != 0u)
        d3 = set_word(d3, rd16(m, a5 + 0x376Cu));             /* 0x1555C8 */
    /* 0x1555CC btst.b #2,d1 ; 0x1555D0 beq */
    if ((d1 & 0x04u) != 0u)
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a5 + 0x376Eu))); /* 0x1555D4 */
    /* 0x1555D8 btst.b #3,d1 ; 0x1555DC beq */
    if ((d1 & 0x08u) != 0u)
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a5 + 0x3770u))); /* 0x1555E0 */

    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d3)); /* 0x1555E4 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d3)); /* 0x1555E6 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC6u))); /* 0x1555E8 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x1BC6u))); /* 0x1555EC */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 2u));          /* 0x1555F0 subq.w #2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 4u));          /* 0x1555F2 addq.w #4 */

    a0 = a5 + 0x4A68u;                                        /* 0x1555F4 lea.l */
    a1 = rd32(m, a4 + 0x00D6u);                               /* 0x1555F8 movea.l */
    d1 = set_word(d1, rd16(m, a1 + 0x0002u));                 /* 0x1555FC move.w */

    /* 0x155600..0x155608: Ea_1503C6 fills (A0 + D0.w*2) .. (A0 + D2.w*2) with D1.w */
    push_word(m, r, (uint16_t)d1);
    push_word(m, r, (uint16_t)d2);
    push_word(m, r, (uint16_t)d0);
    push_long(m, r, a0);
    push_long(m, r, 0x0015560Eu);
    Ea_1503C6(m, r);
    r->a[7] += 0x000Au;                                       /* 0x15560E lea.l $a(a7),a7 */
    wr16(m, a5 + 0x4DBCu, 0u);                                /* 0x155612 move.w #0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                            /* 0x155618 rts */
}

/* 0x003AA6: movea.l $18(a4),a0 ; jmp (a0) — the object's render slot. */
static int dispatch_3AA6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[4] + 0x0018u);                     /* 0x003AA6 */
    switch (r->a[0]) {                                        /* 0x003AAA jmp (a0) */
    case 0x00155472u: return Ea_155472(m, r);
    case 0x00003AACu: return Ea_003AAC(m, r);
    case 0x00003B96u: return Ea_003B96(m, r);
    default: return -1;
    }
}

int Ea_15583C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint16_t delay;

    /* 0x15583C tst.w $4dc8(a5) ; 0x155840 bne.w $155860 */
    if (rd16(m, a5 + 0x4DC8u) == 0u) {
        /* 0x155844 subq.w #1,$d4(a4) ; 0x155848 bge.w $155860 */
        delay = (uint16_t)(rd16(m, a4 + 0x00D4u) - 1u);
        wr16(m, a4 + 0x00D4u, delay);
        if ((int16_t)delay < 0) {
            /* 0x15584C bsr.w $1555aa */
            push_long(m, r, 0x00155850u);
            s_1555AA(m, r);
            /* 0x155850 addq.w #4,a1 ; 0x155852 tst.w (a1) ; 0x155854 bmi.w $155866 */
            r->a[1] += 4u;
            if ((int16_t)rd16(m, r->a[1]) < 0)
                goto L_155866;
            /* 0x155858 move.l a1,$d6(a4) ; 0x15585C move.w (a1),$d4(a4) */
            wr32(m, a4 + 0x00D6u, r->a[1]);
            wr16(m, a4 + 0x00D4u, rd16(m, r->a[1]));
        }
    }
    return dispatch_3AA6(m, r);                               /* 0x155860 jmp $3aa6.l */

L_155866:
    /* 0x155866 move.l #$155230,$1c(a4) */
    wr32(m, a4 + 0x001Cu, 0x00155230u);
    /* 0x15586E lea.l $34(a4),a0 ; 0x155872 move.l a0,$20(a4) */
    r->a[0] = a4 + 0x0034u;
    wr32(m, a4 + 0x0020u, r->a[0]);
    /* 0x155876 clr.w $44(a4) ; 0x15587A move.w #$d2,$56(a4) */
    wr16(m, a4 + 0x0044u, 0u);
    wr16(m, a4 + 0x0056u, 0x00D2u);
    return dispatch_3AA6(m, r);                               /* 0x155880 jmp $3aa6.l */
}
