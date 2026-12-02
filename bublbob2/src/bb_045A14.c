/* ROM 0x045A14: initialize the sprite at A5-0x71B8 and set its blink bit. */
#include "bb_auto.h"

int Bb_045A14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sprite = a5 - 0x71B8u;
    r->a[6] = sprite;                                      /* 0x045A14 */
    wr8(m, sprite, 0x80u);                                 /* 0x045A18 */
    wr16(m, sprite + 6u, 0xA0u);                          /* 0x045A1C */
    wr16(m, sprite + 0xAu, 0xA0u);                        /* 0x045A22 */
    wr16(m, sprite + 4u, 0x1141u);                        /* 0x045A28 */
    wr8(m, sprite + 0xEu, 0x24u);                         /* 0x045A2E */
    wr16(m, sprite + 0x10u, 0u);                          /* 0x045A34 */
    wr16(m, sprite + 0x12u, 0xF400u);                     /* 0x045A3A */
    if (rd8(m, a5 - 0x326Bu) == 3u &&                     /* 0x045A40-0x045A46 */
        (rd8(m, a5 - 0x7FFDu) & 0x20u))                  /* 0x045A48-0x045A4E */
        wr8(m, sprite, rd8(m, sprite) | 4u);              /* 0x045A50 */
    r->a[7] += 4u;                                        /* 0x045A54 */
    return 0;
}
