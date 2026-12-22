/* ROM 0x03A444: pick AI action/range entry from 0x03A420 via PRNG, check distance match in 0x02ABAA, and exit to 0x03A03E on second PRNG roll < 0x6666. */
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

/* ROM 0x02ABB0: walk forward/backward until |dx| reaches D0.w; up to its first yield. */
static int s_02ABB0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0], d2w = (uint16_t)r->d[2];
    if (d2w == d0w) return Kk_02A516(m, r);                            /* 0x02ABB0 cmp.w d0, d2; 0x02ABB4 beq.w $2a516 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02ABB8 / 0x02ABEC swap d0 */
    push_long(m, r, r->d[0]);                                          /* 0x02ABBA / 0x02ABEE move.l d0, -(a7) */
    wr16(m, r->a[2] + 0x58u, d2w > d0w ? 1u : 2u);                     /* 0x02ABF0 move.w #$1, $58(a2) / 0x02ABBC move.w #$2, $58(a2) */
    push_long(m, r, d2w > d0w ? 0x02ABFAu : 0x02ABC6u);                /* 0x02ABF6 / 0x02ABC2 jsr $2a8a2(pc) */
    return yield_02A8A2(m, r);
}

/* ROM 0x02ABAA: walk until |D2.w| == D0.w; r->pc = 0x000A86 when it yields. */
static int s_02ABAA(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0) r->d[2] = set_word(r->d[2], (uint16_t)-(uint16_t)r->d[2]); /* 0x02ABAA tst.w d2; 0x02ABAE neg.w d2 */
    return s_02ABB0(m, r);
}

int Kk_03A444(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03A462u: goto L_03A462;
    default: goto L_03A444;
    }

L_03A444:
    push_long(m, r, 0x03A448u);                                        /* 0x03A444 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x1Cu));          /* 0x03A448 andi.w #$1c, d0 */
    r->d[1] = rd32(m, 0x03A420u + (uint32_t)(int16_t)r->d[0]);         /* 0x03A44C move.l $3a420(pc, d0.w), d1 */
    r->d[0] = set_word(r->d[0], 0x60u);                                /* 0x03A450 move.w #$60, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03A454 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                    /* 0x03A456 move.w d1, d0 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                       /* 0x03A458 swap d1 */
    push_word(m, r, (uint16_t)r->d[1]);                                /* 0x03A45A move.w d1, -(a7) */
    push_long(m, r, 0x03A462u);                                        /* 0x03A45C jsr $2abaa.l */
    if (s_02ABAA(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03A462:
    push_long(m, r, 0x03A466u);                                        /* 0x03A462 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] < 0x6666u) return leave(r, 0x03A03Eu);       /* 0x03A466 cmpi.w #$6666, d0; 0x03A46A bcs.w $3a03e */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));                     /* 0x03A46E move.w (a7)+, d0 */
    r->a[7] += 2u;
    return leave(r, 0x02A96Au);                                        /* 0x03A470 jmp $2a96a.l */
}
