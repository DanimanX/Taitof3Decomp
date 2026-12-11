/* ROM 0x0688DC: initialize airborne enemy state (velocity from angle A4+0x41 via 009E5E/009E4E, speed from 0688BC table), update motion and draw via 028C52/068D1E. */
#include "gl_auto.h"

/* ROM 0x009E4E: D0 = ext.l(word at 0x9EF6 + (D0 & 0xFF)*2), A0 = 0x9EF6. */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00009EF6u;
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);
    r->a[0] = a0;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)idx * 2u);
    r->a[7] += 4u;
}

/* ROM 0x009E5E: D0 = ext.l(word at 0x9F76 + (D0 & 0xFF)*2), A0 = 0x9F76. */
static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00009F76u;
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);
    r->a[0] = a0;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)idx * 2u);
    r->a[7] += 4u;
}

int Gl_0688DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t d1b;
    uint16_t d0w;
    int32_t d0;

    /* 0x0688DC..0688F0 */
    wr16(m, a4 + 0x46u, 0x000Cu);
    wr32(m, a4 + 0x28u, 0x00000600u);
    wr32(m, a4 + 0x2Cu, 0x00000600u);
    wr16(m, a4 + 0x36u, 0x002Fu);

    /* 0x0688F6..0688FE */
    d1b = rd8(m, a4 + 0x41u);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    wr8(m, a4 + 0x38u, d1b);
    wr8(m, a4 + 0x39u, 0u);

    /* 0x068904..06890E */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d1b;
    push_long(m, r, 0x06890Cu);
    sGl_009E5E(m, r);
    wr32(m, a4 + 0x18u, (uint32_t)((int32_t)r->d[0] >> 5));

    /* 0x068912..06891C */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d1b;
    push_long(m, r, 0x06891Au);
    sGl_009E4E(m, r);
    wr32(m, a4 + 0x1Cu, (uint32_t)((int32_t)r->d[0] >> 5));

    /* 0x068920..06892C */
    wr32(m, a4 + 0x20u, 0u);
    wr16(m, a4 + 0x60u, 0u);
    wr16(m, a4 + 0x66u, 0u);
    wr16(m, a4 + 0x6Cu, 0u);

    /* 0x068930..06893A */
    d0w = rd16(m, a5 - 0x5CF0u);
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a4 + 0x6Eu, rd16(m, 0x000688BCu + (uint32_t)(int32_t)(int16_t)d0w * 2u));
    wr32(m, a4 + 4u, 0x00068942u);

    /* 0x068942 tst.w -$5ce4(a5) ; 0x068946 bne.w $689b2 */
    if (rd16(m, a5 - 0x5CE4u) != 0u) {
        /* 0x0689B2 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x06894A tst.l $10(a4) ; 0x06894E beq.w $689ba */
    if (rd32(m, a4 + 0x10u) == 0u) {
        /* 0x0689BA (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x068952..068974 */
    d0 = (int32_t)rd32(m, a4 + 0x18u);
    wr32(m, a4 + 0x18u, (uint32_t)(d0 - (d0 >> 5)));
    d0 = (int32_t)(0xFFFFFF80u - rd32(m, a4 + 0x1Cu)) >> 5; /* 0x06895C moveq #$80, d0 (= -128) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + (uint32_t)d0);
    d0 = (int32_t)(0xFFFFFF40u - rd32(m, a4 + 0x20u)) >> 5;
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + (uint32_t)d0);

    /* 0x068978..068996 */
    d0 = (int32_t)(rd32(m, a4 + 0x18u) + rd32(m, a5 - 0x294Cu));
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + (uint32_t)d0);
    d0 = (int32_t)rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0xCu, rd32(m, a4 + 0xCu) + (uint32_t)d0);
    d0 = (int32_t)rd32(m, a4 + 0x20u);
    int32_t z = (int32_t)rd32(m, a4 + 0x10u) + d0;
    if (z <= 0) z = 0;
    wr32(m, a4 + 0x10u, (uint32_t)z);
    r->d[0] = (uint32_t)d0;

    /* 0x06899A jsr $28c52.l */
    push_long(m, r, 0x0689A0u);
    if (Gl_028C52(m, r) < 0) return -1;

    /* 0x0689A0 jsr $68d1e(pc) */
    push_long(m, r, 0x0689A4u);
    if (Gl_068D1E(m, r) < 0) return -1;

    /* 0x0689A4 addi.w #$40, $66(a4) ; 0x0689AA andi.b #$7, $66(a4) */
    wr16(m, a4 + 0x66u, (uint16_t)(rd16(m, a4 + 0x66u) + 0x40u));
    wr8(m, a4 + 0x66u, (uint8_t)(rd8(m, a4 + 0x66u) & 7u));

    /* 0x0689B0 rts */
    r->a[7] += 4u;
    return 0;
}
