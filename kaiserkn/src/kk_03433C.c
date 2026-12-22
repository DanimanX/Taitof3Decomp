/* ROM 0x03433C: AI handlers 0x03433C-0x034367 (targets of the weight table 0x0340F8), ending in 0x0337C8, 0x034FC6, 0x035B8C */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

int Kk_03433C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034352u: goto L_034352;
    default: goto L_03433C;
    }

L_03433C:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0337C8u);             /* 0x03433C tst.l d6; 0x03433E bpl.w $337c8 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x034342 clr.w $58(a2) */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x034346 move.b #$ff, $67(a2) */
    push_long(m, r, 0x034352u);                                        /* 0x03434C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_034352:
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x034FC6u);    /* 0x034352 cmpi.w #$6, $5c(a3); 0x034358 beq.w $34fc6 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x035B8Cu);  /* 0x03435C cmpi.w #$b, $5c(a3); 0x034362 beq.w $35b8c */
    goto L_03433C;                                                     /* 0x034366 bra.b $3433c */
}
