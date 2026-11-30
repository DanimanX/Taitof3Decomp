/* ROM 0x0F4C1C: serialise the 16-bit argument at SP+4 onto the sound latch
 * 0x4A0013 through the shadow byte at A5-0x722C, 10 bits LSB first, each as
 * bit0 = data then a bit1 clock low/high. Same code as elvactr 0x000402. */
#include "bb_auto.h"

int Bb_0F4C1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x722Cu;            /* 0x0F4C1C lea -$722c(a5),a0 */
    uint32_t a1 = 0x004A0013u;                  /* 0x0F4C20 */
    uint16_t w = rd16(m, r->a[7] + 4u);         /* 0x0F4C26 move.w 4(a7),d0 */
    int i;

    for (i = 0; i < 10; i++) {                  /* 0x0F4C2A moveq #9,d1 ; 0x0F4C4A dbra */
        int c = (w & 1u) != 0u;

        w = (uint16_t)(w >> 1);                 /* 0x0F4C2C lsr.w #1,d0 */
        if (c)
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x01u)); /* 0x0F4C38 bset #0 */
        else
            wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x01u)); /* 0x0F4C30 bclr #0 */
        wr8(m, a1, rd8(m, a0));                 /* move.b (a0),(a1) */
        wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x02u)); /* 0x0F4C3E bclr #1 */
        wr8(m, a1, rd8(m, a0));                 /* 0x0F4C42 */
        wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x02u)); /* 0x0F4C44 bset #1 */
        wr8(m, a1, rd8(m, a0));                 /* 0x0F4C48 */
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    r->d[1] = 0x0000FFFFu;                      /* moveq #9 then dbra to -1 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x0F4C4E rts */
    return 0;
}
