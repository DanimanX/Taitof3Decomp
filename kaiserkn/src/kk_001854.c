/* ROM 0x001854, 0x0018A0: pulse of the mechanical coin counters 3 and 4: 4 frames on, 4 frames off for each coin that waits. */
#include "kk_auto.h"

int Kk_001854(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x0018A0u: goto L_0018A0;          /* counter 4 */
    default: break;
    }
    if (rd8(m, r->a[5] - 0x1E5Au) == 0u) goto L_00189E;              /* 0x001854 tst.b -$1e5a(a5) ; 0x001858 beq.b $189e */
    if (rd8(m, r->a[5] - 0x1E56u) != 0u) goto L_00187E;              /* 0x00185A tst.b -$1e56(a5) ; 0x00185E bne.b $187e */
    wr8(m, r->a[5] - 0x1E52u, rd8(m, r->a[5] - 0x1E52u) + 1u);       /* 0x001860 addq.b #$1, -$1e52(a5) */
    if (rd8(m, r->a[5] - 0x1E52u) == 4u) goto L_001874;              /* 0x001864 cmpi.b #$4, -$1e52(a5) ; 0x00186A beq.b $1874 */
    wr8(m, r->a[5] - 0x1E79u, rd8(m, r->a[5] - 0x1E79u) | 0x04u);    /* 0x00186C bset.b #$2, -$1e79(a5) */
    goto L_00189E;                                                   /* 0x001872 bra.b $189e */
L_001874:
    wr8(m, r->a[5] - 0x1E56u, 1u);                                   /* 0x001874 move.b #$1, -$1e56(a5) */
    wr8(m, r->a[5] - 0x1E52u, 0u);                                   /* 0x00187A clr.b -$1e52(a5) */
L_00187E:
    wr8(m, r->a[5] - 0x1E52u, rd8(m, r->a[5] - 0x1E52u) + 1u);       /* 0x00187E addq.b #$1, -$1e52(a5) */
    if (rd8(m, r->a[5] - 0x1E52u) == 4u) goto L_001892;              /* 0x001882 cmpi.b #$4, -$1e52(a5) ; 0x001888 beq.b $1892 */
    wr8(m, r->a[5] - 0x1E79u, rd8(m, r->a[5] - 0x1E79u) & 0xFBu);    /* 0x00188A bclr.b #$2, -$1e79(a5) */
    goto L_00189E;                                                   /* 0x001890 bra.b $189e */
L_001892:
    wr8(m, r->a[5] - 0x1E56u, 0u);                                   /* 0x001892 clr.b -$1e56(a5) */
    wr8(m, r->a[5] - 0x1E52u, 0u);                                   /* 0x001896 clr.b -$1e52(a5) */
    wr8(m, r->a[5] - 0x1E5Au, rd8(m, r->a[5] - 0x1E5Au) - 1u);       /* 0x00189A subq.b #$1, -$1e5a(a5) */
L_00189E:
    r->pc = rd32(m, r->a[7]);                                        /* 0x00189E rts */
    r->a[7] += 4u;
    return 0;
L_0018A0:
    if (rd8(m, r->a[5] - 0x1E59u) == 0u) goto L_0018EA;              /* 0x0018A0 tst.b -$1e59(a5) ; 0x0018A4 beq.b $18ea */
    if (rd8(m, r->a[5] - 0x1E55u) != 0u) goto L_0018CA;              /* 0x0018A6 tst.b -$1e55(a5) ; 0x0018AA bne.b $18ca */
    wr8(m, r->a[5] - 0x1E51u, rd8(m, r->a[5] - 0x1E51u) + 1u);       /* 0x0018AC addq.b #$1, -$1e51(a5) */
    if (rd8(m, r->a[5] - 0x1E51u) == 4u) goto L_0018C0;              /* 0x0018B0 cmpi.b #$4, -$1e51(a5) ; 0x0018B6 beq.b $18c0 */
    wr8(m, r->a[5] - 0x1E79u, rd8(m, r->a[5] - 0x1E79u) | 0x08u);    /* 0x0018B8 bset.b #$3, -$1e79(a5) */
    goto L_0018EA;                                                   /* 0x0018BE bra.b $18ea */
L_0018C0:
    wr8(m, r->a[5] - 0x1E55u, 1u);                                   /* 0x0018C0 move.b #$1, -$1e55(a5) */
    wr8(m, r->a[5] - 0x1E51u, 0u);                                   /* 0x0018C6 clr.b -$1e51(a5) */
L_0018CA:
    wr8(m, r->a[5] - 0x1E51u, rd8(m, r->a[5] - 0x1E51u) + 1u);       /* 0x0018CA addq.b #$1, -$1e51(a5) */
    if (rd8(m, r->a[5] - 0x1E51u) == 4u) goto L_0018DE;              /* 0x0018CE cmpi.b #$4, -$1e51(a5) ; 0x0018D4 beq.b $18de */
    wr8(m, r->a[5] - 0x1E79u, rd8(m, r->a[5] - 0x1E79u) & 0xF7u);    /* 0x0018D6 bclr.b #$3, -$1e79(a5) */
    goto L_0018EA;                                                   /* 0x0018DC bra.b $18ea */
L_0018DE:
    wr8(m, r->a[5] - 0x1E55u, 0u);                                   /* 0x0018DE clr.b -$1e55(a5) */
    wr8(m, r->a[5] - 0x1E51u, 0u);                                   /* 0x0018E2 clr.b -$1e51(a5) */
    wr8(m, r->a[5] - 0x1E59u, rd8(m, r->a[5] - 0x1E59u) - 1u);       /* 0x0018E6 subq.b #$1, -$1e59(a5) */
L_0018EA:
    r->pc = rd32(m, r->a[7]);                                        /* 0x0018EA rts */
    r->a[7] += 4u;
    return 0;
}
