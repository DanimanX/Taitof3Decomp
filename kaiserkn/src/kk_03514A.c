/* ROM 0x03514A: AI handlers 0x03514A-0x03518B (bcs 0350C6), ending in 0x0337C8, 0x035B8C */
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

int Kk_03514A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x035150u: goto L_035150;
    case 0x03516Au: goto L_03516A;
    case 0x035188u: goto L_035188;
    default: goto L_03514A;
    }

L_03514A:
    r->a[0] = 0x03518Cu;                                               /* 0x03514A lea.l $3518c.l, a0 */
L_035150:
    if ((uint16_t)r->d[2] <= rd16(m, r->a[0] + 2u)) {                  /* 0x035150 cmp.w $2(a0), d2; 0x035154 bhi.w $35160 */
        if ((uint16_t)r->d[3] < rd16(m, r->a[0] + 4u)) goto L_035180;  /* 0x035158 cmp.w $4(a0), d3; 0x03515C bcs.w $35180 */
    }
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x035160 clr.w $58(a2) */
    push_long(m, r, 0x03516Au);                                        /* 0x035164 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03516A:
    if (rd16(m, r->a[3] + 0x5Au) == 0xCu) return leave(r, 0x035B8Cu);  /* 0x03516A cmpi.w #$c, $5a(a3); 0x035170 beq.w $35b8c */
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0337C8u);     /* 0x035174 btst.b #$1d, d6; 0x035178 beq.w $337c8 */
    goto L_035150;                                                     /* 0x03517C bra.w $35150 */
L_035180:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x035180 move.w (a0), d0 */
    push_long(m, r, 0x035188u);                                        /* 0x035182 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_035188:
    return leave(r, 0x0337C8u);                                        /* 0x035188 bra.w $337c8 */
}
