/* ROM 0x00A6EA: compute 8-bit angle (D0.b) and scaled distance (D1.w) between (D0,D1) and (D2,D3) via 4-quadrant multi-scale lookup at 0x00B9E0. */
#include "gl_auto.h"

static uint8_t scale_tier(uint16_t idx)
{
    uint8_t tier = 0u;
    while (idx != 0u) {
        tier++;
        idx >>= 1;
    }
    return tier;
}

static void atan2_lookup(const f3mem_t *m, f3regs_t *r, uint32_t a0,
                         uint16_t d2, uint16_t d3, uint32_t tbl_base, uint8_t quad)
{
    uint16_t max_d = (d3 >= d2) ? d3 : d2;      /* 0x00A6FA..0x00A702 etc. */
    uint16_t d0_w = (uint16_t)(max_d + 0x0040u); /* addi.w #$40, d0 */
    uint16_t idx, off, dist;
    uint8_t tier, b0, ang;

    if (d0_w >= 0x2000u) {                      /* cmpi.w #$2000, d0 ; bcc $a6e4 */
        r->d[0] = 0xFFFFFFFFu;                  /* 0x00A6E4 moveq #$ff, d0 */
        r->d[1] = 0xFFFFFFFFu;                  /* 0x00A6E6 moveq #$ff, d1 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
        r->a[0] = a0;
        return;
    }

    idx = (uint16_t)(d0_w >> 6);                /* lsr.w #$6, d0 */
    off = rd16(m, tbl_base + (uint32_t)idx * 2u); /* move.w (tbl,pc,d0.w*2), d0 */
    tier = scale_tier(idx);

    if (tier == 0u) {                           /* 0x00A81C / 0x00AA2E / 0x00AC78 / 0x00AEA8 */
        d3 = (uint16_t)(d3 << 6);
        d2 = (uint16_t)((d2 + d3) << 1);
    } else {                                    /* tiers 1..7 */
        uint16_t rnd = (uint16_t)(1u << (tier - 1u));
        d2 = (uint16_t)(d2 + rnd);
        d3 = (uint16_t)(d3 + rnd);
        d3 = (uint16_t)((d3 << (7u - tier)) & 0xFF80u);
        d2 = (uint16_t)((d2 >> (tier - 1u)) & 0xFFFEu);
        d2 = (uint16_t)(d2 + d3);
    }

    a0 += (uint32_t)(int32_t)(int16_t)d2;       /* adda.w d2, a0 */
    b0 = rd8(m, a0);                            /* move.b (a0)+, d0 */
    a0 += 1u;
    if (quad == 0u) {
        ang = b0;
    } else if (quad == 1u) {
        ang = (uint8_t)((uint8_t)(-(int8_t)b0) + 0x80u);
    } else if (quad == 2u) {
        ang = (uint8_t)(b0 + 0x80u);
    } else {
        ang = (uint8_t)(-(int8_t)b0);
    }
    dist = (uint16_t)((uint16_t)rd8(m, a0) << tier);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint32_t)off & 0xFF00u) | ang;
    r->d[1] = dist;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->a[0] = a0;
}

int Gl_00A6EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0000B9E0u;                  /* 0x00A6EA lea $b9e0(pc), a0 */
    uint16_t d0 = (uint16_t)(r->d[0] & 0xFFFFu);
    uint16_t d1 = (uint16_t)(r->d[1] & 0xFFFFu);
    uint16_t d2 = (uint16_t)(r->d[2] & 0xFFFFu);
    uint16_t d3 = (uint16_t)(r->d[3] & 0xFFFFu);

    d3 = (uint16_t)(d3 - d1);                   /* 0x00A6EE sub.w d1, d3 */
    if ((int16_t)d3 >= 0) {                     /* 0x00A6F0 bmi.w $ab4a */
        d2 = (uint16_t)(d2 - d0);               /* 0x00A6F4 sub.w d0, d2 */
        if ((int16_t)d2 >= 0) {                 /* 0x00A6F6 bmi.w $a908 */
            atan2_lookup(m, r, a0, d2, d3, 0x0000A71Cu, 0u); /* 0x00A6FA..0x00A8EA */
        } else {
            d2 = (uint16_t)(-(int16_t)d2);      /* 0x00A908 neg.w d2 */
            atan2_lookup(m, r, a0, d2, d3, 0x0000A92Eu, 1u); /* 0x00A90A..0x00AB26 */
        }
    } else {
        d3 = (uint16_t)(-(int16_t)d3);          /* 0x00AB4A neg.w d3 */
        d2 = (uint16_t)(d2 - d0);               /* 0x00AB4C sub.w d0, d2 */
        if ((int16_t)d2 < 0) {                  /* 0x00AB4E bpl.w $ad84 */
            d2 = (uint16_t)(-(int16_t)d2);      /* 0x00AB52 neg.w d2 */
            atan2_lookup(m, r, a0, d2, d3, 0x0000AB78u, 2u); /* 0x00AB54..0x00AD62 */
        } else {
            atan2_lookup(m, r, a0, d2, d3, 0x0000ADA8u, 3u); /* 0x00AD84..0x00AFA2 */
        }
    }

    r->a[7] += 4u;                              /* rts */
    return 0;
}
