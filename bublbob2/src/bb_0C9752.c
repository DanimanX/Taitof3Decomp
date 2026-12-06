/* ROM 0x0C9752: mark active boss/special slots at A5-0x43B8 when within 0x14 pixels of any player at A5-0x36B8.
 * Stack: the entry movem.l d0-d7/a0-a4/a6,-(a7) save is written too. */
#include "bb_auto.h"

int Bb_0C9752(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = a5 - 0x43B8u;                /* 0x0C9756 */
    uint16_t d0 = 3u;                          /* 0x0C975A */

    push_movem(m, r, 0x5FFFu);                 /* 0x0C9752 movem.l d0-d7/a0-a4/a6,-(a7) */
    do {
        if (rd8(m, a0) & 0x80u) {              /* 0x0C975C-0x0C9760 */
            uint32_t a1 = a5 - 0x36B8u;        /* 0x0C9762 */
            uint16_t d1 = 3u;                  /* 0x0C9766 */

            do {
                uint16_t d2 = (uint16_t)(rd16(m, a1 + 6u) - rd16(m, a0 + 6u)); /* 0x0C9768-0x0C976C */
                uint16_t d3;

                if (d2 & 0x8000u)              /* 0x0C9770 bpl */
                    d2 = (uint16_t)-d2;        /* 0x0C9772 */
                d3 = (uint16_t)(rd16(m, a1 + 0x0Au) - rd16(m, a0 + 0x0Au)); /* 0x0C9774-0x0C9778 */
                if (d3 & 0x8000u)              /* 0x0C977C bpl */
                    d3 = (uint16_t)-d3;        /* 0x0C977E */
                if (d2 <= 0x14u && d3 <= 0x14u) { /* 0x0C9780-0x0C978A bhi */
                    wr8(m, a0 + 0x30u, 1u);    /* 0x0C978C */
                    wr8(m, a0 + 0x31u, 1u);    /* 0x0C9792 */
                    wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x80u)); /* 0x0C9798 */
                }
                a1 += 0x80u;                   /* 0x0C979E */
                d1 = (uint16_t)(d1 - 1u);      /* 0x0C97A2 */
            } while (d1 != 0xFFFFu);
        }
        a0 += 0x40u;                           /* 0x0C97A6 */
        d0 = (uint16_t)(d0 - 1u);              /* 0x0C97AA */
    } while (d0 != 0xFFFFu);

    r->a[7] = sp + 4u;                         /* 0x0C97AE-0x0C97B2 movem.l (a7)+ ; rts */
    return 0;
}
