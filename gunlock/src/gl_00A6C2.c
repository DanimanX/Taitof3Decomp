/* ROM 0x00A6C2: compute 8-bit angle (D0.b) and distance (D1.w) between 24.8 points (D0,D1) and (D2,D3) via octant-scaled LUT at 0x00B9E0 */
#include "gl_auto.h"

int Gl_00A6C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0000B9E0u;                          /* 0x00A6C2 lea.l $b9e0(pc), a0 */
    int32_t dy = (int32_t)(r->d[3] - r->d[1]) >> 8;     /* 0x00A6C6..0x00A6C8 sub.l d1,d3 ; asr.l #8,d3 */
    uint32_t d3 = (uint32_t)dy;
    uint32_t d2;
    int neg_y = (dy < 0);                               /* 0x00A6CA bmi.b $a6d6 */
    int neg_x;
    uint16_t w2, w3, wmax, idx, tbl_off;
    uint32_t tbl_base;
    uint8_t s, ang;
    uint16_t dist;

    if (neg_y) {
        d3 = set_word(d3, (uint16_t)(-(int16_t)d3));    /* 0x00A6D6 (no capture reaches it yet, not counted) */
    }
    d2 = (uint32_t)((int32_t)(r->d[2] - r->d[0]) >> 8); /* 0x00A6CC..0x00A6CE / 0x00A6D8..0x00A6DA sub.l d0,d2 ; asr.l #8,d2 */
    neg_x = ((int32_t)d2 < 0);                          /* 0x00A6D0 bmi.w $a908 / 0x00A6DC bpl.w $ad84 */
    if (neg_x) {
        d2 = set_word(d2, (uint16_t)(-(int16_t)d2));    /* 0x00A908 / 0x00AB52 neg.w d2 */
    }

    w2 = (uint16_t)d2;
    w3 = (uint16_t)d3;
    wmax = (w3 >= w2) ? w3 : w2;                        /* 0x00A6FA..0x00A702 (and Q2/Q3/Q4) cmp.w d2,d3 ; bcc */
    wmax = (uint16_t)(wmax + 0x0040u);                  /* 0x00A704 addi.w #$40, d0 */
    if (wmax >= 0x2000u) {                              /* 0x00A708..0x00A70C (no capture reaches it yet, not counted) */
        r->d[0] = 0xFFFFFFFFu;
        r->d[1] = 0xFFFFFFFFu;
        r->d[2] = d2;
        r->d[3] = d3;
        r->a[0] = a0;
        r->a[7] += 4u;
        return 0;
    }

    idx = (uint16_t)(wmax >> 6);                        /* 0x00A70E lsr.w #$6, d0 */
    if (!neg_y && !neg_x) tbl_base = 0x0000A71Cu;
    else if (!neg_y && neg_x) tbl_base = 0x0000A92Eu;
    else if (neg_y && neg_x) tbl_base = 0x0000AB78u;
    else tbl_base = 0x0000ADA8u;
    tbl_off = rd16(m, tbl_base + (uint32_t)idx * 2u);   /* 0x00A710/0x00A922/0x00AB6C/0x00AD9C move.w tbl(pc, d0.w*2), d0 */

    /* Map 7-bit bucket idx -> shift tier s in 0..7 matching jump tables at 0xA71C/0xA92E/0xAB78/0xADA8 */
    s = 0u;
    if (idx >= 64u) s = 7u;
    else if (idx >= 32u) s = 6u;
    else if (idx >= 16u) s = 5u;
    else if (idx >= 8u) s = 4u;
    else if (idx >= 4u) s = 3u;
    else if (idx >= 2u) s = 2u;
    else if (idx >= 1u) s = 1u;

    if (s == 0u) {                                      /* 0x00A81C (no capture reaches it yet, not counted) */
        w3 = (uint16_t)(w3 << 6);
        w2 = (uint16_t)(w2 + w3);
        w2 = (uint16_t)(w2 + w2);
    } else {
        uint8_t k = (uint8_t)(s - 1u);                  /* 0x00A82C..0x00A906 (and Q2/Q3/Q4 tiers) */
        uint16_t rnd = (uint16_t)(1u << k);
        w2 = (uint16_t)(w2 + rnd);
        w3 = (uint16_t)(w3 + rnd);
        w3 = (uint16_t)((w3 << (6u - k)) & 0xFF80u);
        w2 = (uint16_t)((w2 >> k) & 0xFFFEu);
        w2 = (uint16_t)(w2 + w3);
    }

    a0 += (uint32_t)(int16_t)w2;                        /* adda.w d2, a0 */
    ang = rd8(m, a0++);                                 /* move.b (a0)+, d0 */
    if (!neg_y && neg_x) {
        ang = (uint8_t)((uint8_t)(-(int8_t)ang) + 0x80u); /* 0x00AA38..0x00AA3A Q2: neg.b d0 ; addi.b #$80, d0 */
    } else if (neg_y && neg_x) {
        ang = (uint8_t)(ang + 0x80u);                   /* 0x00AC82 (no capture reaches it yet, not counted) */
    } else if (neg_y && !neg_x) {
        ang = (uint8_t)(-(int8_t)ang);                  /* 0x00AEB2 (no capture reaches it yet, not counted) */
    }

    dist = (uint16_t)((uint16_t)rd8(m, a0) << s);       /* moveq #0,d1 ; move.b (a0),d1 ; lsl.w #s,d1 */

    r->d[0] = (set_word(r->d[0], tbl_off) & 0xFFFFFF00u) | ang;
    r->d[1] = (uint32_t)dist;
    r->d[2] = set_word(d2, w2);
    r->d[3] = set_word(d3, w3);
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* rts */
    return 0;
}
