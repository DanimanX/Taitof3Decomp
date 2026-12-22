/* ROM 0x00CCC0: hit reaction starts: wait for the freeze flag, clear the action flags, then 0x00CD06. */
#include "kk_auto.h"

int Kk_00CCC0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00CCCEu: goto L_00CCCE;
    default: break;
    }
L_00CCC0:
    if (rd8(m, r->a[5] - 0x1E92u) == 0u) goto L_00CCD2;              /* 0x00CCC0 tst.b -$1e92(a5) ; 0x00CCC4 beq.b $ccd2 */
    push_word(m, r, 1u);                                             /* 0x00CCC6 move.w #$1, -(a7) */
    push_long(m, r, 0x00CCCEu);                                      /* 0x00CCCA jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_00CCCE:
    r->a[7] += 2u;                                                   /* 0x00CCCE addq.l #$2, a7 */
    goto L_00CCC0;                                                   /* 0x00CCD0 bra.b $ccc0 */
L_00CCD2:
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) & 0xDFu);              /* 0x00CCD2 bclr.b #$5, $1(a2) */
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) | 0x04u);              /* 0x00CCD8 bset.b #$2, $1(a2) */
    wr8(m, r->a[2] + 2u, rd8(m, r->a[2] + 2u) & 0xF7u);              /* 0x00CCDE bclr.b #$3, $2(a2) */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0xBFu);              /* 0x00CCE4 bclr.b #$6, $3(a2) */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0xDFu);              /* 0x00CCEA bclr.b #$5, $3(a2) */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0xF7u);              /* 0x00CCF0 bclr.b #$3, $3(a2) */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0xFBu);              /* 0x00CCF6 bclr.b #$2, $3(a2) */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0xFDu);              /* 0x00CCFC bclr.b #$1, $3(a2) */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x00CD02 clr.w $58(a2) */
    r->pc = 0x00CD06u; return 0;
}
