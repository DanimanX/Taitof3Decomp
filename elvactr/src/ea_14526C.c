/* ROM 0x14526C: one column of the "fade-in text" step — it starts a colour
 * interpolator through 0x000E0E (0x1453B0 = the zero endpoint table, 0x13072 =
 * the bright one) and then stamps one character of the string at A0 into the
 * fixed text plane:
 *
 *   14526C  push D2 ; push #$13072 ; push #$1453B0 ; jsr $E0E
 *   145280  lea $14(A7),A7            (drops the two pushes, the callee's
 *                                      return address and the caller's word)
 *   145284  D0 = (A7)+                (the caller's word = column index)
 *   145286  lsl.w #8,D1 ; lsl.w #1,D1  (D1 = attribute << 9)
 *   14528A  D1.b = (A0,D0.w)          (the character from the ROM string)
 *   14528E  word[$61C50E+D0.w*2] = D1
 *   145296  A4+0x16 += 1 ; cmpi #$16   (column counter, 22 per row)
 *   1452A0  bcs -> rts                 else fall through:
 *   1452A4  A4+0xC += 1 ; A4+0x10 = 0xB4
 *
 * The routine pushes only two of the four arguments 0x000E0E reads (its own
 * return address stands in for the shift and the caller's first long for the
 * count), so its A7 ends 14 bytes above the entry SP. The capture therefore
 * stops at the rts (0x1452AE) instead of returning through the injected frame,
 * and this translation leaves A7 at that point: entry SP + 10. */
#include "ea_auto.h"

int Ea_14526C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint16_t d0, w;

    push_long(m, r, r->d[2]);                    /* 0x14526C move.l d2,-(a7) */
    push_long(m, r, 0x00013072u);                /* 0x14526E */
    push_long(m, r, 0x001453B0u);                /* 0x145274 */
    push_long(m, r, 0x00145280u);                /* 0x14527A jsr $E0E */
    Ea_000E0E(m, r);

    r->a[7] = sp + 8u;                           /* 0x145280 lea $14(a7),a7 */
    d0 = rd16(m, r->a[7]);                       /* 0x145284 move.w (a7)+,d0 */
    r->a[7] = sp + 10u;

    d1 = ((d1 & 0xFFFFu) << 8) & 0xFFFFu;        /* 0x145286 lsl.w #8,d1 */
    d1 = (d1 << 1) & 0xFFFFu;                    /* 0x145288 lsl.w #1,d1 */
    d1 = (d1 & 0xFFFFFF00u) |
         (uint32_t)rd8(m, a0 + (uint32_t)(int32_t)(int16_t)d0);   /* 0x14528A */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

    wr16(m, 0x61C50Eu + (uint32_t)((int32_t)(int16_t)d0 * 2),   /* 0x14528E */
         (uint16_t)d1);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)d0;

    w = rd16(m, a4 + 0x0016u);                   /* 0x145296 addq.w #1 */
    w = (uint16_t)(w + 1u);
    wr16(m, a4 + 0x0016u, w);

    if (w < 0x0016u)                             /* 0x14529A cmpi.w #$16 ; bcs */
        return 0;                                /* 0x1452AE rts */

    w = rd16(m, a4 + 0x000Cu);                   /* 0x1452A4 addq.w #1,$c(a4) */
    wr16(m, a4 + 0x000Cu, (uint16_t)(w + 1u));
    wr16(m, a4 + 0x0010u, 0x00B4u);              /* 0x1452A8 */
    return 0;
}
