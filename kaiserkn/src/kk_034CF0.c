/* ROM 0x034CF0: poll Kk_0347FC; if >=0 set A2+0x58=1 and yield via 0x02A8A2; else call Kk_02ACB4 and if >=0x40 set A2+0x58=1 and yield via 0x02A8A2; else re-poll Kk_0347FC and exit to 0x0337C8 if zero, or call Kk_02A770, clear A2+0x58, and yield via 0x02A8A2 (jsr $A86). */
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

int Kk_034CF0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034D04u: goto L_034D04;
    case 0x034D22u: goto L_034D22;
    case 0x034D3Eu: goto L_034D3E;
    default: goto L_034CF0;
    }

L_034CF0:
    push_long(m, r, 0x034CF4u);                                        /* 0x034CF0 jsr $347fc(pc) */
    if (Kk_0347FC(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_034D08;                           /* 0x034CF4 bmi.w $34d08 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x034CF8 move.w #$1, $58(a2) */
    push_long(m, r, 0x034D04u);                                        /* 0x034CFE jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_034D04:
    goto L_034CF0;                                                     /* 0x034D04 bra.w $34cf0 */
L_034D08:
    push_long(m, r, 0x034D0Eu);                                        /* 0x034D08 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0x40) goto L_034D26;                        /* 0x034D0E cmpi.w #$40, d0; 0x034D12 blt.w $34d26 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x034D16 move.w #$1, $58(a2) */
    push_long(m, r, 0x034D22u);                                        /* 0x034D1C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_034D22:
    goto L_034D08;                                                     /* 0x034D22 bra.w $34d08 */
L_034D26:
    push_long(m, r, 0x034D2Au);                                        /* 0x034D26 jsr $347fc(pc) */
    if (Kk_0347FC(m, r) < 0) return -1;
    if (((int8_t)rd8(m, r->a[0] + 1u) < 0 ? (uint16_t)r->d[0] : rd8(m, r->a[0] + 1u)) == 0u) return leave(r, 0x0337C8u); /* 0x034D2A beq.w $337c8 */
    push_long(m, r, 0x034D34u);                                        /* 0x034D2E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x034D34 clr.w $58(a2) */
    push_long(m, r, 0x034D3Eu);                                        /* 0x034D38 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_034D3E:
    goto L_034D26;                                                     /* 0x034D3E bra.w $34d26 */
}
