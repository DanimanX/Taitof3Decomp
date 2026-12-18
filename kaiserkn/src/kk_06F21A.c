/* ROM 0x06F21A: find insertion rank D1.w (1..10, or 0xFFFF) and slot A0 for signed score D0 in 10-entry table at A5+0x6AAC. */
#include "kk_auto.h"

int Kk_06F21A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] + 0x6AACu;                               /* 0x06F21A lea.l $6aac(a5),a0 */
    uint16_t d1w = 9u;                                             /* 0x06F21E move.w #$9,d1 */
    int32_t score = (int32_t)r->d[0];

    for (;;) {
        if (score > (int32_t)rd32(m, a0 + 4u)) {                   /* 0x06F222..0x06F226 cmp.l $4(a0),d0 ; bgt.b $6f230 */
            uint16_t d2w = d1w;                                    /* 0x06F230 move.w d1,d2 */
            r->d[2] = set_word(r->d[2], d2w);
            d1w = (uint16_t)(0x000Au - d2w);                       /* 0x06F232..0x06F236 move.w #$a,d1 ; sub.w d2,d1 */
            break;                                                 /* 0x06F238 bra.w $6f22e */
        }
        a0 += 8u;                                                  /* 0x06F228 addq.w #$8,a0 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x06F22A dbra d1,$6f222 */
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x06F22E rts */
    return 0;
}
