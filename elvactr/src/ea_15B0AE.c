/* ROM 0x15B0AE: from the object's X/Y at A4+0x46/0x4A relative to the scroll
 * origin at A5+0x1BC4/0x1BC6, pick a signed byte from the direction table at
 * ROM 0x2674 and use it to index the 16.16 sine/cosine pair at ROM 0x1B54
 * (D1) and 0x1C54 (D0); store both <<3 and negated into A4+0x64 / A4+0x68.
 * (The 0x140 X bias is skipped when A4+0xD4 already equals 0x4077BE.) */
#include "ea_auto.h"

int Ea_15B0AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t w0, w1;
    uint32_t t0, t1;
    int16_t b;

    /* 0x15B0AE..0x15B0BA: subtract the scroll origin from X/Y */
    w0 = (uint16_t)(rd16(m, a4 + 0x46u) - rd16(m, a5 + 0x1BC4u));
    w1 = (uint16_t)(rd16(m, a4 + 0x4Au) - rd16(m, a5 + 0x1BC6u));

    /* 0x15B0BE..0x15B0CC: X bias unless the object already sits at 0x4077BE */
    a0 = rd32(m, a4 + 0xD4u);
    if (a0 != 0x4077BEu)
        w0 = (uint16_t)(w0 - 0x140u);

    /* 0x15B0D0..0x15B0DC: byte index = ((Y-0x18)<<3 & 0xFFC0) + (X >> 4) */
    w1 = (uint16_t)(w1 - 0x18u);
    w0 = (uint16_t)((int16_t)w0 >> 4);          /* asr.w #4 */
    w1 = (uint16_t)(w1 << 3);                   /* asl.w #3 */
    w1 &= 0xFFC0u;                              /* andi.w #$ffc0 */
    w1 = (uint16_t)(w1 + w0);                   /* add.w d0,d1 */

    /* 0x15B0DE..0x15B0EA: signed direction byte from ROM 0x2674 */
    b = (int16_t)(int8_t)rd8(m, 0x2674u + (uint32_t)(int32_t)(int16_t)w1);

    /* 0x15B0EC..0x15B0F2: D0 = 4*b, D1 = 4*b - 0x100 */
    w0 = (uint16_t)((int16_t)b + (int16_t)b);   /* add.w d0,d0 */
    w0 = (uint16_t)(w0 + w0);                   /* add.w d0,d0 */
    w1 = (uint16_t)(w0 - 0x100u);               /* subi.w #$100,d1 */

    /* 0x15B0F6..0x15B0FE: 16.16 sine/cosine table at ROM 0x1C54 (0x1B54 for D1) */
    t1 = rd32(m, 0x1C54u + (uint32_t)(int32_t)(int16_t)w1);
    t0 = rd32(m, 0x1C54u + (uint32_t)(int32_t)(int16_t)w0);

    /* 0x15B102..0x15B10E: scale by 8, negate, store into A4+0x64 / A4+0x68 */
    t0 = 0u - (t0 << 3);
    wr32(m, a4 + 0x64u, t0);
    t1 = 0u - (t1 << 3);
    wr32(m, a4 + 0x68u, t1);

    r->d[0] = t0;
    r->d[1] = t1;
    r->a[0] = 0x1C54u;                          /* 0x15B0F6 lea */
    r->a[7] = sp + 4u;                          /* 0x15B112 rts */
    return 0;
}
