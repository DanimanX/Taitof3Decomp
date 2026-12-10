/* ROM 0x089836: update the shot timer and spawn a projectile when the target is far enough away. */
#include "gl_auto.h"

/* ROM 0x009E4E / 0x009E5E: sign-extend a cosine or sine table entry. */
static void lookup_trig(const f3mem_t *m, f3regs_t *r, uint32_t table)
{
    /* 0x009E4E 0x009E52 0x009E56 0x009E5A 0x009E5C
     * 0x009E5E 0x009E62 0x009E66 0x009E6A 0x009E6C */
    r->a[0] = table;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, table + 2u * (uint8_t)r->d[0]);
    r->a[7] += 4u;
}

/* ROM 0x03A8EA: select the active player closest to the object. */
static int select_player(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t player1 = r->a[5] - 0x34ECu;
    const uint32_t player2 = r->a[5] - 0x33ECu;
    uint8_t active = rd8(m, r->a[5] - 0x34EEu);

    /* 0x03A8EA 0x03A8F0 0x03A8F4 0x03A8F6 0x03A8FA 0x03A8FC 0x03A900 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 12u);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | active;
    r->a[1] = (active & 2u) ? player2 : player1;
    if ((active & 3u) == 3u) {
        /* 0x03A902 0x03A906 0x03A90C 0x03A912 0x03A914 0x03A918 0x03A91E 0x03A924 0x03A926 0x03A928 */
        uint32_t x = r->d[0];
        uint32_t y = r->d[1];
        push_long(m, r, y);
        push_long(m, r, x);
        r->d[2] = rd32(m, player1 + 8u);
        r->d[3] = rd32(m, player1 + 12u);
        push_long(m, r, 0x03A912u);
        if (Gl_00B7B6(m, r))
            return -1;
        r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);
        r->d[0] = x;
        r->d[1] = y;
        r->a[7] += 8u;
        r->d[2] = rd32(m, player2 + 8u);
        r->d[3] = rd32(m, player2 + 12u);
        push_long(m, r, 0x03A924u);
        if (Gl_00B7B6(m, r))
            return -1;
        if ((uint16_t)r->d[1] > (uint16_t)r->d[4]) {
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);
            r->a[1] = player1;
        } else {
            r->a[1] = player2;
        }
    }
    /* 0x03A92A 0x03A92E 0x03A930 0x03A934 */
    r->a[7] += 4u;
    return 0;
}


/* ROM 0x03C61C: reserve an effect slot and attach it to the source position. */
static int allocate_effect(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t base = r->a[5];
    uint32_t slot;
    uint32_t step;
    uint8_t direction;
    uint32_t descriptor;
    uint32_t x;
    uint32_t y;

    /* 0x03C61C 0x03C620 0x03C622 0x03C628 0x03C62A 0x03C62E */
    if (rd16(m, base - 0x5CE4u) || (int32_t)r->d[1] <= -0x8000)
        goto unavailable;
    direction = (uint8_t)~rd8(m, base + 0x621Cu);
    wr8(m, base + 0x621Cu, direction);
    /* 0x03C630 0x03C634 0x03C636 0x03C638 0x03C63A 0x03C63E
     * 0x03C64A 0x03C64E 0x03C650 0x03C654 0x03C656 0x03C658 */
    slot = base + ((direction & 0x80u) ? 0x68BCu : 0x6220u);
    step = (direction & 0x80u) ? -0x24u : 0x24u;
    for (r->d[6] = 47u; (uint16_t)r->d[6] != 0xFFFFu; r->d[6] = set_word(r->d[6], r->d[6] - 1u), slot += step) {
        if (rd32(m, slot) & 0x80000000u)
            goto found;
    }
unavailable:
    /* 0x03C642 0x03C644 0x03C646 0x03C648 / 0x03C65C 0x03C65E 0x03C660 0x03C662 */
    r->a[1] = 0;
    r->a[7] += 8u;
    return 0;

found:
    /* 0x03C664 0x03C666 0x03C668 0x03C66A 0x03C66C 0x03C66E 0x03C670 0x03C676
     * 0x03C678 0x03C67C 0x03C67E 0x03C684 */
    push_long(m, r, r->a[0]);
    descriptor = 0x03CB80u + (int16_t)((r->d[4] >> 16) * 3u) * 4;
    wr16(m, slot + 8u, (uint16_t)rd32(m, descriptor));
    wr32(m, slot, rd32(m, descriptor + 4u));
    wr16(m, slot + 4u, rd16(m, rd32(m, descriptor + 8u)));
    r->a[7] += 4u;
    /* 0x03C686 0x03C68C 0x03C68E 0x03C690 0x03C692 0x03C696 0x03C698 0x03C69A
     * 0x03C69C 0x03C69E 0x03C6A2 0x03C6A6 0x03C6AA 0x03C6B0 0x03C6B4 0x03C6B6 */
    wr32(m, slot + 12u, r->d[0]);
    wr32(m, slot + 16u, r->d[1]);
    x = (uint32_t)((int32_t)(r->d[0] - rd32(m, r->a[0])) >> 8);
    y = (uint32_t)((int32_t)(r->d[1] - rd32(m, r->a[0] + 4u)) >> 8);
    r->d[2] = set_word(x, x - 8u);
    r->d[3] = set_word(y, y - 8u);
    wr16(m, slot + 0x1Cu, (uint16_t)r->d[2]);
    wr16(m, slot + 0x1Eu, (uint16_t)r->d[3]);
    wr32(m, slot + 0x20u, r->a[0]);
    wr16(m, slot + 6u, 6u);
    wr16(m, slot + 10u, 0);
    r->a[1] = slot;
    r->a[7] += 4u;
    return 1;
}

/* ROM 0x03C830: spawn a projectile at a specified angle. */
static int spawn_angled_shot(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03C830 */
    push_long(m, r, 0x03C834u);
    if (!allocate_effect(m, r))
        return 0;

    /* 0x03C834 0x03C838 0x03C83A 0x03C83E 0x03C844 0x03C848 */
    uint16_t index = ((r->d[4] & 3u) << 4) + rd16(m, r->a[5] - 0x5CF0u);
    r->d[4] = set_word(r->d[4], rd16(m, 0x03C59Cu + (int16_t)index * 2));
    if (rd8(m, r->a[5] - 0x34EFu)) {
        /* 0x03C84C through 0x03C878 */
        uint8_t angle = (uint8_t)r->d[5];
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | angle;
        for (unsigned i = 0; i < 2; ++i) {
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | angle;
            push_long(m, r, i ? 0x03C86Au : 0x03C856u);
            lookup_trig(m, r, i ? 0x009EF6u : 0x009F76u);
            uint32_t scaled = (uint32_t)((int16_t)r->d[4] * (int32_t)r->d[0]) << 6;
            r->d[0] = (uint32_t)(int32_t)(int16_t)(scaled >> 16);
            wr32(m, r->a[1] + 0x14u + i * 4u, r->d[0]);
        }
    } else {
        /* 0x03C87A 0x03C880 0x03C882 0x03C884 */
        wr32(m, r->a[1], 0xFFFFFFFFu);
        r->a[1] = 0;
    }
    r->a[7] += 4u;
    return 0;
}

int Gl_089836(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[4];
    /* 0x089836 0x08983A 0x08983C 0x089840 0x089844 0x089846 0x08984A */
    uint16_t step = (rd16(m, r->a[5] - 0x5CF0u) << 5) + 0x100u;
    uint16_t timer = rd16(m, object + 0xB0u) - step;
    r->d[0] = set_word(r->d[0], step);
    r->d[3] = set_word(r->d[3], timer);
    wr16(m, object + 0xB0u, timer);
    if (timer & 0x8000u) {
        /* 0x08984C 0x089852 0x089858 0x08985E 0x089864 0x08986A 0x08986E */
        wr16(m, object + 0xB0u, 0x1E00u);
        push_long(m, r, 0x089858u);
        if (select_player(m, r))
            return -1;
        r->d[0] = rd32(m, object + 8u);
        r->d[1] = rd32(m, object + 12u);
        r->d[2] = rd32(m, r->a[1] + 8u);
        r->d[3] = rd32(m, r->a[1] + 12u);
        push_long(m, r, 0x08986Au);
        if (Gl_00A6C2(m, r))
            return -1;
        if ((uint16_t)r->d[1] > 0x68u) {
            /* 0x089870 0x089872 0x089876 0x089878 0x08987C */
            uint8_t angle = (uint8_t)r->d[0];
            uint8_t jitter = (rd8(m, r->a[5] + 3u) << 4) + rd8(m, r->a[5] - 0x7F09u);
            r->d[5] = (r->d[5] & 0xFFFFFF00u) | angle;
            r->d[0] = rd32(m, object + 8u);
            r->d[1] = rd32(m, object + 12u);
            r->a[0] = object + 8u;
            if (jitter & 0x80u) {
                /* 0x08989E 0x0898A4 0x0898AA 0x0898AE */
                r->d[4] = 0x70001u;
                return Gl_03C6B8(m, r);
            }
            /* 0x08987E 0x089882 0x089886 0x089888 0x08988E 0x089894 0x089898 */
            r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(angle + (jitter & 0x3Fu) - 0x1Fu);
            r->d[4] = 0x70000u;
            return spawn_angled_shot(m, r);
        }
    }
    /* 0x0898B4 */
    r->a[7] += 4u;
    return 0;
}
