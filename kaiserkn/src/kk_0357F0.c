/* ROM 0x0357F0: AI handlers 0x0357F0-0x035857 (targets of the weight table 0x035710), ending in 0x0337C8, 0x0357C4 */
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

int Kk_0357F0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03583Cu: goto L_03583C;   /* entry: handler in the weight table 0x035624 */
    case 0x035818u: goto L_035818;   /* other entry of this span */
    case 0x035820u: goto L_035820;   /* other entry of this span */
    case 0x0357FCu: goto L_0357FC;
    case 0x035838u: goto L_035838;
    case 0x035854u: goto L_035854;
    default: goto L_0357F0;
    }

L_0357F0:
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x0357F0 move.w #$1, $58(a2) */
    push_long(m, r, 0x0357FCu);                                        /* 0x0357F6 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0357FC:
    if ((uint16_t)r->d[2] == 0xD3u) goto L_03583C;                     /* 0x0357FC cmpi.w #$d3, d2; 0x035800 beq.w $3583c */
    if ((r->d[6] & 0x20000000u) != 0u) goto L_0357F0;                  /* 0x035804 btst.b #$1d, d6; 0x035808 bne.w $357f0 */
    if ((r->d[6] & 0x40000000u) == 0u) return leave(r, 0x0337C8u);     /* 0x03580C btst.b #$1e, d6; 0x035810 beq.w $337c8 */
    return leave(r, 0x0357C4u);                                        /* 0x035814 bra.w $357c4 */
L_035818:
    r->d[0] = set_word(r->d[0], 4u);                                   /* 0x035818 move.w #$4, d0 */
    goto L_035840;                                                     /* 0x03581C bra.w $35840 */
L_035820:
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x035820 move.w #$5, d0 */
    r->a[0] = 0x03463Au;                                               /* 0x035824 lea.l $3463a.l, a0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03582A swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x03582C move.w (a0), d0 */
    r->d[1] = rd32(m, r->a[0] + 2u);                                   /* 0x03582E move.l $2(a0), d1 */
    push_long(m, r, 0x035838u);                                        /* 0x035832 jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_035838:
    return leave(r, 0x0357C4u);                                        /* 0x035838 bra.w $357c4 */
L_03583C:
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x03583C move.w #$5, d0 */
L_035840:
    r->a[0] = 0x03463Au;                                               /* 0x035840 lea.l $3463a.l, a0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x035846 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x035848 move.w (a0), d0 */
    r->d[1] = rd32(m, r->a[0] + 2u);                                   /* 0x03584A move.l $2(a0), d1 */
    push_long(m, r, 0x035854u);                                        /* 0x03584E jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_035854:
    return leave(r, 0x0337C8u);                                        /* 0x035854 bra.w $337c8 */
}
