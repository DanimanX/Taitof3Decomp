/* ROM 0x042EB2: advance A6-0x10/-0x0E animation counter and draw character select sprite via Kk_003E3C. */
#include "kk_auto.h"

int Kk_042EB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d5w, d0w, d2w, d3w;
    uint32_t ptr;

    wr16(m, a6 - 0x10u, (uint16_t)(rd16(m, a6 - 0x10u) + 1u));    /* 0x042EB2 addq.w #$1, -$10(a6) */
    d5w = (uint16_t)(rd16(m, a6 - 0x0Eu) + rd16(m, a6 - 0x10u));   /* 0x042EB6..0x042EBA move.w -$e(a6), d5 ; add.w -$10(a6), d5 */
    wr16(m, a6 - 0x0Eu, d5w);                                      /* 0x042EBE move.w d5, -$e(a6) */
    d5w = (uint16_t)((int16_t)d5w >> 2);                           /* 0x042EC2 asr.w #$2, d5 */

    d0w = rd16(m, a6 - 0x04u);                                     /* 0x042EC4 move.w -$4(a6), d0 */
    ptr = rd32(m, 0x0003F1ACu + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x042EC8 move.w ([$3f1ac, pc, d0.w*4], $6), d0 */
    d0w = rd16(m, ptr + 6u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[4] = 0x0000C000u;                                         /* 0x042ED0..0x042ED2 moveq #$0, d4 ; move.w #$c000, d4 */

    if (rd16(m, a6 - 0x20u) == 0u) {                               /* 0x042ED6..0x042EDA tst.w -$20(a6) ; bne.b $42ef2 */
        d2w = (uint16_t)(0x0101u + d5w);                           /* 0x042EDC..0x042EE4 move.w #$101, d2 ; move.w #$41, d3 ; add.w d5, d2 */
        d5w = (uint16_t)((int16_t)d5w >> 1);                       /* 0x042EE6 asr.w #$1, d5 */
        d3w = (uint16_t)(0x0041u - d5w);                           /* 0x042EE8 sub.w d5, d3 */
        d5w = 0x0320u;                                             /* 0x042EEA move.w #$320, d5 */
    } else {
        d2w = (uint16_t)(0x003Fu - d5w);                           /* 0x042EF2..0x042EFA move.w #$3f, d2 ; move.w #$41, d3 ; sub.w d5, d2 */
        d5w = (uint16_t)((int16_t)d5w >> 1);                       /* 0x042EFC asr.w #$1, d5 */
        d3w = (uint16_t)(0x0041u - d5w);                           /* 0x042EFE sub.w d5, d3 */
        d5w = 0x0322u;                                             /* 0x042F00 move.w #$322, d5 */
    }

    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[5] = set_word(r->d[5], d5w);
    return Kk_003E3C(m, r);                                        /* 0x042EEE / 0x042F04 jmp $3e3c.w */
}
