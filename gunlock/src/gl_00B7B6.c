/* ROM 0x00B7B6: compute distance (D1.w) between 24.8 points (D0,D1) and (D2,D3) via octant-scaled LUT at 0x00B9E0 */
#include "gl_auto.h"

int Gl_00B7B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0000B9E0u;                          /* 0x00B7B6 lea.l $b9e0(pc), a0 */
    uint32_t d2 = (uint32_t)((int32_t)(r->d[2] - r->d[0]) >> 8); /* 0x00B7BA..0x00B7BC sub.l d0,d2 ; asr.l #8,d2 */
    uint32_t d3;
    uint16_t w2, w3, d0, idx, tbl_off, dist;
    uint8_t s;

    if ((int32_t)d2 < 0) {                              /* 0x00B7BE bpl.b $b7c2 */
        d2 = set_word(d2, (uint16_t)(-(int16_t)d2));    /* 0x00B7C0 neg.w d2 */
    }
    d3 = (uint32_t)((int32_t)(r->d[3] - r->d[1]) >> 8); /* 0x00B7C2..0x00B7C4 sub.l d1,d3 ; asr.l #8,d3 */
    if ((int32_t)d3 < 0) {                              /* 0x00B7C6 bpl.b $b7e2 */
        d3 = set_word(d3, (uint16_t)(-(int16_t)d3));    /* 0x00B7C8 neg.w d3 */
    }

    w2 = (uint16_t)d2;
    w3 = (uint16_t)d3;
    d0 = (w3 >= w2) ? w3 : w2;                          /* 0x00B7E2..0x00B7EA cmp.w d2,d3 ; bcc */
    d0 = (uint16_t)(d0 + 0x0040u);                      /* 0x00B7EC addi.w #$40, d0 */
    if (d0 >= 0x2000u) {                                /* 0x00B7F0..0x00B7F4 (no capture reaches it yet, not counted) */
        r->d[0] = 0xFFFFFFFFu;                          /* 0x00B7CC (no capture reaches it yet, not counted) */
        r->d[1] = 0xFFFFFFFFu;                          /* 0x00B7CE (no capture reaches it yet, not counted) */
        r->d[2] = d2;
        r->d[3] = d3;
        r->a[0] = a0;
        r->a[7] += 4u;
        return 0;
    }

    idx = (uint16_t)(d0 >> 6);                          /* 0x00B7F6 lsr.w #$6, d0 */
    tbl_off = rd16(m, 0x0000B804u + (uint32_t)idx * 2u); /* 0x00B7F8 move.w $b804(pc, d0.w*2), d0 */

    if (idx >= 64u) s = 7u;
    else if (idx >= 32u) s = 6u;
    else if (idx >= 16u) s = 5u;
    else if (idx >= 8u) s = 4u;
    else if (idx >= 4u) s = 3u;
    else if (idx >= 2u) s = 2u;
    else if (idx >= 1u) s = 1u;
    else s = 0u;

    if (s == 0u) {                                      /* 0x00B904 (no capture reaches it yet, not counted) */
        w3 = (uint16_t)(w3 << 6);
        w2 = (uint16_t)(w2 + w3);
        w2 = (uint16_t)(w2 + w2);
    } else {
        uint8_t k = (uint8_t)(s - 1u);                  /* 0x00B912..0x00B9DC */
        uint16_t rnd = (uint16_t)(1u << k);
        w2 = (uint16_t)(w2 + rnd);
        w3 = (uint16_t)(w3 + rnd);
        w3 = (uint16_t)((w3 << (6u - k)) & 0xFF80u);
        w2 = (uint16_t)((w2 >> k) & 0xFFFEu);
        w2 = (uint16_t)(w2 + w3);
    }

    dist = (uint16_t)((uint16_t)rd8(m, a0 + 1u + (uint32_t)(int32_t)(int16_t)w2) << s);

    r->d[0] = set_word(r->d[0], tbl_off);
    r->d[1] = (uint32_t)dist;
    r->d[2] = set_word(d2, w2);
    r->d[3] = set_word(d3, w3);
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* rts */
    return 0;
}
