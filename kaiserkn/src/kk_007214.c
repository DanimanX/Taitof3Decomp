/* ROM 0x007214: set bit 0 of D5.b, initialize 0x58(A2) to 0x33, and add lookup(D7) from 0x007434 */
#include "kk_auto.h"

/* ROM 0x007434: map index D7.w through word table at 0x007440 and mask to low byte */

static int Kk_007434_helper(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w;
    uint32_t addr;

    /* 0x007434 add.w d7, d7 */
    d7w = (uint16_t)(r->d[7] + r->d[7]);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    /* 0x007436 move.w $7440(pc, d7.w), d7  (ext 0x7008: d7.w, scale 1, disp +8) */
    addr = 0x007440u + (uint32_t)(int32_t)(int16_t)d7w;
    d7w = rd16(m, addr);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    /* 0x00743A andi.w #$ff, d7 */
    d7w &= 0x00FFu;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    /* 0x00743E rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_007214(const f3mem_t *m, f3regs_t *r)
{
    uint16_t v;

    /* 0x007214 ori.b #$1, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] | 0x01u);
    /* 0x007218 move.w #$33, $58(a2) */
    wr16(m, r->a[2] + 0x58u, 0x0033u);
    /* 0x00721E jsr $7434(pc) */
    push_long(m, r, 0x007222u);
    if (Kk_007434_helper(m, r) != 0)
        return -1;
    /* 0x007222 add.w d7, $58(a2) */
    v = (uint16_t)(rd16(m, r->a[2] + 0x58u) + (uint16_t)r->d[7]);
    wr16(m, r->a[2] + 0x58u, v);
    /* 0x007226 rts */
    r->a[7] += 4u;
    return 0;
}
