/* ROM 0x00B7D2: compute distance (D1.w) between 16-bit points (D0.w,D1.w) and (D2.w,D3.w) via octant-scaled LUT at 0x00B9E0 */
#include "gl_auto.h"

int Gl_00B7D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0000B9E0u;                          /* 0x00B7D2 lea.l $b9e0(pc), a0 */
    uint16_t d2 = (uint16_t)(r->d[2] - r->d[0]);        /* 0x00B7D6 sub.w d0, d2 */
    uint16_t d3;
    uint16_t d0, idx, tbl_off, dist;
    uint8_t s;

    if ((int16_t)d2 < 0) {                              /* 0x00B7D8 bpl.b $b7dc */
        d2 = (uint16_t)(-(int16_t)d2);                  /* 0x00B7DA neg.w d2 */
    }
    d3 = (uint16_t)(r->d[3] - r->d[1]);                 /* 0x00B7DC sub.w d1, d3 */
    if ((int16_t)d3 < 0) {                              /* 0x00B7DE bpl.b $b7e2 */
        d3 = (uint16_t)(-(int16_t)d3);                  /* 0x00B7E0 neg.w d3 */
    }

    d0 = (d3 >= d2) ? d3 : d2;                          /* 0x00B7E2..0x00B7EA cmp.w d2,d3 ; bcc */
    d0 = (uint16_t)(d0 + 0x0040u);                      /* 0x00B7EC addi.w #$40, d0 */
    if (d0 >= 0x2000u) {                                /* 0x00B7F0..0x00B7F4 (no capture reaches it yet, not counted) */
        r->d[0] = 0xFFFFFFFFu;                          /* 0x00B7CC (no capture reaches it yet, not counted) */
        r->d[1] = 0xFFFFFFFFu;                          /* 0x00B7CE (no capture reaches it yet, not counted) */
        r->d[2] = set_word(r->d[2], d2);
        r->d[3] = set_word(r->d[3], d3);
        r->a[0] = a0;
        r->a[7] += 4u;                                  /* 0x00B7D0 rts */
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
        d3 = (uint16_t)(d3 << 6);
        d2 = (uint16_t)(d2 + d3);
        d2 = (uint16_t)(d2 + d2);
    } else {
        uint8_t k = (uint8_t)(s - 1u);                  /* 0x00B912..0x00B9DC */
        uint16_t rnd = (uint16_t)(1u << k);
        d2 = (uint16_t)(d2 + rnd);
        d3 = (uint16_t)(d3 + rnd);
        d3 = (uint16_t)((d3 << (6u - k)) & 0xFF80u);
        d2 = (uint16_t)((d2 >> k) & 0xFFFEu);
        d2 = (uint16_t)(d2 + d3);
    }

    dist = (uint16_t)((uint16_t)rd8(m, a0 + 1u + (uint32_t)(int32_t)(int16_t)d2) << s);

    r->d[0] = set_word(r->d[0], tbl_off);
    r->d[1] = (uint32_t)dist;
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* rts */
    return 0;
}
