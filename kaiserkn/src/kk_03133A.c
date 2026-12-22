/* ROM 0x03133A: fighter AI task step: clear A2+0x138 and dispatch on the opponent state and the distance D2. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03133A(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x03133A clr.w $138(a2) */
    if (rd16(m, r->a[3] + 0x58u) == 6u) return leave(r, 0x0330DEu);    /* 0x03133E cmpi.w #$6, $58(a3); 0x031344 beq.w $330de */
    if ((uint16_t)r->d[2] <= 0xC0u) {                                  /* 0x031348 cmpi.w #$c0, d2; 0x03134C bhi.b $3136a */
        if ((uint16_t)r->d[2] > 0xA0u) return leave(r, 0x03199Au);     /* 0x03134E cmpi.w #$a0, d2; 0x031352 bhi.w $3199a */
        if ((uint16_t)r->d[2] > 0x80u) return leave(r, 0x031476u);     /* 0x031356 cmpi.w #$80, d2; 0x03135A bhi.w $31476 */
        if ((uint16_t)r->d[2] > 0x60u) return leave(r, 0x03161Au);     /* 0x03135E cmpi.w #$60, d2; 0x031362 bhi.w $3161a */
        return leave(r, 0x03179Cu);                                    /* 0x031366 bra.w $3179c */
    }
    if (rd32(m, r->a[3] + 0x34u) == 0u) return leave(r, 0x0330DEu);    /* 0x03136A tst.l $34(a3); 0x03136E beq.w $330de */
    r->a[0] = 0x03137Au;                                               /* 0x031372 lea.l $3137a(pc), a0 */
    /* DATA 0x03137A-0x031475: weight table read by 0x031B64: 7 entries of 16 words + target, the last one all 0x00FF */
    return leave(r, 0x031B64u);                                        /* 0x031376 bra.w $31b64 */
}
