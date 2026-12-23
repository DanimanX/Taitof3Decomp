/* ROM 0x072BDC: encode a 16-bit value from (A0)+ into three bytes at (A1)+ using
 * bit-field extraction, multiply by D2, add D3/D4/D5 offsets, and shift right by 8. */
#include "kk_auto.h"

int Kk_072BDC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d2 = r->d[2], d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint16_t d6, d0, d1;
    uint32_t prod;

    /* 0x072BDC: clr.b (a1)+ */
    wr8(m, a1, 0);
    a1 += 1;

    /* 0x072BDE: move.w (a0)+, d6 */
    d6 = rd16(m, a0);
    a0 += 2;

    /* 0x072BE0: move.w d6, d0 */
    d0 = d6;
    /* 0x072BE2: move.w d6, d1 */
    d1 = d6;
    /* 0x072BE4: andi.w #$f000, d0 */
    d0 &= 0xF000;
    /* 0x072BE8: andi.w #$8, d1 */
    d1 &= 0x0008;
    /* 0x072BEC: rol.w #$5, d0 */
    d0 = (uint16_t)((d0 << 5) | (d0 >> 11));
    /* 0x072BEE: lsr.w #$3, d1 */
    d1 >>= 3;
    /* 0x072BF0: add.w d0, d1 */
    d1 = (uint16_t)(d0 + d1);
    /* 0x072BF2: mulu.w d2, d1 */
    d1 = (uint16_t)((uint16_t)d1 * (uint16_t)d2);
    /* 0x072BF4: add.w d3, d1 */
    d1 = (uint16_t)(d1 + (uint16_t)d3);
    /* 0x072BF6: lsr.w #$8, d1 */
    d1 >>= 8;
    /* 0x072BF8: move.b d1, (a1)+ */
    wr8(m, a1, (uint8_t)(d1 & 0xFF));
    a1 += 1;

    /* 0x072BFA: move.w d6, d0 */
    d0 = d6;
    /* 0x072BFC: move.w d6, d1 */
    d1 = d6;
    /* 0x072BFE: andi.w #$f00, d0 */
    d0 &= 0x0F00;
    /* 0x072C02: andi.w #$4, d1 */
    d1 &= 0x0004;
    /* 0x072C06: lsr.w #$7, d0 */
    d0 >>= 7;
    /* 0x072C08: lsr.w #$2, d1 */
    d1 >>= 2;
    /* 0x072C0A: add.w d0, d1 */
    d1 = (uint16_t)(d0 + d1);
    /* 0x072C0C: mulu.w d2, d1 */
    d1 = (uint16_t)((uint16_t)d1 * (uint16_t)d2);
    /* 0x072C0E: add.w d4, d1 */
    d1 = (uint16_t)(d1 + (uint16_t)d4);
    /* 0x072C10: lsr.w #$8, d1 */
    d1 >>= 8;
    /* 0x072C12: move.b d1, (a1)+ */
    wr8(m, a1, (uint8_t)(d1 & 0xFF));
    a1 += 1;

    /* 0x072C14: move.w d6, d0 */
    d0 = d6;
    /* 0x072C16: move.w d6, d1 */
    d1 = d6;
    /* 0x072C18: andi.w #$f0, d0 */
    d0 &= 0x00F0;
    /* 0x072C1C: andi.w #$2, d1 */
    d1 &= 0x0002;
    /* 0x072C20: lsr.w #$3, d0 */
    d0 >>= 3;
    /* 0x072C22: lsr.w #$1, d1 */
    d1 >>= 1;
    /* 0x072C24: add.w d0, d1 */
    d1 = (uint16_t)(d0 + d1);
    /* 0x072C26: mulu.w d2, d1 (32-bit product: its high half stays in d1) */
    prod = (uint32_t)d1 * (uint16_t)d2;
    d1 = (uint16_t)prod;
    /* 0x072C28: add.w d5, d1 */
    d1 = (uint16_t)(d1 + (uint16_t)d5);
    /* 0x072C2A: lsr.w #$8, d1 */
    d1 >>= 8;
    /* 0x072C2C: move.b d1, (a1)+ */
    wr8(m, a1, (uint8_t)(d1 & 0xFF));
    a1 += 1;

    /* 0x072C2E: rts */
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (prod & 0xFFFF0000u) | d1;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
