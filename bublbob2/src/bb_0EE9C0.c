/* ROM 0x0EE9C0: clear one character-RAM row. Bb_0EE84E positions the cursor
 * from (A6+0xE)+A5[-0x78A4] / (A6+0xC)+A5[-0x78A2]; then words are cleared at
 * the cursor until one is 0 (empty) or 0x20 (end marker of the text row).
 * Fixed: move.l d1,-(a7) was written at SP-4 but SP was not decremented, so
 * the bsr return address overwrote the save (D1 at SP-4, return at SP-8). */
#include "bb_auto.h"

#define LO(x) ((uint16_t)(x))

int Bb_0EE9C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_d1 = r->d[1];                              /* 0x0EE9C0 move.l d1,-(a7) */
    uint32_t a0, d0, d1;
    uint32_t sa = r->a[5];

    r->a[7] -= 4u;                                         /* 0x0EE9C0 move.l d1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d1);

    d0 = r->d[0]; d1 = r->d[1]; a0 = r->a[0];
    d0 = set_word(d0, (uint16_t)rd16(m, r->a[6] + 0x0Eu)); /* 0x0EE9C2 move.w $e(a6),d0 */
    d1 = set_word(d1, (uint16_t)rd16(m, r->a[6] + 0x0Cu)); /* 0x0EE9C6 move.w $c(a6),d1 */
    d0 = set_word(d0, (uint16_t)(LO(d0) + rd16(m, sa - 0x78A4u))); /* 0x0EE9CA add.w */
    d1 = set_word(d1, (uint16_t)(LO(d1) + rd16(m, sa - 0x78A2u))); /* 0x0EE9CE add.w */

    r->d[0] = d0; r->d[1] = d1;                            /* the bsr reads D0/D1 */
    push_long(m, r, 0x0EE9D6u);                            /* 0x0EE9D2 bsr $ee84e */
    Bb_0EE84E(m, r);
    d0 = r->d[0]; d1 = r->d[1];
    a0 = r->a[0];

    for (;;) {
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, a0);   /* 0x0EE9D6 move.w (a0),d0 */
        if ((d0 & 0xFFu) == 0u)                            /* 0x0EE9D8 tst.b ; beq */
            break;
        if ((d0 & 0xFFu) == 0x20u)                         /* 0x0EE9DC cmpi.b #$20 */
            break;
        wr16(m, a0, 0u);                                   /* 0x0EE9E2 clr.w (a0)+ */
        a0 += 2u;
    }

    r->d[0] = d0;
    r->d[1] = rd32(m, r->a[7] + 0u);                       /* 0x0EE9E6 move.l (a7)+,d1 */
    r->a[7] += 4u;
    r->a[0] = a0;
    r->a[7] += 4u;                                         /* 0x0EE9E8 rts */
    return 0;
}
