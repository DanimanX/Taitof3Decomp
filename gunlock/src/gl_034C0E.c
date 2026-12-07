/* ROM 0x034C0E: emit a 128-byte command/display block downwards from A0 - a fixed
 * pattern of 16-bit tags (0x7700 / 0xCF00 / 0x7F00) interleaved with words taken
 * from the table at A4, terminated by (D5|0x0B00), D1, D4 and the last A4 word. */
#include "gl_auto.h"

int Gl_034C0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];

    a0 -= 8u;                                   /* 0x034C0E subq.l #$8,a0 */
    wr16(m, a0, 0x7700u);                       /* 0x034C10 move.w #$7700,(a0) */

    a0 -= 8u;                                   /* 0x034C14 */
    wr16(m, a0, rd16(m, a4)); a4 += 2u;         /* 0x034C16 move.w (a4)+,(a0) */

    a0 -= 8u;                                   /* 0x034C18 */
    wr16(m, a0, 0xCF00u);                       /* 0x034C1A move.w #$CF00,(a0) */

    a0 -= 8u;                                   /* 0x034C1E */
    wr16(m, a0, rd16(m, a4)); a4 += 2u;         /* 0x034C20 move.w (a4)+,(a0) */

    a0 -= 8u;                                   /* 0x034C22 */
    wr16(m, a0, 0x7F00u);                       /* 0x034C24 move.w #$7F00,(a0) */

    a0 -= 8u;                                   /* 0x034C28 */
    wr16(m, a0, rd16(m, a4)); a4 += 2u;         /* 0x034C2A move.w (a4)+,(a0) */

    a0 -= 8u;                                   /* 0x034C2C */
    wr16(m, a0, 0xCF00u);                       /* 0x034C2E move.w #$CF00,(a0) */

    a0 -= 8u;                                   /* 0x034C32 */
    wr16(m, a0, rd16(m, a4)); a4 += 2u;         /* 0x034C34 move.w (a4)+,(a0) */

    a0 -= 8u;                                   /* 0x034C36 */
    wr16(m, a0, 0x7F00u);                       /* 0x034C38 move.w #$7F00,(a0) */

    a0 -= 8u;                                   /* 0x034C3C */
    wr16(m, a0, rd16(m, a4)); a4 += 2u;         /* 0x034C3E move.w (a4)+,(a0) */

    a0 -= 8u;                                   /* 0x034C40 */
    wr16(m, a0, 0xCF00u);                       /* 0x034C42 move.w #$CF00,(a0) */

    a0 -= 8u;                                   /* 0x034C46 */
    wr16(m, a0, rd16(m, a4)); a4 += 2u;         /* 0x034C48 move.w (a4)+,(a0) */

    a0 -= 8u;                                   /* 0x034C4A */
    wr16(m, a0, 0x7F00u);                       /* 0x034C4C move.w #$7F00,(a0) */

    a0 -= 8u;                                   /* 0x034C50 */
    wr16(m, a0, rd16(m, a4)); a4 += 2u;         /* 0x034C52 move.w (a4)+,(a0) */

    a0 -= 8u;                                   /* 0x034C54 */
    d5 = (d5 & 0xFFFFu) | 0x0B00u;              /* 0x034C56 ori.w #$B00,d5 */
    wr16(m, a0, (uint16_t)d5);                  /* 0x034C5A move.w d5,(a0) */

    a0 -= 4u;                                   /* 0x034C5C */
    wr32(m, a0, d1);                            /* 0x034C5C move.l d1,-(a0) */

    a0 -= 2u;                                   /* 0x034C5E */
    wr16(m, a0, (uint16_t)d4);                  /* 0x034C5E move.w d4,-(a0) */

    a0 -= 2u;                                   /* 0x034C60 */
    wr16(m, a0, rd16(m, a4));                   /* 0x034C60 move.w (a4),-(a0) */

    r->a[0] = a0;                               /* 0x034C62 rts */
    r->a[4] = a4;
    r->d[5] = d5;
    r->a[7] = r->a[7] + 4u;                     /* rts pops the return address */
    return 0;
}
