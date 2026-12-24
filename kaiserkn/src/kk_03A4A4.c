/* ROM 0x03A494: also translated in this file (lines with its addresses) */
/* ROM 0x03A4A4: choose a timed wait or one of two attack paths up to the first frame yield. */
#include "kk_auto.h"

/* ROM 0x02A8A2: suspend the task for one frame. */
static int yield_frame(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                    /* 0x02A8A2 move.w #1,-(a7) */
    push_long(m, r, 0x02A8AAu);                             /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x02AA22: request the move and begin polling for it. */
static int begin_move(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);            /* 0x02AA22 move.w d0,$58(a2) */
    r->d[1] = 7u;                                           /* 0x02AA26..0x02AA2A moveq #8,d1, subq.w #1,d1, bmi untaken */
    push_long(m, r, 0x02AA32u);                             /* 0x02AA2E jsr $2a8a2(pc) */
    return yield_frame(m, r);
}

/* ROM 0x02AA3C: call the move request routine. */
static int request_move(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x02AA40u);                             /* 0x02AA3C jsr $2aa22(pc) */
    return begin_move(m, r);
}

static int entry_03A4A4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03A4A4u: break;
    /* 0x03A4CC jumps into its own pointer list (jmp, not jmp through the pointer): the CPU runs the longs 0x03A494-0x03A4A3
     * as "ori.b #imm,d3" and falls into 0x03A4A4 */
    case 0x03A494u: r->d[3] |= 0x3Eu;                       /* 0x03A494 ori.b #$3e, d3 */
        /* fall through */
    case 0x03A498u: r->d[3] |= 0x50u;                       /* 0x03A498 ori.b #$50, d3 */
        /* fall through */
    case 0x03A49Cu: r->d[3] |= 0xCCu;                       /* 0x03A49C ori.b #$cc, d3 */
        /* fall through */
    case 0x03A4A0u: r->d[3] |= 0xDAu;                       /* 0x03A4A0 ori.b #$da, d3 */
        break;
    case 0x03A40Au: goto L_03A40A;   /* entry: handler in the weight table 0x03A1B8 */
    default: return -1;
    }

    if (rd16(m, r->a[3] + 0x1Au) != 0u) {                   /* 0x03A4A4..0x03A4A8 tst.w $1a(a3), bne $3a40a */
L_03A40A:
        push_long(m, r, 0x03A410u);                         /* 0x03A40A jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) return -1;
        push_long(m, r, 0x03A414u);                         /* 0x03A410 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) return -1;
        r->d[0] = set_word(r->d[0], (r->d[0] & 0x18u) + 8u); /* 0x03A414..0x03A418 andi.w #$18,d0, addq.w #8,d0 */
        r->pc = 0x02AB1Eu;                                  /* 0x03A41A jmp $2ab1e.l */
        return Kk_02AB1E(m, r);
    }

    r->d[0] = 0x007F0000u;                                  /* 0x03A4AC..0x03A4AE moveq #$7f,d0, swap d0 */
    push_long(m, r, 0x03A4B4u);                             /* 0x03A4B0 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] < 0x6666u) {                      /* 0x03A4B4..0x03A4B8 cmpi.w #$6666,d0, bcs $3a4d0 */
        r->d[0] = set_word(r->d[0], 5u);                    /* 0x03A4D0 move.w #5,d0 */
        return request_move(m, r);                          /* 0x03A4D4 jmp $2aa3c.l */
    }

    push_long(m, r, 0x03A4BEu);                             /* 0x03A4BA jsr $3a502(pc) */
    r->pc = 0x03A502u;
    return Kk_03A502(m, r);                                 /* Yields before returning to 0x03A4BE. */
}

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_03A4A4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03A4BEu: goto L_03A4BE;   /* other entry of this span */
    case 0x03A4C4u: goto L_03A4C4;   /* other entry of this span */
    case 0x03A4DAu: goto L_03A4DA;   /* other entry of this span */
    case 0x03A4E8u: goto L_03A4E8;   /* other entry of this span */
    case 0x0003A4FEu: goto L_03A4FE;
    default: return entry_03A4A4(m, r);
    }

L_03A4BE:
    push_long(m, r, 0x03A4C4u);                                        /* 0x03A4BE jsr $39fc8.l */
    if (Kk_039FC8(m, r) < 0) return -1;
L_03A4C4:
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03A03Eu);               /* 0x03A4C4 beq.w $3a03e */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xCu));           /* 0x03A4C8 andi.w #$c, d0 */
    return leave(r, 0x03A494u + (uint32_t)(int16_t)r->d[0]);           /* 0x03A4CC jmp $3a494(pc, d0.w) */
L_03A4DA:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x03A4DA move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x03A4DE andi.b #$3, d0 */
    if ((uint8_t)r->d[0] == 0u) return leave(r, 0x03A514u);            /* 0x03A4E2 beq.w $3a514 */
    return rts(m, r);                                                  /* 0x03A4E6 rts */
L_03A4E8:
    if ((r->d[6] & 0x4000000u) == 0u) return leave(r, 0x03A4FEu);      /* 0x03A4E8 btst.b #$1a, d6; 0x03A4EC beq.b $3a4fe */
    if ((r->d[6] & 0x40000u) == 0u) return leave(r, 0x03A4FEu);        /* 0x03A4EE btst.b #$12, d6; 0x03A4F2 beq.b $3a4fe */
    if ((int32_t)rd32(m, r->a[3] + 8u) > 0) return leave(r, 0x03A4FEu); /* 0x03A4F4 tst.l $8(a3); 0x03A4F8 bgt.b $3a4fe */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x03A4FA moveq #$ff, d0 */
    return rts(m, r);                                                  /* 0x03A4FC rts */
L_03A4FE:
    r->d[0] = 0u;                                                      /* 0x03A4FE moveq #$0, d0 */
    return rts(m, r);                                                  /* 0x03A500 rts */
}
