/* ROM 0x079C8E: dispatch the three live sub-blocks at A5-0x4724, A5-0x4524 and
 * A5-0x4124: when the block's enable byte $30(A1) is set, 0x079CCC prepares
 * D4/D0-D3/A0 from it and the block is handed to 0x02B394, 0x02B58C or (by a
 * tail jump) 0x02B97C respectively. */
#include "gl_auto.h"

int Gl_079C8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    /* 0x079C8E lea.l -$4724(a5),a1 ; 0x079C92 tst.b $30(a1) ; 0x079C96 beq.b $79ca2 */
    r->a[1] = a5 - 0x4724u;
    if (rd8(m, r->a[1] + 0x30u) != 0u) {
        /* 0x079C98 jsr $79ccc(pc) ; 0x079C9C jsr $2b394.l */
        push_long(m, r, 0x00079C9Cu);
        Gl_079CCC(m, r);
        push_long(m, r, 0x00079CA2u);
        Gl_02B394(m, r);
    }

    /* 0x079CA2 lea.l -$4524(a5),a1 ; 0x079CA6 tst.b $30(a1) ; 0x079CAA beq.b $79cb6 */
    r->a[1] = a5 - 0x4524u;
    if (rd8(m, r->a[1] + 0x30u) != 0u) {
        /* 0x079CAC jsr $79ccc(pc) ; 0x079CB0 jsr $2b58c.l */
        push_long(m, r, 0x00079CB0u);
        Gl_079CCC(m, r);
        push_long(m, r, 0x00079CB6u);
        Gl_02B58C(m, r);
    }

    /* 0x079CB6 lea.l -$4124(a5),a1 ; 0x079CBA tst.b $30(a1) ; 0x079CBE beq.b $79cca */
    r->a[1] = a5 - 0x4124u;
    if (rd8(m, r->a[1] + 0x30u) != 0u) {
        /* 0x079CC0 jsr $79ccc(pc) ; 0x079CC4 jmp $2b97c.l */
        push_long(m, r, 0x00079CC4u);
        Gl_079CCC(m, r);
        return Gl_02B97C(m, r);
    }

    r->a[7] = sp + 4u;                                 /* 0x079CCA rts */
    return 0;
}
