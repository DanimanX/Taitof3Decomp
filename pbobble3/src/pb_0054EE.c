/* ROM 0x0054EE: adjust tilemap pointer A1 and row/col strides D5/D6 according to flip bits D4 (0..3). */
#include "pb_auto.h"

int Pb_0054EE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d4_w = (uint16_t)r->d[4];
    uint16_t d5_w = (uint16_t)r->d[5];
    uint16_t d6_w = (uint16_t)r->d[6];
    uint32_t target;

    if (d4_w == 0u) {                               /* 0x0054EE..0x0054F0 tst.w d4 ; beq.w $550e */
        target = 0x00550Eu;
    } else {
        /* 0x0054F4 (no capture reaches it yet, not counted) */
        target = rd32(m, 0x0054FEu + (uint32_t)((int32_t)(int16_t)d4_w * 4));
        r->a[2] = target;
    }

    switch (target) {
    case 0x00550Eu:                                 /* 0x00550E..0x005516 */
        r->d[5] = set_word(r->d[5], 0x0004u);
        r->d[6] = set_word(r->d[6], 0x0080u);
        break;
    case 0x005518u:                                 /* 0x005518 (no capture reaches it yet, not counted) */
        d6_w = (uint16_t)(d6_w << 2);
        r->d[6] = set_word(r->d[6], d6_w);
        r->a[1] += (uint32_t)(int32_t)(int16_t)d6_w;
        r->d[5] = set_word(r->d[5], 0xFFFCu);
        r->d[6] = set_word(r->d[6], 0x0080u);
        break;
    case 0x005526u:                                 /* 0x005526 (no capture reaches it yet, not counted) */
        d5_w = (uint16_t)(d5_w << 7);
        r->d[5] = set_word(r->d[5], d5_w);
        r->a[1] += (uint32_t)(int32_t)(int16_t)d5_w;
        r->d[5] = set_word(r->d[5], 0x0004u);
        r->d[6] = set_word(r->d[6], 0xFF80u);
        break;
    case 0x005534u:                                 /* 0x005534 (no capture reaches it yet, not counted) */
        d6_w = (uint16_t)(d6_w << 2);
        d5_w = (uint16_t)(d5_w << 7);
        r->d[6] = set_word(r->d[6], d6_w);
        r->d[5] = set_word(r->d[5], d5_w);
        r->a[1] += (uint32_t)(int32_t)(int16_t)d6_w;
        r->a[1] += (uint32_t)(int32_t)(int16_t)d5_w;
        r->d[5] = set_word(r->d[5], 0xFFFCu);
        r->d[6] = set_word(r->d[6], 0xFF80u);
        break;
    default:
        return -1;
    }

    r->a[7] += 4u;                                  /* rts */
    return 0;
}
