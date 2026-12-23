/* ROM 0x0335F2: CPU fighter AI distance branch; for D2.w <= 0x90 pick move 0x1F via Kk_02A96A (yielding at 0x000A86), else exit to 0x030FBC (reset SP from A2+0x122, test D7/D6, run Kk_03107A, dispatch via 0x03100A -> 0x0330DE/0x031B64 -> Kk_033574/0x033376). */
#include "kk_auto.h"

static int entry_0335F2(const f3mem_t *m, f3regs_t *r)
{
    if ((uint16_t)r->d[2] > 0x90u) {                               /* 0x0335F2 cmpi.w #$90, d2; 0x0335F6 bhi.w $30fbc */
        r->pc = 0x030FBCu;
        return Kk_030FBC(m, r);
    }
    r->d[0] = set_word(r->d[0], 0x1Fu);                            /* 0x0335FA move.w #$1f, d0 */
    push_long(m, r, 0x033604u);                                    /* 0x0335FE jsr $2a96a.l */
    r->pc = 0x02A96Au;
    return Kk_02A96A(m, r);
}

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_0335F2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033604u: goto L_033604;   /* other entry of this span */
    case 0x033626u: goto L_033626;
    case 0x03364Cu: goto L_03364C;
    case 0x03365Au: goto L_03365A;
    default: return entry_0335F2(m, r);
    }

L_033604:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FBCu);                /* 0x033604 beq.w $30fbc */
    if ((uint16_t)r->d[2] > 0x60u) return leave(r, 0x030FBCu);         /* 0x033608 cmpi.w #$60, d2; 0x03360C bhi.w $30fbc */
    push_long(m, r, 0x033614u);                                        /* 0x033610 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) return leave(r, 0x030FBCu);            /* 0x033614 btst.b #$0, d0; 0x033618 beq.w $30fbc */
    r->d[0] = set_word(r->d[0], 0x1Cu);                                /* 0x03361C move.w #$1c, d0 */
    push_long(m, r, 0x033626u);                                        /* 0x033620 jsr $2a998.l */
    r->pc = 0x02A998u;
    if (Kk_02A998(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033626:
    push_long(m, r, 0x03362Au);                                        /* 0x033626 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) return leave(r, 0x030FBCu);            /* 0x03362A btst.b #$0, d0; 0x03362E beq.w $30fbc */
    if ((uint16_t)r->d[2] > 0x74u) return leave(r, 0x030FBCu);         /* 0x033632 cmpi.w #$74, d2; 0x033636 bhi.w $30fbc */
    if ((uint16_t)r->d[2] < 0x50u) goto L_033650;                      /* 0x03363A cmpi.w #$50, d2; 0x03363E bcs.w $33650 */
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x033642 move.w #$1d, d0 */
    push_long(m, r, 0x03364Cu);                                        /* 0x033646 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03364C:
    return leave(r, 0x030FBCu);                                        /* 0x03364C bra.w $30fbc */
L_033650:
    r->d[0] = set_word(r->d[0], 0x39u);                                /* 0x033650 move.w #$39, d0 */
    push_long(m, r, 0x03365Au);                                        /* 0x033654 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03365A:
    return leave(r, 0x030FBCu);                                        /* 0x03365A bra.w $30fbc */
}
