/* ROM 0x0101BE: boot self-test of the sprite (object) RAM at 0x600000
 * (0x10000 bytes, 0x8000 words). It only loads the four parameters and
 * tail-jumps into the shared word test at 0x0102C2:
 *
 *   0101BE  lea.l $600000.l,a0        window 0x600000..0x60FFFF
 *   0101C4  lea.l $10341(pc),a1       "OBJECT RAM ERROR" (0x10341)
 *   0101C8  move.l #$10000,d0          byte count, walked down by 2
 *   0101CE  lea.l $101d8(pc),a6       next self-test in the boot chain
 *   0101D2  jmp $102c2(pc)            the shared word test
 *
 * 0x0102C2 stores 0xFFFF, 0xAAAA, 0x5555 and 0x0000 into each word (0x5555
 * subtracted per pass, DBRA D3 = four passes), reads every value back and
 * hangs at 0x01032A on a mismatch, writing the watchdog 0x4A0000 before each
 * store. Every word therefore ends up 0. The test ends with jmp (a6), so this
 * routine never returns: it leaves A6 = 0x0101D8 for the next test, D0 = 0,
 * D3.w = 0xFFFF, D1.w = 0x0000-0x5555 = 0xAAAB and A0 past the window
 * (0x610000). D1's and D2's high words keep their entry value (move.w
 * writes the low word only) and D2's low word ends 0. Verified bit-exact
 * against a MAME injection capture (elvactr/work/recipes/0101BE.env). */
#include "ea_auto.h"

int Ea_0101BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = 0x00010000u;                      /* 0x0101C8 move.l #$10000,d0 */
    uint32_t d1 = r->d[1];                          /* 0x0102C4 move.w #$ffff,d1 (low word only) */
    uint32_t d2 = r->d[2];                          /* 0x0102D2 move.w (a0),d2 */
    uint32_t d3 = 3u;                               /* 0x0102C2 moveq #3,d3 */
    uint32_t a0 = 0x00600000u;                      /* 0x0101BE lea.l $600000.l,a0 */
    uint32_t a1 = 0x00010341u;                      /* 0x0101C4 lea.l $10341(pc),a1 */
    uint32_t a6 = 0x000101D8u;                      /* 0x0101CE lea.l $101d8(pc),a6 */

    /* 0x0101D2 jmp $102c2(pc) */

    for (;;) {                                      /* 0x0102C2 moveq #3,d3 ; move.w #$ffff,d1 */
        d3 = 3u;
        d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;
        for (;;) {                                  /* 0x0102C8 watchdog + store/verify */
            wr8(m, 0x004A0000u, 0x00u);             /* 0x0102C8 move.b #$0,$4a0000.l */
            wr16(m, a0, (uint16_t)d1);              /* 0x0102D0 move.w d1,(a0) */
            d2 = (d2 & 0xFFFF0000u) | rd16(m, a0);  /* 0x0102D2 move.w (a0),d2 */
            if ((uint16_t)d2 != (uint16_t)d1)       /* 0x0102D4 cmp.w d1,d2 ; 0x0102D6 beq */
                return -1;                          /* a mismatch hangs at 0x01032A */
            d1 = (d1 & 0xFFFF0000u) |
                 (uint16_t)((uint16_t)d1 - 0x5555u);/* 0x0102E4 subi.w #$5555,d1 */
            d3 = (d3 & 0xFFFF0000u) |
                 (uint16_t)((uint16_t)d3 - 1u);     /* 0x0102E8 dbra d3,$102c8 */
            if ((uint16_t)d3 != 0xFFFFu)
                continue;
            break;
        }
        a0 += 2u;                                   /* 0x0102EC addq.l #2,a0 */
        d0 -= 2u;                                   /* 0x0102EE subq.l #2,d0 */
        if (d0 == 0u)                               /* 0x0102F0 bne.b $102c2 */
            break;
    }

    /* 0x0102F2 jmp (a6): the boot chain continues at 0x0101D8 (no rts, SP unchanged) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[6] = a6;
    return 0;
}
