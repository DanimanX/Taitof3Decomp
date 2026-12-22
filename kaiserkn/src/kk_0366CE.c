/* ROM 0x0366CE: AI handlers 0x0366CE-0x0366FF (reached by call 0x0366D2), ending in 0x03380C, 0x036708 */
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

int Kk_0366CE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0366D8u: goto L_0366D8;
    case 0x0366E0u: goto L_0366E0;
    case 0x036700u: goto L_036700;
    default: goto L_0366CE;
    }

L_0366CE:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0366CE clr.w $58(a2) */
    push_long(m, r, 0x0366D8u);                                        /* 0x0366D2 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0366D8:
    if ((r->sr & 4u) != 0u) return leave(r, 0x036708u);                /* 0x0366D8 beq.w $36708 */
    push_long(m, r, 0x0366E0u);                                        /* 0x0366DC jsr $33896(pc) */
    return leave(r, 0x033896u);
L_0366E0:
    if (rd16(m, r->a[2] + 0x138u) != 0u) return leave(r, 0x03380Cu);   /* 0x0366E0 tst.w $138(a2); 0x0366E4 bne.w $3380c */
    if ((uint16_t)r->d[2] > rd16(m, r->a[0] + 2u)) goto L_0366CE;      /* 0x0366E8 cmp.w $2(a0), d2; 0x0366EC bhi.w $366ce */
    if ((uint16_t)r->d[3] > rd16(m, r->a[0] + 4u)) goto L_0366CE;      /* 0x0366F0 cmp.w $4(a0), d3; 0x0366F4 bhi.w $366ce */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x0366F8 move.w (a0), d0 */
    push_long(m, r, 0x036700u);                                        /* 0x0366FA jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036700:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x036700 clr.w $138(a2) */
    return leave(r, 0x0337C8u);                                        /* 0x036704 bra.w $337c8 */
}
