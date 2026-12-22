/* ROM 0x0392DC: AI handlers 0x0392DC-0x039303 (beq 0392E0) */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_0392DC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0392FEu: goto L_0392FE;
    default: goto L_0392DC;
    }

L_0392DC:
    if (rd16(m, r->a[2] + 0x11Eu) != 0u) {                             /* 0x0392DC tst.w $11e(a2); 0x0392E0 beq.b $392e6 */
        wr16(m, r->a[2] + 0x11Eu, (uint16_t)(rd16(m, r->a[2] + 0x11Eu) - 1u)); /* 0x0392E2 subq.w #$1, $11e(a2) */
    }
    if ((int8_t)rd8(m, r->a[2]) < 0) goto L_039302;                    /* 0x0392E6 tst.b $0(a2); 0x0392EA bmi.b $39302 */
    if (rd8(m, r->a[5] + 0x139Au) == 0u) goto L_039302;                /* 0x0392EC tst.b $139a(a5); 0x0392F0 beq.b $39302 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0392F2 clr.w $58(a2) */
L_0392F6:
    push_word(m, r, 1u);                                               /* 0x0392F6 move.w #$1, -(a7) */
    push_long(m, r, 0x0392FEu);                                        /* 0x0392FA jsr $a86.w */
    return leave(r, 0x000A86u);
L_0392FE:
    r->a[7] += 2u;                                                     /* 0x0392FE addq.l #$2, a7 */
    goto L_0392F6;                                                     /* 0x039300 bra.b $392f6 */
L_039302:
    return rts(m, r);                                                  /* 0x039302 rts */
}
