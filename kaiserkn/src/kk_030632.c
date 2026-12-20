/* ROM 0x030632: projectile-watch loop; if either projectile slot has bit 7 at +1 set, clear A2+0x58 when (A2+1)&3 != 0, call Kk_02A770, and yield via 0x02A8A2 -> 0x000A86; else exit to 0x02FDDE. */
#include "kk_auto.h"

int Kk_030632(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    if ((rd16(m, rd32(m, a3 + 0x2Cu) + 1u) & 0x8000u) == 0u &&     /* 0x030632..0x03063A tst.w ([$2c, a3], $1) ; bmi.b $30648 */
        (rd16(m, rd32(m, a3 + 0x30u) + 1u) & 0x8000u) == 0u) {     /* 0x03063C..0x030644 tst.w ([$30, a3], $1) ; bpl.w $2fdde */
        r->pc = 0x0002FDDEu;                                       /* exits to 0x02FDDE (stack untouched) */
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 1u);           /* 0x030648 move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[0] & 0x03u);         /* 0x03064C andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) {                                  /* 0x030650 beq.b $30656 */
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x030652 clr.w $58(a2) */
    }

    push_long(m, r, 0x0003065Cu);                                  /* 0x030656 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00030662u);                                  /* 0x03065C jsr $2a8a2.l */
    /* 0x02A8A2 move.w #$1, -(a7) ; 0x02A8A6 jsr $a86.w (frame yield) */
    push_word(m, r, 1u);
    push_long(m, r, 0x0002A8AAu);
    r->pc = 0x000A86u;
    return 0;
}
