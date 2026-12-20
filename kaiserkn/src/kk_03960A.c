/* ROM 0x03960A: projectile-watch loop; if either projectile slot has bit 7 at +1 set, set A2+0x58=1 when (A2+1)&3 != 0, call Kk_02A770, and yield via 0x02A8A2 -> 0x000A86; else exit to 0x038EBA. */
#include "kk_auto.h"

int Kk_03960A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    if ((rd16(m, rd32(m, a3 + 0x2Cu) + 1u) & 0x8000u) == 0u &&     /* 0x03960A..0x039612 tst.w ([$2c, a3], $1) ; bmi.b $39620 */
        (rd16(m, rd32(m, a3 + 0x30u) + 1u) & 0x8000u) == 0u) {     /* 0x039614..0x03961C tst.w ([$30, a3], $1) ; bpl.w $38eba */
        r->pc = 0x00038EBAu;                                       /* exits to 0x038EBA (stack untouched) */
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 1u);           /* 0x039620 move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[0] & 0x03u);         /* 0x039624 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) {                                  /* 0x039628 beq.b $39630 */
        wr16(m, a2 + 0x58u, 1u);                                   /* 0x03962A move.w #$1, $58(a2) */
    }

    push_long(m, r, 0x00039636u);                                  /* 0x039630 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0003963Cu);                                  /* 0x039636 jsr $2a8a2.l */
    /* 0x02A8A2 move.w #$1, -(a7) ; 0x02A8A6 jsr $a86.w (frame yield) */
    push_word(m, r, 1u);
    push_long(m, r, 0x0002A8AAu);
    r->pc = 0x000A86u;
    return 0;
}
