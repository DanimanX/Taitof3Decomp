/* ROM 0x00B1AC: add round bonus to D7, copy HUD score descriptor to A5+0x30E4, format via 0x00B496 and queue via 0x000C3E. */
#include "kk_auto.h"

int Kk_00B1AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = 0x0000B198u;                      /* 0x00B1B6 lea.l $b198(pc), a1 */
    uint32_t a0 = a5 + 0x30E4u;                     /* 0x00B1BA lea.l $30e4(a5), a0 */
    uint32_t d0 = (uint32_t)rd16(m, a5 + 0x13AAu) * 0x01F4u; /* 0x00B1AC..0x00B1B0 move.w $13aa(a5), d0 ; mulu.w #$1f4, d0 */
    uint16_t d1 = 9u;                               /* 0x00B1BE moveq #$9, d1 */

    r->d[7] += d0;                                  /* 0x00B1B4 add.l d0, d7 */
    do {
        wr16(m, a0, rd16(m, a1));                   /* 0x00B1C0 move.w (a1)+, (a0)+ */
        a1 += 2u;
        a0 += 2u;
        d1 = (uint16_t)(d1 - 1u);                   /* 0x00B1C2 dbra d1, $b1c0 */
    } while (d1 != 0xFFFFu);

    r->d[0] = d0;
    r->d[1] = 0x0000FFFFu;
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x0000B1CAu);                   /* 0x00B1C6 jsr $b496(pc) */
    if (Kk_00B496(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x004130E4u);                   /* 0x00B1CA move.l #$4130e4, -(a7) */
    push_word(m, r, 0x005Eu);                       /* 0x00B1D0 move.w #$5e, -(a7) */
    push_long(m, r, 0x0000B1D8u);                   /* 0x00B1D4 jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                  /* 0x00B1D8 addq.l #$6, a7 */
    r->a[7] += 4u;                                  /* 0x00B1DA rts */
    return 0;
}
