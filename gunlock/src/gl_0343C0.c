/* ROM 0x0343C0: emits a backwards-built 8-byte-per-slot display-list block: 17 command
 * words (constants 0x7600/0x7E00/0xCE00 interleaved with words pulled from the record at
 * A4) followed by the tail (D1 long, D4 word, word at A4), leaving A0/A4 rewound. */
#include "gl_auto.h"

int Gl_0343C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];

    a4 -= 6u;                                        /* 0x0343C0 subq.l #$6,a4 */

    a0 -= 8u;                                        /* 0x0343C2 subq.l #$8,a0 */
    wr16(m, a0, 0x7600u);                            /* 0x0343C4 move.w #$7600,(a0) */

    a0 -= 8u;                                        /* 0x0343C8 */
    wr16(m, a0, rd16(m, a4)); a4 += 2u;              /* 0x0343CA move.w (a4)+,(a0) */

    a0 -= 8u;                                        /* 0x0343CC */
    wr16(m, a0, 0x7E00u);                            /* 0x0343CE move.w #$7e00,(a0) */

    a0 -= 8u;                                        /* 0x0343D2 */
    wr16(m, a0, rd16(m, a4)); a4 += 2u;              /* 0x0343D4 move.w (a4)+,(a0) */

    a0 -= 8u;                                        /* 0x0343D6 */
    wr16(m, a0, 0xCE00u);                            /* 0x0343D8 move.w #$ce00,(a0) */

    a0 -= 8u;                                        /* 0x0343DC */
    wr16(m, a0, rd16(m, a4)); a4 += 2u;              /* 0x0343DE move.w (a4)+,(a0) */

    a4 -= 12u;                                       /* 0x0343E0 lea.l -$c(a4),a4 */

    a0 -= 8u;                                        /* 0x0343E4 */
    wr16(m, a0, 0x7E00u);                            /* 0x0343E6 move.w #$7e00,(a0) */

    a0 -= 8u;                                        /* 0x0343EA */
    wr16(m, a0, rd16(m, a4)); a4 += 2u;              /* 0x0343EC move.w (a4)+,(a0) */

    a0 -= 8u;                                        /* 0x0343EE */
    wr16(m, a0, 0x7E00u);                            /* 0x0343F0 move.w #$7e00,(a0) */

    a0 -= 8u;                                        /* 0x0343F4 */
    wr16(m, a0, rd16(m, a4)); a4 += 2u;              /* 0x0343F6 move.w (a4)+,(a0) */

    a0 -= 8u;                                        /* 0x0343F8 */
    wr16(m, a0, 0xCE00u);                            /* 0x0343FA move.w #$ce00,(a0) */

    a0 -= 8u;                                        /* 0x0343FE */
    wr16(m, a0, rd16(m, a4)); a4 += 2u;              /* 0x034400 move.w (a4)+,(a0) */

    a4 -= 12u;                                       /* 0x034402 lea.l -$c(a4),a4 */

    a0 -= 8u;                                        /* 0x034406 */
    wr16(m, a0, 0x7E00u);                            /* 0x034408 move.w #$7e00,(a0) */

    a0 -= 8u;                                        /* 0x03440C */
    wr16(m, a0, rd16(m, a4)); a4 += 2u;              /* 0x03440E move.w (a4)+,(a0) */

    a0 -= 8u;                                        /* 0x034410 */
    wr16(m, a0, 0x7E00u);                            /* 0x034412 move.w #$7e00,(a0) */

    a0 -= 8u;                                        /* 0x034416 */
    wr16(m, a0, rd16(m, a4)); a4 += 2u;              /* 0x034418 move.w (a4)+,(a0) */

    a0 -= 8u;                                        /* 0x03441A subq.l #$8,a0 */
    d5 = (d5 & 0xFFFFu) | 0x0A00u;                   /* 0x03441C ori.w #$a00,d5 (low word only) */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    wr16(m, a0, (uint16_t)d5);                       /* 0x034420 move.w d5,(a0) */

    a0 -= 4u;                                        /* 0x034422 */
    wr32(m, a0, d1);                                 /* 0x034422 move.l d1,-(a0) */

    a0 -= 2u;                                        /* 0x034424 */
    wr16(m, a0, (uint16_t)d4);                       /* 0x034424 move.w d4,-(a0) */

    a0 -= 2u;                                        /* 0x034426 */
    wr16(m, a0, rd16(m, a4));                        /* 0x034426 move.w (a4),-(a0) */

    r->a[0] = a0;                                    /* 0x0060B280 for the captured frame */
    r->a[4] = a4;                                    /* 0x000CAEE0 for the captured frame */
    r->a[7] = r->a[7] + 4u;                          /* 0x034428 rts pops the return address */
    return 0;
}
