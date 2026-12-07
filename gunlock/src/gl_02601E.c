/* ROM 0x02601E: finish hitbox Y2 write and spawn charge-shot sprite effect via 0x02C884 */
#include "gl_auto.h"

/* 0x02C884 (no capture reaches it yet, not counted) */
static int sGl_02C884(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[5] - 0x1CC8u);

    /* 0x02C884..0x02C88E */
    r->a[1] = a1;
    if (a1 >= 0x4065BEu) {
        /* 0x02C8B6..0x02C8C2 */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }
    /* 0x02C890..0x02C8B4 */
    wr16(m, r->a[5] - 0x1CC4u, (uint16_t)(rd16(m, r->a[5] - 0x1CC4u) + 1u));
    r->d[0] = (uint32_t)((int32_t)(r->d[0] - rd32(m, r->a[5] - 0x2968u)) >> 8);
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);
    wr16(m, a1, 0u);
    wr16(m, a1 + 2u, 0u);
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);
    wr16(m, a1 + 6u, (uint16_t)r->d[0]);
    wr16(m, a1 + 8u, (uint16_t)r->d[1]);
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);
    wr32(m, a1 + 12u, r->a[0]);
    wr32(m, a1 + 16u, 0x00032446u);
    r->a[1] = a1 + 20u;
    wr32(m, r->a[5] - 0x1CC8u, r->a[1]);
    r->a[7] += 4u;
    return 0;
}

int Gl_02601E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d1w, d5w;

    /* 0x02601E addi.w #$14,d1 ; 0x026022 move.w d1,$66(a4) */
    d1w = (uint16_t)(r->d[1] + 0x14u);
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, r->a[4] + 0x66u, d1w);

    /* 0x026026 move.w $a0(a4),d0 ; bmi.b $26068 */
    d0w = rd16(m, r->a[4] + 0xA0u);
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w & 0x8000u) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x02602C cmpi.w #$2,d0 ; bcs.b $2603a */
    if (d0w >= 2u) {
        /* 0x026032 move.w #$ffff,$a0(a4) ; rts */
        wr16(m, r->a[4] + 0xA0u, 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    /* 0x02603A moveq #$0,d5 ; move.b $82(a4),d5 */
    d5w = rd8(m, r->a[4] + 0x82u);
    r->d[5] = d5w;
    /* 0x026040 cmpi.w #$5,d5 ; bls.b $26048 ; moveq #$5,d5 */
    if (d5w > 5u) {
        d5w = 5u;
        r->d[5] = 5u;
    }
    /* 0x026048 add.w d5,d5 ; add.w d0,d5 */
    d5w = (uint16_t)(d5w * 2u + d0w);
    r->d[5] = set_word(r->d[5], d5w);
    /* 0x02604C addq.w #$1,d0 ; move.w d0,$a0(a4) */
    d0w = (uint16_t)(d0w + 1u);
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, r->a[4] + 0xA0u, d0w);

    /* 0x026052..0x026062 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 0x0Cu);
    r->d[3] = 0x10u;
    r->a[0] = 0x000C00DCu;
    return sGl_02C884(m, r);
}
