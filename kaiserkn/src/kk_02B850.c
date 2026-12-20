/* ROM 0x02B850: CPU AI handler (entry 0x20 of the dispatch table at 0x02B5DC,
 * reached by jmp (a0) from 0x02B6B4): pick action 4 or 5 at random
 * (PRNG 0x001FFA & 1, +4), start it with 0x02AA22 (store it in $58(a2) and
 * wait up to 8 frames through 0x02A8A2) and then step frames until the
 * fighter's y word $8(a2) reaches 0x50, then request action 0x2C via
 * 0x02A9E0. Task code: the segment from the entry ends at the first frame
 * yield, jsr $A86 inside 0x02A8A2 (0x02A8A6). The rest of the handler runs
 * after that yield (resume point 0x02A8AA, shared by every AI handler). */
#include "kk_auto.h"

int Kk_02B850(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t w;

    if (r->pc != 0x0002B850u) {
        return -1;
    }
    push_long(m, r, 0x0002B854u);                                  /* 0x02B850 jsr $1ffa.w */
    /* ROM 0x001FFA: advance the 16-bit PRNG at A5-0x1E40, result in D0.w */
    w = rd16(m, a5 - 0x1E40u);                                     /* 0x001FFA move.w -$1e40(a5),d0 */
    w ^= 0x9630u;                                                  /* 0x001FFE eori.w #$9630,d0 */
    w = (uint16_t)(w - 0x6553u);                                   /* 0x002002 subi.w #$6553,d0 */
    w = (uint16_t)((w << 2) | (w >> 14));                          /* 0x002006 rol.w #2,d0 */
    wr16(m, a5 - 0x1E40u, w);                                      /* 0x002008 move.w d0,-$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */

    w = (uint16_t)((w & 1u) + 4u);                                 /* 0x02B854 andi.w #$1,d0 ; 0x02B858 addq.w #$4,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;

    push_long(m, r, 0x0002B860u);                                  /* 0x02B85A jsr $2aa22.l */
    /* ROM 0x02AA22: start AI action D0.w and wait for it (up to 8 frames) */
    wr16(m, r->a[2] + 0x58u, w);                                   /* 0x02AA22 move.w d0,$58(a2) */
    r->d[1] = 8u;                                                  /* 0x02AA26 moveq #$8,d1 */
    r->d[1] = 7u;                                                  /* 0x02AA28 subq.w #$1,d1 ; bmi.w $2a500 (not taken) */
    push_long(m, r, 0x0002AA32u);                                  /* 0x02AA2E jsr $2a8a2(pc) */
    /* ROM 0x02A8A2: wait one frame, then sample the fighters' state */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
