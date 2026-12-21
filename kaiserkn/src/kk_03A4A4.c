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

int Kk_03A4A4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03A4A4u: break;
    default: return -1;
    }

    if (rd16(m, r->a[3] + 0x1Au) != 0u) {                   /* 0x03A4A4..0x03A4A8 tst.w $1a(a3), bne $3a40a */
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
