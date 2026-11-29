/* ROM 0x143522: clear the 16 slot records spaced 0x0A apart that start at
 * A4+0x60, after OR-ing the "dirty" bits into D4/D0:
 *
 *   143522..143566  ori.b #$8e/$a/$26/$32/$e2/$fe/$8e/$a6/$c2,D4 and
 *                   ori.b #$8/$0,D0  (D4.b |= 0xFE, D0.b |= 0x0C)
 *   14356A  A0 = A4+0x60 ; D0.w = 0x0F
 *   143572  (A0) = 0 ; A0 += 0x0A ; dbra D0 -> 16 words cleared
 *   14357E  rts
 */
#include "ea_auto.h"

int Ea_143522(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d4 = r->d[4];
    uint32_t a0;

    /* 0x143522..0x143568: byte ORs, each one touches only the low byte. */
    d4 = (d4 & 0xFFFFFF00u) | (uint8_t)(d4 | 0x8Eu);  /* 0x143522 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 | 0x08u);  /* 0x143526 */
    d4 = (d4 & 0xFFFFFF00u) | (uint8_t)(d4 | 0x0Au);  /* 0x14352A */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 | 0x00u);  /* 0x14352E */
    d4 = (d4 & 0xFFFFFF00u) | (uint8_t)(d4 | 0x26u);  /* 0x143532 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 | 0x00u);  /* 0x143536 */
    d4 = (d4 & 0xFFFFFF00u) | (uint8_t)(d4 | 0x32u);  /* 0x14353A */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 | 0x08u);  /* 0x14353E */
    d4 = (d4 & 0xFFFFFF00u) | (uint8_t)(d4 | 0xE2u);  /* 0x143542 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 | 0x00u);  /* 0x143546 */
    d4 = (d4 & 0xFFFFFF00u) | (uint8_t)(d4 | 0xFEu);  /* 0x14354A */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 | 0x00u);  /* 0x14354E */
    d4 = (d4 & 0xFFFFFF00u) | (uint8_t)(d4 | 0x8Eu);  /* 0x143552 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 | 0x08u);  /* 0x143556 */
    d4 = (d4 & 0xFFFFFF00u) | (uint8_t)(d4 | 0xA6u);  /* 0x14355A */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 | 0x00u);  /* 0x14355E */
    d4 = (d4 & 0xFFFFFF00u) | (uint8_t)(d4 | 0xC2u);  /* 0x143562 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 | 0x00u);  /* 0x143566 */

    a0 = a4 + 0x0060u;                          /* 0x14356A lea $60(a4),A0 */
    d0 = (d0 & 0xFFFF0000u) | 0x000Fu;          /* 0x14356E move.w #$f,D0 */
    do {
        wr16(m, a0, 0u);                        /* 0x143572 move.w #0,(a0) */
        a0 += 0x0Au;                            /* 0x143576 lea $a(a0),a0 */
        d0 = (d0 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d0 - 1u);     /* 0x14357A dbra D0 */
    } while ((uint16_t)d0 != 0xFFFFu);

    r->d[0] = d0;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x14357E rts */
    return 0;
}
