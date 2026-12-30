/* ROM 0x000DCE: copy 32-byte header/config block from ROM 0x313A8 to 0x4079E8 and apply ROM region/header fields. */
#include "pb_auto.h"

int Pb_000DCE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a2 = 0x004079E8u;                      /* 0x000DD0 movea.l #$4079e8, a2 */
    uint32_t a1 = 0x000313A8u;                      /* 0x000DD6 movea.l #$313a8, a1 */
    uint32_t a0 = a2;                               /* 0x000DDC movea.l a2, a0 */
    uint16_t d0w;
    int i;

    push_long(m, r, r->a[2]);                       /* 0x000DCE move.l a2, -(a7) */

    for (i = 0; i < 8; i++) {                       /* 0x000DDE..0x000DEC move.l (a1)+, (a0)+ x8 */
        wr32(m, a0, rd32(m, a1));
        a1 += 4u;
        a0 += 4u;
    }

    if ((int16_t)rd16(m, 0x001FFFFEu) > 2) {        /* 0x000DEE..0x000DF6 cmpi.w #$2, $1ffffe.l ; ble.b $e10 */
        uint16_t w = rd16(m, a2 + 0x0Cu);
        w = (uint16_t)((w & 0xFF0Fu) | 0x0010u);    /* 0x000DF8..0x000DFE */
        w = (uint16_t)((w & 0xFFF0u) | 0x0002u);    /* 0x000E04..0x000E0A */
        wr16(m, a2 + 0x0Cu, w);
    }

    d0w = rd16(m, 0x001FFFFEu);                     /* 0x000E10 move.w $1ffffe.l, d0 */
    wr8(m, a2 + 0x05u, (uint8_t)d0w);               /* 0x000E16 move.b d0, $5(a2) */

    d0w = rd16(m, 0x00031392u);                     /* 0x000E1A move.w $31392.l, d0 */
    wr8(m, a2 + 0x12u, (uint8_t)d0w);               /* 0x000E20 move.b d0, $12(a2) */

    d0w = rd16(m, 0x00031394u);                     /* 0x000E24 move.w $31394.l, d0 */
    wr8(m, a2 + 0x13u, (uint8_t)d0w);               /* 0x000E2A move.b d0, $13(a2) */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = rd32(m, r->a[7]);                     /* 0x000E2E movea.l (a7)+, a2 */
    r->a[7] = sp + 4u;                              /* 0x000E30 rts */
    return 0;
}
