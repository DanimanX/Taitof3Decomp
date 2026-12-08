/* ROM 0x02D684: append one 20-byte sprite record (type word, D4, D3, X, Y,
 * D5, object pointer, script 0x326E4) to the ring buffer whose write pointer
 * lives at 0x407576; X/Y are the camera-relative world position (D0/D1 minus
 * the scroll base 0x405698, then >>8). When the pointer would pass 0x407F7C
 * it returns an invalid record (D0=D1=0x7ff, D2=0xffff) instead. */
#include "gl_auto.h"

int Gl_02D684(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, 0x407576u);              /* 0x02D684 movea.l -$a8a(a5),a1 */
    uint16_t cnt;

    if (a1 >= 0x407F7Cu) {                         /* 0x02D688 cmpa.l #$407f7c,a1 */
        /* 0x02D6B6 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    cnt = (uint16_t)(rd16(m, 0x40757Au) + 1u);     /* 0x02D690 addq.w #1,-$a86(a5) */
    wr16(m, 0x40757Au, cnt);

    r->d[0] = r->d[0] - rd32(m, 0x405698u);        /* 0x02D694 sub.l -$2968(a5),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);   /* 0x02D698 asr.l #8,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);   /* 0x02D69A asr.l #8,d1 */

    wr16(m, a1, 0u);                               /* 0x02D69C clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[4]);                /* 0x02D69E move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x02D6A0 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                /* 0x02D6A2 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                /* 0x02D6A4 move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x02D6A6 move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x02D6A8 move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x000326E4u);                      /* 0x02D6AA move.l #$326e4,(a1)+ */
    a1 += 4u;

    wr32(m, 0x407576u, a1);                        /* 0x02D6B0 move.l a1,-$a8a(a5) */
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x02D6B4 rts */
    return 0;
}
