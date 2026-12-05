/* ROM 0x00BBB8: per-frame fragment of the 0x239-tick intro/wipe loop (resume
 * after the Line-A 0xA010 yield at 0x00BBB4): drop the yield word, draw the
 * eight message rows through 0x00BC8E, count D7 down from 0x239 and, when it
 * reaches 0x10E, queue the one-shot 0x0F49F2 call through Line-A 0xA011.
 * The capture's post state is taken at 0x00BBBE (right after 0x00BC8E returns);
 * the D7 loop tail at 0x00BBD8 and everything after 0x00BBDE are not reached. */
#include "bb_auto.h"

/* ROM 0x00BC8E: fill the eight 0x20-byte message rows at A5-0x6BB8 from the
 * 12-byte tile table 0x00BCEA, starting at (A5-0x7FFE >> 4) % 6, then store the
 * pad words 0x00BD78[bits 27..24] and 0x00BD78[(bits 27..24) ^ 4] into the last
 * row's +4 and +0x24. */
static void h_0BC8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6, a0;
    uint32_t d0;
    uint16_t d1;

    a6 = a5 - 0x6BB8u;                                 /* 0x00BC8E lea.l -$6bb8(a5),a6 */
    r->a[6] = a6;
    a0 = 0x0000BCEAu;                                  /* 0x00BC92 lea.l $bcea(pc),a0 */
    r->a[0] = a0;
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)(rd16(m, a5 - 0x7FFEu) >> 4); /* 0x00BC96-0x00BC9C */
    {
        uint32_t q = d0 / 6u, rem = d0 % 6u;           /* 0x00BC9E divu.w #$6,d0 */

        if (q <= 0xFFFFu)                              /* overflow: D0 unchanged */
            d0 = (q << 16) | rem;                      /* 0x00BCA2 swap */
    }
    r->d[0] = d0;
    d1 = 7u;                                           /* 0x00BCA4 moveq #$7,d1 (sets the whole long) */
    r->d[1] = 7u;
    do {
        wr8(m, a6 + 0x0Eu, rd8(m, a0 + ((uint16_t)d0 & 0xFFu))); /* 0x00BCA6 move.b (a0,d0.w),$e(a6) */
        a6 += 0x20u;                                   /* 0x00BCAC lea.l $20(a6),a6 */
        d0 += 1u;                                      /* 0x00BCB0 addq.l #$1,d0 */
        d1 = (uint16_t)(d1 - 1u);                      /* 0x00BCB2 dbra d1,$bca6 */
    } while (d1 != 0xFFFFu);
    r->a[6] = a6;
    r->d[0] = d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

    d0 = (rd32(m, a5 - 0x8000u) >> 2) & 0x07u;         /* 0x00BCB6 bfextu -$8000(a5){27:3},d0 */
    r->d[0] = d0;
    d1 = (uint16_t)(d0 ^ 4u);                          /* 0x00BCBC move.w d0,d1 ; 0x00BCBE bchg.b #$2,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    wr16(m, a6 + 0x04u, rd16(m, 0x0000BD78u + (uint32_t)d0 * 2u));     /* 0x00BCC2 */
    wr16(m, a6 + 0x24u, rd16(m, 0x0000BD78u + (uint32_t)d1 * 2u));     /* 0x00BCCA */
}                                                      /* 0x00BCD2 rts */

int Bb_00BBB8(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                     /* 0x00BBB8 addq.l #$2,a7 */
    push_long(m, r, 0x0000BBBEu);                      /* 0x00BBBA bsr.w $bc8e */
    h_0BC8E(m, r);
    r->a[7] += 4u;                                     /* 0x00BCD2 rts of 0x00BC8E */
    /* 0x00BBBE subq.w #$1,d7: the capture's post state is taken here. */
    r->pc = 0x0000BBBEu;
    return 0;
}
