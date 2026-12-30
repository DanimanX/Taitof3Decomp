/* ROM 0x0B3A80: bounce moving object A0 against horizontal/top playfield bounds and clear bit 7 of (A0) below Y=0xEE. */
#include "pb_auto.h"

int Pb_0B3A80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0w;
    int16_t x, y;

    if ((rd8(m, a0 + 8u) & 0x80u) == 0u) {          /* 0x0B3A80..0x0B3A86 */
        d0w = (uint16_t)(((uint16_t)rd8(m, 0x0041F828u) << 4) - 0x0018u); /* 0x0B3A8A..0x0B3A94 */
        r->d[0] = (uint32_t)d0w;
        x = (int16_t)rd16(m, a0 + 0x0Cu);           /* 0x0B3A98 cmp.w $c(a0),d0 */
        if ((int16_t)d0w < x) {                     /* 0x0B3A9C blt.b $b3aac */
            wr16(m, a0 + 0x0Cu, d0w);               /* 0x0B3AAC */
            wr8(m, a0 + 8u, (uint8_t)(rd8(m, a0 + 8u) ^ 0x80u)); /* 0x0B3AB0 */
        }
    } else {
        d0w = 0x0008u;                              /* 0x0B3AA2 move.w #$8,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        x = (int16_t)rd16(m, a0 + 0x0Cu);           /* 0x0B3AA6 cmp.w $c(a0),d0 */
        if ((int16_t)d0w > x) {                     /* 0x0B3AAA ble.b $b3ab6 */
            wr16(m, a0 + 0x0Cu, d0w);               /* 0x0B3AAC */
            wr8(m, a0 + 8u, (uint8_t)(rd8(m, a0 + 8u) ^ 0x80u)); /* 0x0B3AB0 */
        }
    }

    d0w = 0x000Eu;                                  /* 0x0B3AB6 move.w #$e,d0 */
    if ((rd8(m, a0 + 0x0Au) & 0x80u) != 0u) {       /* 0x0B3ABA..0x0B3AC0 */
        y = (int16_t)rd16(m, a0 + 0x0Eu);           /* 0x0B3AC4 cmp.w $e(a0),d0 */
        if ((int16_t)d0w >= y) {                    /* 0x0B3AC8 blt.b $b3ae4 */
            wr16(m, a0 + 0x0Eu, d0w);               /* 0x0B3ACA */
            wr8(m, a0 + 0x0Au, (uint8_t)(rd8(m, a0 + 0x0Au) ^ 0x80u)); /* 0x0B3ACE */
        }
    } else {
        d0w = (uint16_t)(d0w + 0x00E0u);            /* 0x0B3AD6 addi.w #$e0,d0 */
        if (d0w < rd16(m, a0 + 0x0Eu)) {            /* 0x0B3ADA..0x0B3ADE cmp.w $e(a0),d0 ; bcc.b $b3ae4 */
            wr8(m, a0 + 0u, (uint8_t)(rd8(m, a0 + 0u) & 0x7Fu)); /* 0x0B3AE0 */
        }
    }
    r->d[0] = set_word(r->d[0], d0w);

    r->a[7] += 4u;                                  /* 0x0B3AE4 rts */
    return 0;
}
