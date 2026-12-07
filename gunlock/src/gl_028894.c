/* ROM 0x028894: animate split/fade enemy boss effect and queue sprite entries */
#include "gl_auto.h"

static int sGl_sprite_emit_406b6a(const f3mem_t *m, f3regs_t *r, uint32_t handler)
{
    uint32_t a1 = rd32(m, r->a[5] - 0x199Cu);

    r->a[1] = a1;
    if (a1 >= 0x00406B6Au) {
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }
    wr16(m, r->a[5] - 0x1998u, (uint16_t)(rd16(m, r->a[5] - 0x1998u) + 1u));
    r->d[0] = (uint32_t)((int32_t)(r->d[0] - rd32(m, r->a[5] - 0x2968u)) >> 8);
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);
    wr16(m, a1, 0u);
    wr16(m, a1 + 2u, (uint16_t)r->d[4]);
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);
    wr16(m, a1 + 6u, (uint16_t)r->d[0]);
    wr16(m, a1 + 8u, (uint16_t)r->d[1]);
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);
    wr32(m, a1 + 12u, r->a[0]);
    wr32(m, a1 + 16u, handler);
    r->a[1] = a1 + 20u;
    wr32(m, r->a[5] - 0x199Cu, r->a[1]);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x02CFC4: append sprite entry with ROM handler 0x0325E4 to 0x406B6A list */
static int sGl_02CFC4(const f3mem_t *m, f3regs_t *r)
{
    return sGl_sprite_emit_406b6a(m, r, 0x000325E4u);
}

/* ROM 0x02CD84: append sprite entry with ROM handler 0x0326E4 to 0x406B6A list */
static int sGl_02CD84(const f3mem_t *m, f3regs_t *r)
{
    return sGl_sprite_emit_406b6a(m, r, 0x000326E4u);
}

int Gl_028894(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;
    uint16_t d0w;
    uint16_t d7w;
    uint16_t d5w;

    /* 0x028894 move.l $1c(a4),d0 ; add.l d0,$c(a4) */
    d0 = rd32(m, r->a[4] + 0x1Cu);
    wr32(m, r->a[4] + 0x0Cu, rd32(m, r->a[4] + 0x0Cu) + d0);

    /* 0x02889C..0x0288AE */
    d0w = 0x0240u;
    d7w = rd16(m, r->a[4] + 0x76u);
    d0w = (uint16_t)(d0w - d7w);
    d0w = (uint16_t)((int16_t)d0w >> 5);
    d7w = (uint16_t)(d7w + d0w);
    r->d[0] = set_word(d0, d0w);
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w >= 0x0100u) {
        /* 0x02885C clr.w (a4) ; rts */
        wr16(m, r->a[4], 0u);
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0288B0..0x0288B4 */
    wr16(m, r->a[4] + 0x76u, d7w);
    r->d[4] = set_word(r->d[4], d7w);

    /* 0x0288B6 tst.w -$7f62(a5) ; beq.b $288f8 */
    if (rd16(m, r->a[5] - 0x7F62u) != 0u) {
        /* 0x0288BC..0x0288F2 */
        r->d[7] = (uint32_t)((int32_t)(int16_t)d7w << 5);
        d5w = (uint16_t)((rd16(m, r->a[4] + 0x60u) + 1u) & 7u);
        r->d[5] = set_word(r->d[5], d5w);
        wr16(m, r->a[4] + 0x60u, d5w);
        r->d[3] = 8u;
        r->d[0] = rd32(m, r->a[4] + 8u) - r->d[7];
        r->d[1] = rd32(m, r->a[4] + 0x0Cu);
        r->a[0] = 0x000C02F0u;
        push_long(m, r, 0x000288E4u);
        sGl_02CFC4(m, r);

        r->d[0] = rd32(m, r->a[4] + 8u) + r->d[7];
        r->d[1] = rd32(m, r->a[4] + 0x0Cu);
        r->a[0] = 0x000C0320u;
        return sGl_02CFC4(m, r);
    }

    /* 0x0288F8..0x028906 */
    r->d[3] = 8u;
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 0x0Cu);
    r->a[0] = 0x000C02EAu;
    return sGl_02CD84(m, r);
}
