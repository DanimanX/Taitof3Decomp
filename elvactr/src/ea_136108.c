/* ROM 0x136108: walk one of the eight sprite-list chains selected by the low 3
 * bits of A5-0x6104 and push every record onto the descending queue at
 * A5+0x1D0C: each entry is (long child, 0, 0, D2 word, D3 word, table word,
 * 0, 0) -- 18 bytes -- while A5+0x1CF6 counts the free slots. The chain ends
 * with a null long; a null table entry returns at once. */
#include "ea_auto.h"

int Ea_136108(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, d3, a0, a1;
    uint16_t slot;
    uint32_t entry;

    /* 0x136108 move.w -$6104(a5),d0 ; 0x13610C andi.w #$7,d0 */
    d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, a5 - 0x6104u) & 0x0007u);
    r->d[0] = d0;

    /* 0x136110 tst.l $13615a(pc,d0.w) ; 0x136118 beq.w $136158 (scale 4) */
    entry = rd32(m, 0x13615Au + 4u * (uint16_t)d0);
    if (entry == 0u) {
        r->a[7] += 4u;                                  /* 0x136158 rts */
        return 0;
    }
    a0 = entry;                                         /* 0x13611C movea.l (pc,d0.w),a0 */
    slot = rd16(m, 0x13617Au + 2u * (uint16_t)d0);       /* 0x13613C (pc,d0.w) scale 2 */

    d1 = r->d[1];
    d2 = r->d[2];
    d3 = r->d[3];
    a1 = r->a[1];
    for (;;) {
        /* 0x136124 move.l (a0)+,d1 ; 0x136126 beq.w $136158 */
        d1 = rd32(m, a0);
        a0 += 4u;
        if (d1 == 0u)
            break;
        d2 = (d2 & 0xFFFF0000u) | rd16(m, a0);          /* 0x13612A move.w (a0)+,d2 */
        a0 += 2u;
        d3 = (d3 & 0xFFFF0000u) | rd16(m, a0);          /* 0x13612C move.w (a0)+,d3 */
        a0 += 2u;

        /* 0x13612E tst.w $1cf6(a5) ; 0x136132 beq.b $136156 */
        if (rd16(m, a5 + 0x1CF6u) != 0u) {
            a1 = rd32(m, a5 + 0x1D0Cu) - 18u;           /* 0x136134 movea.l $1d0c(a5),a1 */
            wr16(m, a1 + 16u, 0u);                      /* 0x136138 clr.w -(a1) */
            wr16(m, a1 + 14u, 0u);                      /* 0x13613A clr.w -(a1) */
            wr16(m, a1 + 12u, slot);                    /* 0x13613C move.w $13617a(pc,d0.w),-(a1) */
            wr16(m, a1 + 10u, (uint16_t)d3);            /* 0x136144 move.w d3,-(a1) */
            wr16(m, a1 + 8u, (uint16_t)d2);             /* 0x136146 move.w d2,-(a1) */
            wr16(m, a1 + 6u, 0u);                       /* 0x136148 clr.w -(a1) */
            wr16(m, a1 + 4u, 0u);                       /* 0x13614A clr.w -(a1) */
            wr32(m, a1 + 0u, d1);                       /* 0x13614C move.l d1,-(a1) */
            wr16(m, a5 + 0x1CF6u, (uint16_t)(rd16(m, a5 + 0x1CF6u) - 1u)); /* 0x13614E */
            wr32(m, a5 + 0x1D0Cu, a1);                  /* 0x136152 move.l a1,$1d0c(a5) */
        }
        /* 0x136156 bra.b $136124 */
    }

    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                      /* 0x136158 rts */
    return 0;
}
