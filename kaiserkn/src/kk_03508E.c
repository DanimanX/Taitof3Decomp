/* ROM 0x03508E: task segment; clear A2+0x58 and call 0x02A8A2 which yields 1 frame via jsr $A86. */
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

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_03508E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x035098u: goto L_035098;
    default: goto L_03508E;
    }

L_03508E:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03508E clr.w $58(a2) */
    push_long(m, r, 0x035098u);                                        /* 0x035092 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_035098:
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) {                       /* 0x035098 tst.l $3c(a3); 0x03509C bpl.w $350a8 */
        r->d[0] = set_word(r->d[0], 0xFFFFu);                          /* 0x0350A0 move.w #$ffff, d0 */
        goto L_0350B2;                                                 /* 0x0350A4 bra.w $350b2 */
    }
    if ((r->d[6] & 0x20000000u) != 0u) goto L_03508E;                  /* 0x0350A8 btst.b #$1d, d6; 0x0350AC bne.w $3508e */
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x0350B0 clr.w d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                  /* its flags: a beq / bmi after the rts reads them */
L_0350B2:
    return rts(m, r);                                                  /* 0x0350B2 rts */
}
