/* ROM 0x0363DE: AI handlers 0x0363DE-0x036409 (reached by call 0x0363E4), ending in 0x0337C8, 0x03380C, 0x033ADC */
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

int Kk_0363DE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0363EAu: goto L_0363EA;
    case 0x0363F2u: goto L_0363F2;
    default: goto L_0363DE;
    }

L_0363DE:
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x0363DE move.b #$ff, $67(a2) */
    push_long(m, r, 0x0363EAu);                                        /* 0x0363E4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0363EA:
    if ((r->sr & 4u) != 0u) return leave(r, 0x036708u);                /* 0x0363EA beq.w $36708 */
    push_long(m, r, 0x0363F2u);                                        /* 0x0363EE jsr $33896(pc) */
    return leave(r, 0x033896u);
L_0363F2:
    if (rd16(m, r->a[2] + 0x138u) != 0u) return leave(r, 0x03380Cu);   /* 0x0363F2 tst.w $138(a2); 0x0363F6 bne.w $3380c */
    if ((uint16_t)r->d[2] < 0x40u) return leave(r, 0x033ADCu);         /* 0x0363FA cmpi.w #$40, d2; 0x0363FE bcs.w $33adc */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u));   /* 0x036402 dbra d1, $363de */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_0363DE;                   /* 0x036402 dbra d1, $363de */
    return leave(r, 0x0337C8u);                                        /* 0x036406 bra.w $337c8 */
}
