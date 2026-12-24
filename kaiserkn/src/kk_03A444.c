/* ROM 0x03A444: pick AI action/range entry from 0x03A420 via PRNG, check distance match in 0x02ABAA, and exit to 0x03A03E on second PRNG roll < 0x6666. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* ROM 0x02ABAA: walk until |D2.w| == D0.w; r->pc = 0x000A86 when it yields. */
static int s_02ABAA(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0) r->d[2] = set_word(r->d[2], (uint16_t)-(uint16_t)r->d[2]); /* 0x02ABAA tst.w d2; 0x02ABAE neg.w d2 */
    return (r->pc = 0x02ABB0u, Kk_02ABB0(m, r));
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
