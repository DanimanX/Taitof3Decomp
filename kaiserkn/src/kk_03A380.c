/* ROM 0x03A380: advance PRNG via 0x001FFA, pack (((D0.w & 0xC) + 4) << 16) | 0x00FF into D0, and tail-jump to 0x02ABAA (yields at 0x000A86 on mismatch or returns via Kk_02A516 on |D2.w| == 0xFF). */
#include "kk_auto.h"

/* ROM 0x02ABAA: compare |D2.w| against D0.w; on mismatch set A2+0x58 to 1 (far) or 2 (near), push swapped D0, and yield via 0x02A8A2; on equality jump to Kk_02A516. */
static int sKk_02ABAA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d2w = (uint16_t)r->d[2];

    if ((int16_t)d2w < 0) {                                        /* 0x02ABAA..0x02ABAC tst.w d2 ; bpl.b $2abb0 */
        d2w = (uint16_t)(0u - d2w);                                /* 0x02ABAE neg.w d2 */
        r->d[2] = set_word(r->d[2], d2w);
    }

    if (d2w > d0w) {                                               /* 0x02ABB0..0x02ABB2 cmp.w d0, d2 ; bhi.b $2abec */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);               /* 0x02ABEC swap d0 */
        push_long(m, r, r->d[0]);                                  /* 0x02ABEE move.l d0, -(a7) */
        wr16(m, r->a[2] + 0x58u, 1u);                              /* 0x02ABF0 move.w #$1, $58(a2) */
        push_long(m, r, 0x0002ABFAu);                              /* 0x02ABF6 jsr $2a8a2(pc) */
        push_word(m, r, 1u);                                       /* 0x02A8A2 move.w #$1, -(a7) */
        push_long(m, r, 0x0002A8AAu);                              /* 0x02A8A6 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }

    if (d2w == d0w) {                                              /* 0x02ABB4 beq.w $2a516 */
        return Kk_02A516(m, r);
    }

    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x02ABB8 swap d0 */
    push_long(m, r, r->d[0]);                                      /* 0x02ABBA move.l d0, -(a7) */
    wr16(m, r->a[2] + 0x58u, 2u);                                  /* 0x02ABBC move.w #$2, $58(a2) */
    push_long(m, r, 0x0002ABC6u);                                  /* 0x02ABC2 jsr $2a8a2(pc) */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_03A380(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint32_t d0;

    push_long(m, r, 0x0003A384u);                                  /* 0x03A380 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }

    d0w = (uint16_t)(r->d[0] & 0x000Cu);                           /* 0x03A384 andi.w #$c, d0 */
    d0w = (uint16_t)(d0w + 4u);                                    /* 0x03A388 addq.w #$4, d0 */
    d0 = set_word(r->d[0], d0w);
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x03A38A swap d0 */
    d0 = set_word(d0, 0x00FFu);                                    /* 0x03A38C move.w #$ff, d0 */
    r->d[0] = d0;

    return sKk_02ABAA(m, r);                                       /* 0x03A390 jmp $2abaa.l */
}
