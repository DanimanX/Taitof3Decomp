/* ROM 0x06D142: advance trailing chain segments A4+0xA0[A4+0x78..] while their
 * spacing from the previous segment is >= 10, stopping when A4+0x78 == A4+0x80
 * and clearing bit 0 of A4+0x88. */
#include "gl_auto.h"

/* ROM 0x009E4E: signed 16-bit sine/cos table lookup (base 0x009EF6). */
static void sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009EF6u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009EF6u + 2u * (r->d[0] & 0xFFu));
    r->a[7] += 4u;
}

/* ROM 0x009E5E: signed 16-bit sine/cos table lookup (base 0x009F76). */
static void sub_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009F76u + 2u * (r->d[0] & 0xFFu));
    r->a[7] += 4u;
}

int Gl_06D142(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint16_t d0w = rd16(m, a4 + 0x78u);
    uint16_t d1w;
    uint32_t a3;

    /* 0x06D142..0x06D14A */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == rd16(m, a4 + 0x80u)) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x06D14C..0x06D152 */
    d1w = d0w;
    d0w = (uint16_t)(d0w + d0w + d1w);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    a3 = a4 + 0xA0u + (uint32_t)(int16_t)d0w * 4u;
    r->a[3] = a3;

    for (;;) {
        /* 0x06D158..0x06D170 */
        r->d[0] = rd32(m, a3 + 0u);
        r->d[1] = rd32(m, a3 + 4u);
        r->d[2] = rd32(m, a3 + 0xCu);
        r->d[3] = rd32(m, a3 + 0x10u);
        push_long(m, r, 0x0006D16Cu);
        Gl_00B7B6(m, r);
        if ((int16_t)(r->d[1] & 0xFFFFu) < 0x000A)
            break;

        /* 0x06D172..0x06D1A0 */
        uint8_t ang = (uint8_t)(rd8(m, a4 + 0x38u) + 0x80u);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ang;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;
        push_long(m, r, 0x0006D182u);
        sub_009E5E(m, r);
        r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * 10);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6) + rd32(m, a3 + 0u);
        wr32(m, a3 + 0xCu, r->d[0]);

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);
        push_long(m, r, 0x0006D196u);
        sub_009E4E(m, r);
        r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * 10);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6) + rd32(m, a3 + 4u);
        wr32(m, a3 + 0x10u, r->d[0]);

        /* 0x06D1A4..0x06D1BE */
        d0w = (uint16_t)(rd16(m, a4 + 0x78u) + 1u);
        wr16(m, a4 + 0x78u, d0w);
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == rd16(m, a4 + 0x80u)) {
            wr8(m, a4 + 0x88u, (uint8_t)(rd8(m, a4 + 0x88u) & ~1u));
            break;
        }
        a3 += 0xCu;
        r->a[3] = a3;
    }

    r->a[7] = sp + 4u;                              /* 0x06D1C0 rts */
    return 0;
}
