/* ROM 0x00AFA4: fast table-based atan2((D2 - D0) >> 8, (D3 - D1) >> 8) returning
 * 8-bit angle in D0.b (A0 = 0x00B9E0; D0 = D1 = 0xFFFFFFFF if out of range). */
#include "gl_auto.h"

enum {
    Q_PP = 0, /* +dx, +dy: table 0x00AFFE */
    Q_NP = 1, /* -dx, +dy: table 0x00B1DC, neg + 0x80 */
    Q_NN = 2, /* -dx, -dy: table 0x00B3F2, + 0x80 */
    Q_PN = 3  /* +dx, -dy: table 0x00B5EE, neg */
};

static uint32_t atan2_lookup(const f3mem_t *m, f3regs_t *r,
                             int quad, uint16_t d2w, uint16_t d3w)
{
    static const uint32_t tbl_base[4] = {
        0x00AFFEu, 0x00B1DCu, 0x00B3F2u, 0x00B5EEu
    };
    uint16_t maxd = (d3w < d2w) ? d2w : d3w;                           /* cmp.w d2, d3 ; bcc */
    uint16_t d0w = (uint16_t)(maxd + 0x40u);                           /* addi.w #$40, d0 */
    uint16_t idx;
    uint8_t angle;

    if (d0w >= 0x2000u) {                                              /* 0x00AFC6 (no capture reaches it yet, not counted) */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
        r->d[0] = 0xFFFFFFFFu;
        r->d[1] = 0xFFFFFFFFu;
        return 0;
    }

    idx = (uint16_t)(d0w >> 6);                                        /* lsr.w #6, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, tbl_base[quad] + (uint32_t)idx * 2u);

    if (idx == 0u) {
        d3w = (uint16_t)(d3w << 6);
        d2w = (uint16_t)((d2w + d3w) << 1);
    } else {
        static const uint16_t add_k[7] = { 1u, 2u, 4u, 8u, 0x10u, 0x20u, 0x40u };
        static const uint8_t d3_sh[7]  = { 6u, 5u, 4u, 3u, 2u, 1u, 0u };
        static const uint8_t d2_sh[7]  = { 0u, 1u, 2u, 3u, 4u, 5u, 6u };
        unsigned s = 0u;
        uint16_t v = idx;
        while (v > 1u) {
            v >>= 1;
            s++;
        }
        if (s >= 4u) {
            r->d[1] = add_k[s];                                        /* moveq #$10/$20/$40, d1 */
        }
        d2w = (uint16_t)(d2w + add_k[s]);
        d3w = (uint16_t)(d3w + add_k[s]);
        d3w = (uint16_t)((d3w << d3_sh[s]) & 0xFF80u);
        d2w = (uint16_t)(((d2w >> d2_sh[s]) & 0xFFFEu) + d3w);
    }

    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;

    angle = rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d2w);
    if (quad == Q_NP) {
        angle = (uint8_t)((uint8_t)(0u - angle) + 0x80u);
    } else if (quad == Q_NN) {
        angle = (uint8_t)(angle + 0x80u);
    } else if (quad == Q_PN) {
        angle = (uint8_t)(0u - angle);
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | angle;
    return 0;
}

int Gl_00AFA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    int quad;

    r->a[0] = 0x0000B9E0u;                                             /* 0x00AFA4 lea.l $b9e0(pc), a0 */
    d3 = (uint32_t)((int32_t)(d3 - d1) >> 8);                          /* 0x00AFA8..0x00AFAA sub.l d1, d3 ; asr.l #8, d3 */
    r->d[3] = d3;

    if ((int32_t)d3 < 0) {                                             /* 0x00AFAC bmi.b $afb8 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d3);       /* 0x00AFB8 neg.w d3 */
        r->d[3] = d3;
        d2 = (uint32_t)((int32_t)(d2 - d0) >> 8);                      /* 0x00AFBA..0x00AFBC sub.l d0, d2 ; asr.l #8, d2 */
        r->d[2] = d2;
        if ((int32_t)d2 >= 0) {                                        /* 0x00AFBE bpl.w $b5ca */
            quad = Q_PN;
        } else {                                                       /* 0x00AFC2 bra.w $b3cc -> 0x00B3CC neg.w d2 */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d2);
            r->d[2] = d2;
            quad = Q_NN;
        }
    } else {
        d2 = (uint32_t)((int32_t)(d2 - d0) >> 8);                      /* 0x00AFAE..0x00AFB0 sub.l d0, d2 ; asr.l #8, d2 */
        r->d[2] = d2;
        if ((int32_t)d2 < 0) {                                         /* 0x00B1B6 (no capture reaches it yet, not counted) */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d2);
            r->d[2] = d2;
            quad = Q_NP;
        } else {                                                       /* 0x00AFDC (no capture reaches it yet, not counted) */
            quad = Q_PP;
        }
    }

    atan2_lookup(m, r, quad, (uint16_t)d2, (uint16_t)d3);
    r->a[7] += 4u;                                                     /* rts */
    return 0;
}
