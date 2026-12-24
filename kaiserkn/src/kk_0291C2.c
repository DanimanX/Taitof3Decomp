/* ROM 0x0291C2: initialize and animate the attract-mode tilemap, then end its task. */
#include "kk_auto.h"

static int render_and_yield(const f3mem_t *m, f3regs_t *r,
                            uint32_t return_pc, uint32_t resume_pc)
{
    push_long(m, r, return_pc);
    if (Kk_029374(m, r) < 0)
        return -1;
    push_word(m, r, 1u);
    push_long(m, r, resume_pc);
    r->pc = 0x000A86u;
    return 0;
}

static void ease_position(const f3mem_t *m, f3regs_t *r, uint32_t addr,
                          uint32_t target, unsigned shift)
{
    const uint32_t position = rd32(m, addr);
    r->d[0] = (uint32_t)((int32_t)(target - position) >> shift);
    wr32(m, addr, position + r->d[0]);
}

int Kk_0291C2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t base = r->a[5];
    const uint32_t x = r->a[6] - 0x20u;
    const uint32_t y = r->a[6] - 0x1Cu;

    switch (r->pc) {
    case 0x0291C2u: {
        /* 0x0291C2 link.w a6,#-$20 */
        push_long(m, r, r->a[6]);
        r->a[6] = r->a[7];
        r->a[7] -= 0x20u;

        /* 0x0291C6, 0x0291CC, 0x0291D2, 0x0291D6, 0x0291D8 */
        const int16_t offset = rd16(m, base - 0x7EF8u);
        r->a[0] = 0x624400u + offset;
        r->a[1] = 0x625000u + offset;
        /* 0x0291DA, 0x0291DC, 0x0291DE, 0x0291E2, 0x0291E6, 0x0291E8, 0x0291EA */
        r->d[0] = 0;
        for (unsigned i = 0; i < 0x70u; ++i) {
            wr32(m, r->a[0] + 0x800u, 0u);
            wr32(m, r->a[1] + 0x800u, 0u);
            wr32(m, r->a[0], 0u);
            r->a[0] += 4u;
            wr32(m, r->a[1], 0u);
            r->a[1] += 4u;
        }
        r->d[1] = 0xFFFFu;

        /* 0x0291EE, 0x0291F2, 0x0291F6, 0x0291FA */
        wr8(m, base + 0x40EFu, 0u);
        push_word(m, r, 0x14u);
        push_long(m, r, 0x0291FAu);
        if (Kk_000BEA(m, r) < 0)
            return -1;
        r->a[7] += 2u;
        /* 0x0291FC, 0x029200 */
        push_word(m, r, 1u);
        push_long(m, r, 0x029204u);
        r->pc = 0x000A86u;
        return 0;
    }
    case 0x029204u:
        /* 0x029204, 0x029206, 0x02920C, 0x029212, 0x029216 */
        r->a[7] += 2u;
        wr16(m, base + 0x40E8u, 0xB106u);
        r->d[0] = 0x0EC0001Fu;
        r->a[0] = 0x028960u;
        push_long(m, r, 0x02921Au);
        if (Kk_0027FA(m, r) < 0)
            return -1;
        /* 0x02921A, 0x029222, 0x02922A, 0x029230, 0x029234, 0x029238 */
        wr32(m, x, 0x10000u);
        wr32(m, y, 0x10000u);
        wr16(m, r->a[6] - 0x14u, 0xFFA8u);
        wr16(m, r->a[6] - 0x12u, 0u);
        wr16(m, r->a[6] - 0x10u, 0u);
        wr8(m, r->a[6] - 0x0Bu, 0u);
        /* 0x02923C, 0x029240 */
        push_word(m, r, 1u);
        push_long(m, r, 0x029244u);
        r->pc = 0x000A86u;
        return 0;

    case 0x029244u:
        /* 0x029244, 0x029246 */
        r->a[7] += 2u;
        r->d[7] = 7;
        goto approach;

    case 0x029274u:
        /* 0x029274, 0x029276 */
        r->a[7] += 2u;
        r->d[7] = set_word(r->d[7], (uint16_t)r->d[7] - 1u);
        if ((uint16_t)r->d[7] != 0xFFFFu)
            goto approach;
        /* 0x02927A */
        r->d[7] = 0xFu;
        goto widen;

    case 0x0292A8u:
        /* 0x0292A8, 0x0292AA */
        r->a[7] += 2u;
        r->d[7] = set_word(r->d[7], (uint16_t)r->d[7] - 1u);
        if ((uint16_t)r->d[7] != 0xFFFFu)
            goto widen;
        /* 0x0292AE */
        r->d[7] = set_word(r->d[7], 0xB3u);
        goto drift;

    case 0x0292CEu:
        /* 0x0292CE, 0x0292D0 */
        r->a[7] += 2u;
        r->d[7] = set_word(r->d[7], (uint16_t)r->d[7] - 1u);
        if ((uint16_t)r->d[7] != 0xFFFFu)
            goto drift;
        /* 0x0292D4, 0x0292DA */
        r->d[6] = 0x4000u;
        r->d[7] = 0x3Bu;
        goto brake;

    case 0x0292F6u:
        /* 0x0292F6, 0x0292F8 */
        r->a[7] += 2u;
        r->d[7] = set_word(r->d[7], (uint16_t)r->d[7] - 1u);
        if ((uint16_t)r->d[7] != 0xFFFFu)
            goto brake;
        /* 0x0292FC, 0x029302, 0x029308, 0x02930C, 0x029310 */
        r->d[0] = 0x0EC0001Fu;
        r->d[1] = 0x08100020u;
        r->a[0] = 0x0288E0u;
        push_long(m, r, 0x029310u);
        if (Kk_0028AA(m, r) < 0)
            return -1;
        r->d[7] = 7;
        goto shrink;

    case 0x029332u:
        /* 0x029332, 0x029334 */
        r->a[7] += 2u;
        r->d[7] = set_word(r->d[7], (uint16_t)r->d[7] - 1u);
        if ((uint16_t)r->d[7] != 0xFFFFu)
            goto shrink;
        /* 0x029338 */
        r->d[7] = 7;
        goto withdraw;

    case 0x02935Cu:
        /* 0x02935C, 0x02935E */
        r->a[7] += 2u;
        goto withdraw;

    case 0x02936Eu:
        goto end_task;

    default:
        return -1;
    }

approach:
    /* 0x029248, 0x02924E, 0x029252, 0x029254, 0x029258, 0x02925E, 0x029262, 0x029264 */
    ease_position(m, r, x, 0x300000u, 4);
    ease_position(m, r, y, 0xC00000u, 3);
    /* 0x029268, 0x02926C, 0x029270 */
    return render_and_yield(m, r, 0x02926Cu, 0x029274u);

widen:
    /* 0x02927C, 0x029282, 0x029286, 0x029288, 0x02928C, 0x029292, 0x029296, 0x029298 */
    ease_position(m, r, x, 0x1000000u, 4);
    ease_position(m, r, y, 0x380000u, 3);
    /* 0x02929C, 0x0292A0, 0x0292A4 */
    return render_and_yield(m, r, 0x0292A0u, 0x0292A8u);

drift:
    /* 0x0292B2, 0x0292BA, 0x0292C2, 0x0292C6, 0x0292CA */
    wr32(m, x, rd32(m, x) + 0x4000u);
    wr32(m, y, rd32(m, y) + 0x4000u);
    return render_and_yield(m, r, 0x0292C6u, 0x0292CEu);

brake:
    /* 0x0292DC, 0x0292E2, 0x0292E6, 0x0292EA, 0x0292EE, 0x0292F2 */
    r->d[6] -= 0x100u;
    wr32(m, x, rd32(m, x) + r->d[6]);
    wr32(m, y, rd32(m, y) + r->d[6]);
    return render_and_yield(m, r, 0x0292EEu, 0x0292F6u);

shrink:
    /* 0x029312, 0x029316, 0x029318, 0x02931C, 0x029320, 0x029322 */
    r->d[0] = (uint32_t)((int32_t)rd32(m, x) >> 2);
    wr32(m, x, rd32(m, x) - r->d[0]);
    r->d[0] = (uint32_t)((int32_t)rd32(m, y) >> 2);
    wr32(m, y, rd32(m, y) - r->d[0]);
    /* 0x029326, 0x02932A, 0x02932E */
    return render_and_yield(m, r, 0x02932Au, 0x029332u);

withdraw:
    /* 0x02933A, 0x029340, 0x029344, 0x029348, 0x02934C */
    r->d[6] = 0x200000u;
    wr32(m, x, rd32(m, x) + r->d[6]);
    wr32(m, y, rd32(m, y) + r->d[6]);
    wr8(m, r->a[6] - 0x0Bu, 0u);
    push_long(m, r, 0x029350u);
    if (Kk_029374(m, r) < 0)
        return -1;
    /* 0x029350, 0x029352 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[7] - 1u);
    if ((int16_t)r->d[7] >= 0) {
        /* 0x029354, 0x029358 */
        push_word(m, r, 1u);
        push_long(m, r, 0x02935Cu);
        r->pc = 0x000A86u;
        return 0;
    }

    /* 0x029360, 0x029366, 0x02936A */
    wr8(m, base + 0x40E8u, rd8(m, base + 0x40E8u) & 0xDFu);
    push_word(m, r, 0x14u);
    push_long(m, r, 0x02936Eu);
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0)
        return -1;
    if (r->pc == 0x000A86u)                 /* 0x000B8E, 0x000B94: the slot of this task is free, it gives the frame back for good */
        return 0;

end_task:
    /* 0x02936E, 0x029370 */
    r->a[7] += 2u;
    push_long(m, r, 0x029374u);
    r->pc = 0x000CFEu;
    return 0;
}
