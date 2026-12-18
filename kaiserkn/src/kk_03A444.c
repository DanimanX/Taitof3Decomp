/* ROM 0x03A444: pick AI action/range entry from 0x03A420 via PRNG, check distance match in 0x02ABAA, and exit to 0x03A03E on second PRNG roll < 0x6666. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at (A5-0x1E40) and return new word in D0.w. */
static void helper_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5), d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630, d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553, d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #2, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0, -$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

/* ROM 0x02ABAA: take |D2.w| and return -1 via Kk_02A516 if |D2.w| == D0.w, else yield via 0x02A8A2. */
static int helper_02ABAA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d2w = (uint16_t)r->d[2];

    if ((int16_t)d2w < 0) {                                        /* 0x02ABAA..0x02ABAC tst.w d2 ; bpl.b $2abb0 */
        d2w = (uint16_t)(-(int16_t)d2w);                           /* 0x02ABAE neg.w d2 */
        r->d[2] = set_word(r->d[2], d2w);
    }
    if (d2w == d0w) {                                              /* 0x02ABB0..0x02ABB4 cmp.w d0,d2 ; bhi.b $2abec ; beq.w $2a516 */
        return Kk_02A516(m, r);
    }
    /* 0x02ABB8/0x02ABEC (no capture reaches it yet, not counted) -> 0x02A8A2 -> 0x000A86 (task yield) */
    return -1;
}

int Kk_03A444(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint32_t d1;

    push_long(m, r, 0x0003A448u);                                  /* 0x03A444 jsr $1ffa.w */
    helper_001FFA(m, r);

    d0w = (uint16_t)(r->d[0] & 0x001Cu);                           /* 0x03A448 andi.w #$1c, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d1 = rd32(m, 0x0003A420u + (uint32_t)(int32_t)(int16_t)d0w);   /* 0x03A44C move.l $3a420(pc, d0.w), d1 */
    r->d[1] = d1;

    r->d[0] = 0x00600000u | (d1 & 0xFFFFu);                        /* 0x03A450..0x03A456 move.w #$60,d0 ; swap d0 ; move.w d1,d0 */
    d1 = (d1 << 16) | (d1 >> 16);                                  /* 0x03A458 swap d1 */
    r->d[1] = d1;
    push_word(m, r, (uint16_t)d1);                                 /* 0x03A45A move.w d1, -(a7) */

    push_long(m, r, 0x0003A462u);                                  /* 0x03A45C jsr $2abaa.l */
    if (helper_02ABAA(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0003A466u);                                  /* 0x03A462 jsr $1ffa.w */
    helper_001FFA(m, r);
    if ((uint16_t)r->d[0] < 0x6666u) {                             /* 0x03A466..0x03A46A cmpi.w #$6666, d0 ; bcs.w $3a03e */
        return 0;                                                  /* exits to 0x03A03E (pushed word stays on stack) */
    }

    /* 0x03A46E..0x03A470 (no capture reaches it yet, not counted) move.w (a7)+,d0 ; jmp $2a96a.l -> 0x000A86 (task yield) */
    return -1;
}
