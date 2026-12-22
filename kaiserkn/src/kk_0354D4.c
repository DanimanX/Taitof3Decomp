/* ROM 0x0354D4: set action A2+0x58 to 0x1C and yield 1 frame via 0x02A8A2 -> 0x000A86. */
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

int Kk_0354D4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0354E0u: goto L_0354E0;
    default: goto L_0354D4;
    }

L_0354D4:
    wr16(m, r->a[2] + 0x58u, 0x1Cu);                                   /* 0x0354D4 move.w #$1c, $58(a2) */
    push_long(m, r, 0x0354E0u);                                        /* 0x0354DA jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0354E0:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0337C8u);     /* 0x0354E0 btst.b #$1d, d6; 0x0354E4 beq.w $337c8 */
    if ((r->d[6] & 0x40000000u) == 0u) return leave(r, 0x0337C8u);     /* 0x0354E8 btst.b #$1e, d6; 0x0354EC beq.w $337c8 */
    goto L_0354D4;                                                     /* 0x0354F0 bra.w $354d4 */
}
