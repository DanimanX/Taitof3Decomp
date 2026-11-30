/* ROM 0x00D92C: "insert coin / push start" sign sprite A6+0x40 for the
 * current animation frame of A6: the frame's kind (word table 0x00D97C)
 * selects hidden (0x00D978), the coin-dependent tile (0x00D94A) or the fixed
 * tile 0x3EB (0x00D950); shown signs follow A6 (x +0x2E with the side
 * offset 0x00D99E, y +0x32 - 0x17). */
#include "bb_auto.h"

/* 0x00D9AC (no capture reaches it yet, not counted): tile for the sign: unless the region word 0x0FFFFE is 2,
 * one of 2 tiles by "exactly one credit" (A5-0x7DA4 == 1); region 2 uses
 * the credit count (minus the cost A5-0x7DD4 when it is set) as index */
static void h_00D9AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint16_t d0, d1;

    if (rd16(m, 0x000FFFFEu) != 2u) {          /* 0x00D9AC */
        d0 = rd16(m, a5 - 0x7DA4u) == 1u ? 0xFFFFu : 0u; /* 0x00D9B6 seq ; ext.w */
        wr16(m, a4 + 4u, rd16(m, 0x0000D9E8u + (uint32_t)(int32_t)(int16_t)d0 * 2u)); /* 0x00D9C0 */
    } else {
        d0 = rd16(m, a5 - 0x7DA4u);            /* 0x00D9C8 */
        d1 = rd16(m, a5 - 0x7DD4u);            /* 0x00D9CC */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        if (d1 == 0u)                          /* 0x00D9D0 */
            wr16(m, a4 + 4u, rd16(m, 0x0000D9E8u + (uint32_t)(int32_t)(int16_t)d0 * 2u)); /* 0x00D9D4 */
        else {
            d0 = (uint16_t)(d0 - d1);          /* 0x00D9DC */
            wr16(m, a4 + 4u, rd16(m, 0x0000D9F0u + (uint32_t)(int32_t)(int16_t)d0 * 2u)); /* 0x00D9DE */
        }
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 4u;                             /* rts */
}

int Bb_00D92C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a4 = a6 + 0x40u, a0 = rd32(m, a6 + 0x1Eu), t;
    uint16_t d0, d1;

    r->a[4] = a4;                              /* 0x00D92C */
    r->a[0] = a0;
    wr8(m, a4, (uint8_t)(rd8(m, a4) & ~0x04u)); /* 0x00D930 */
    d0 = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x22u) * 4u); /* 0x00D938-0x00D93C */
    d1 = rd16(m, 0x0000D97Cu + (uint32_t)(int32_t)(int16_t)d0 * 2u); /* 0x00D940 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    t = rd32(m, 0x0000D9A0u + (uint32_t)(int32_t)(int16_t)d1 * 4u); /* 0x00D944 jmp ([$d9a0,pc,d1.w*4]) */
    if (t == 0x0000D978u) {
        /* ROM 0x00D978: hidden */
        wr8(m, a4, (uint8_t)(rd8(m, a4) & ~0x04u));
        goto out;
    }
    if (t == 0x0000D94Au) {
        /* 0x00D94A (no capture reaches it yet, not counted): coin-dependent tile */
        push_long(m, r, 0x0000D94Eu);          /* bsr.w 0x00D9AC */
        h_00D9AC(m, r);
    } else if (t == 0x0000D950u) {
        /* 0x00D950 (no capture reaches it yet, not counted): fixed tile */
        wr16(m, a4 + 4u, 0x03EBu);
    } else
        return -1;
    wr8(m, a4, (uint8_t)(rd8(m, a4) | 0x04u)); /* 0x00D956 */
    d0 = (rd8(m, a6) & 0x10u) ? 0xFFFFu : 0u;  /* 0x00D95A bfexts {3:1} */
    r->d[0] = d0 ? 0xFFFFFFFFu : 0u;
    d1 = (uint16_t)(rd16(m, 0x0000D99Eu + (uint32_t)(int32_t)(int16_t)d0 * 2u) + rd16(m, a6 + 0x2Eu)); /* 0x00D95E-0x00D962 */
    wr16(m, a4 + 6u, d1);                      /* 0x00D966 */
    d1 = (uint16_t)(0xFFE9u + rd16(m, a6 + 0x32u)); /* 0x00D96A-0x00D96E */
    wr16(m, a4 + 0x0Au, d1);                   /* 0x00D972 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
out:
    r->a[7] += 4u;                             /* rts */
    return 0;
}
