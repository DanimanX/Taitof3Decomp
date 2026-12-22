/* ROM 0x03546A: AI handlers 0x03546A-0x035497 (reached by dbra 0x035482), ending in 0x0337C8, 0x03541E */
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

int Kk_03546A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03547Eu: goto L_03547E;
    case 0x035494u: goto L_035494;
    default: goto L_03546A;
    }

L_03546A:
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 4) goto L_03548A;          /* 0x03546A cmpi.w #$4, $62(a3); 0x035470 bgt.w $3548a */
    push_long(m, r, r->d[0]);                                          /* 0x035474 movem.l d0, -(a7) */
    push_long(m, r, 0x03547Eu);                                        /* 0x035478 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03547E:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x03547E movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));   /* 0x035482 dbra d0, $3546a */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_03546A;                   /* 0x035482 dbra d0, $3546a */
    return leave(r, 0x0337C8u);                                        /* 0x035486 bra.w $337c8 */
L_03548A:
    r->d[0] = set_word(r->d[0], 0xAu);                                 /* 0x03548A move.w #$a, d0 */
    push_long(m, r, 0x035494u);                                        /* 0x03548E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_035494:
    return leave(r, 0x03541Eu);                                        /* 0x035494 bra.w $3541e */
}
