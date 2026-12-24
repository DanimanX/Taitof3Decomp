/* ROM 0x04F898: drive the character-select background and palette transitions. */
#include "kk_auto.h"

static int yield_frames(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

static int has_free_slot(const f3mem_t *m, uint32_t addr, unsigned stride, unsigned count)
{
    for (unsigned i = 0; i < count; ++i, addr += stride)
        if (rd32(m, addr) == 0)
            return 1;
    return 0;
}

/* ROM 0x04F87C: wait up to 240 frames for the active palette slot ID to change. */
static int wait_for_palette(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, ret);
    /* 0x04F87C, 0x04F880, 0x04F882 */
    const uint16_t id = rd16(m, r->a[1]);
    r->d[3] = set_word(r->d[3], 0xF0u);
    r->d[2] = set_word(r->d[2], id);
    if (id == 0) {
        /* 0x04F896 not counted: impossible, A1 points to the id that 0x0028F6 has just stored, which is never 0 */
        r->a[7] += 4u; return 0;
    }
    /* 0x04F884, 0x04F888 */
    yield_frames(m, r, 1u, 0x04F88Cu);
    return 1;
}

/* The backdrop fill at 0x04F92E..0x04F940 and the two cleanup fills at 0x04FA4C..0x04FA76. */
static void fill_scanlines(const f3mem_t *m, f3regs_t *r, uint32_t addr, uint16_t value)
{
    addr += (int16_t)rd16(m, r->a[5] - 0x7EF8u);
    for (unsigned i = 0; i < 0x60u; ++i, addr += 2u)
        wr16(m, addr, value);
    r->a[0] = addr;
    r->d[0] = set_word(r->d[0], value);
    r->d[1] = 0xFFFFu;
}

int Kk_04F898(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t base = r->a[5];

    switch (r->pc) {
    case 0x04F570u: goto L_04F570;
    case 0x04F994u:
    case 0x04F9E0u: goto fade_in;
    case 0x04F9BAu: goto fade_out;
    case 0x04FA00u: goto clear_background;
    case 0x04F898u: {
        /* 0x04F898, 0x04F89C, 0x04F89E, 0x04F8A0 */
        r->a[0] = base + 0x5EA8u;
        for (unsigned i = 0; i < 0x30u; ++i, r->a[0] += 2u)
            wr16(m, r->a[0], 0u);

        /* 0x04F8A4, 0x04F8A8, 0x04F8AE, 0x04F8B0 */
        const uint16_t selection = rd16(m, base + 0x45ACu);
        r->d[0] = selection;
        r->a[4] = rd32(m, 0x04F5B6u + (int16_t)selection * 4);
        const uint16_t palette = rd16(m, r->a[4]);
        r->d[7] = set_word(r->d[7], palette);
        if ((int16_t)palette < 0)
            goto inactive;

        /* 0x04F8B4, 0x04F8B8, 0x04F8BC, 0x04F8C0, 0x04F8C2, 0x04F8C4 */
        uint16_t count = rd16(m, r->a[4] + 2u);
        r->a[1] = r->a[4] + 4u + (int16_t)count * 2;
        r->a[0] = base + 0x5EA8u;
        do {
            r->a[1] -= 2u;
            wr16(m, r->a[0], rd16(m, r->a[1]));
            r->a[0] += 2u;
        } while (--count != 0u);

        /* 0x04F8C8, 0x04F8CC, 0x04F8CE, 0x04F8D2, 0x04F8D4, 0x04F8D6 */
        const uint16_t scale = rd16(m, base + 0x56B4u);
        r->d[1] = set_word(r->d[1], scale);
        if (scale == 0)
            return -1; /* Divide exception (not counted: a zero divide is an endless trap of the game). */
        const uint32_t dividend = (uint32_t)(uint16_t)(scale - 0x1000u) << 16;
        const uint32_t quotient = dividend / scale;
        /* 0x04F8D8, 0x04F8DC, 0x04F8E0, 0x04F8E4 */
        const uint16_t zoom = quotient <= 0xFFFFu ? (quotient & 0xFF00u) | 0x80u : 0x80u;
        wr16(m, base + 0x5EA6u, zoom);
        wr16(m, base + 0x5EA4u, palette);
        wr8(m, base + 0x5F08u, 0u);
        /* 0x04F8E8, 0x04F8EA, 0x04F8EC, 0x04F8F2, 0x04F8F8, 0x04F8FC */
        r->a[0] = 0x04F308u + (int16_t)(uint16_t)(palette << 6);
        r->d[0] = 0x13A0001Fu;
        return yield_frames(m, r, 1u, 0x04F900u);
    }
    case 0x04F578u:
        r->a[7] += 2u;                                                 /* 0x04F578 addq.l #2,a7; 0x04F57A bra $4f570 */
        goto inactive;

    case 0x04F900u:
        /* 0x04F900, 0x04F902, 0x04F906 */
        r->a[7] += 2u;
        push_long(m, r, 0x04F906u);
        if (Kk_0027FA(m, r) < 0)
            return -1;
        if (r->d[1] != 0)
            return yield_frames(m, r, 1u, 0x04F900u); /* 0x04F8F8, 0x04F8FC */
        return yield_frames(m, r, 1u, 0x04F910u); /* 0x04F908, 0x04F90C */

    case 0x04F910u:
        /* 0x04F910, 0x04F912, 0x04F916 */
        r->a[7] += 2u;
        if (rd8(m, base + 0x5F08u) == 0)
            return yield_frames(m, r, 1u, 0x04F910u); /* 0x04F908, 0x04F90C */
        /* 0x04F918, 0x04F91E, 0x04F922 */
        r->d[0] = 0x0760001Fu;
        return yield_frames(m, r, 1u, 0x04F926u);

    case 0x04F926u: {
        /* 0x04F926, 0x04F928, 0x04F92C */
        r->a[7] += 2u;
        const int ready = has_free_slot(m, base - 0x028Cu, 0x12u, 16u);
        push_long(m, r, 0x04F92Cu);
        if (Kk_002812(m, r) < 0)
            return -1;
        if (!ready)
            return yield_frames(m, r, 1u, 0x04F926u); /* 0x04F91E, 0x04F922 */
        /* 0x04F92E..0x04F940, 0x04F944, 0x04F948 */
        fill_scanlines(m, r, 0x628000u, rd16(m, base + 0x5EA6u));
        return yield_frames(m, r, 8u, 0x04F94Cu);
    }
    case 0x04F94Cu:
        /* 0x04F94C, 0x04F94E, 0x04F954, 0x04F958 */
        r->a[7] += 2u;
        push_long(m, r, 0x04FA7Eu);
        push_word(m, r, 0x53u);
        push_long(m, r, 0x04F95Cu);
        if (Kk_000CD2(m, r) < 0)
            goto scheduler_yield;
        goto start_second_task;

    case 0x000CDAu: {
        /* 0x000CDA: resume task creation if stopping the old slot yielded. */
        r->a[7] += 2u;
        const uint32_t ret = rd32(m, r->a[7]);
        if (Kk_000CDC(m, r) < 0)
            return -1;
        switch (ret) {
        case 0x04F95Cu:
            goto start_second_task;
        case 0x04F96Cu:
            goto first_fade;
        default:
            return -1;
        }
    }

    case 0x04F988u:
        /* 0x04F988, 0x04F98A, 0x04F98E, 0x04F990 */
        r->a[7] += 2u;
        push_long(m, r, 0x04F98Eu);
        if (Kk_0028AA(m, r) < 0)
            return -1;
        if (r->a[1] == base - 0x1E30u + 8u * 0x19Au)
            return yield_frames(m, r, 1u, 0x04F988u); /* 0x04F980, 0x04F984 */
        if (wait_for_palette(m, r, 0x04F994u))
            return 0;
        /* not counted: impossible, wait_for_palette always waits */
        goto fade_in;

    case 0x04F9A8u:
        /* 0x04F9A8, 0x04F9AA, 0x04F9AE, 0x04F9B0, 0x04F9B4, 0x04F9B6 */
        r->a[7] += 2u;
        if (rd8(m, base + 0x5F08u) == 0)
            goto final_fade;
        push_long(m, r, 0x04F9B4u);
        if (Kk_0028AA(m, r) < 0)
            return -1;
        if (r->a[1] == base - 0x1E30u + 8u * 0x19Au)
            return yield_frames(m, r, 1u, 0x04F9A8u); /* 0x04F9A0, 0x04F9A4 */
        if (wait_for_palette(m, r, 0x04F9BAu))
            return 0;
        /* not counted: impossible, wait_for_palette always waits */
        goto fade_out;

    case 0x04F9CEu:
        /* 0x04F9CE, 0x04F9D0, 0x04F9D4, 0x04F9D6, 0x04F9DA, 0x04F9DC, 0x04F9E0 */
        r->a[7] += 2u;
        if (rd8(m, base + 0x5F08u) == 0)
            goto final_fade;
        push_long(m, r, 0x04F9DAu);
        if (Kk_0028AA(m, r) < 0)
            return -1;
        if (r->a[1] == base - 0x1E30u + 8u * 0x19Au)
            return yield_frames(m, r, 1u, 0x04F9CEu); /* 0x04F9C6, 0x04F9CA */
        if (wait_for_palette(m, r, 0x04F9E0u))
            return 0;
        /* not counted: impossible, wait_for_palette always waits */
        goto fade_in;

    case 0x04F9F4u:
        /* 0x04F9F4, 0x04F9F6, 0x04F9FA, 0x04F9FC */
        r->a[7] += 2u;
        push_long(m, r, 0x04F9FAu);
        if (Kk_0028AA(m, r) < 0)
            return -1;
        if (r->a[1] == base - 0x1E30u + 8u * 0x19Au)
            return yield_frames(m, r, 1u, 0x04F9F4u); /* 0x04F9EC, 0x04F9F0 */
        if (wait_for_palette(m, r, 0x04FA00u))
            return 0;
        /* not counted: impossible, wait_for_palette always waits */
        goto clear_background;

    case 0x04F88Cu: {
        /* 0x04F88C, 0x04F88E, 0x04F890, 0x04F892, 0x04F894 */
        r->a[7] += 2u;
        if (rd16(m, r->a[1]) == (uint16_t)r->d[2]) {
            const uint16_t remaining = (uint16_t)r->d[3] - 1u;
            r->d[3] = set_word(r->d[3], remaining);
            if (remaining != 0)
                return yield_frames(m, r, 1u, 0x04F88Cu); /* 0x04F884, 0x04F888 */
        }
        /* 0x04F896 */
        const uint32_t ret = rd32(m, r->a[7]);
        r->a[7] += 4u;
        switch (ret) {
        case 0x04F994u:
        case 0x04F9E0u:
            goto fade_in;
        case 0x04F9BAu:
            goto fade_out;
        case 0x04FA00u:
            goto clear_background;
        default: /* called from another place */
            r->pc = ret;
            return 0;
        }
    }

    case 0x04FA36u:
        goto stop_first_task;
    case 0x04FA40u:
        goto finish_stopping;

    case 0x04FA4Au:
        /* 0x04FA4A, 0x04FA4C..0x04FA76, 0x04FA7A */
        r->a[7] += 2u;
        fill_scanlines(m, r, 0x628000u, 0x80u);
        fill_scanlines(m, r, 0x62A000u, 0x3Eu);
        push_long(m, r, 0x04FA7Eu);
        r->pc = 0x000CFEu;
        return 0;

    default:
        return -1;
    }

inactive:
L_04F570:
    return yield_frames(m, r, 1u, 0x04F578u);                          /* 0x04F570 move.w #1,-(a7); 0x04F574 jsr $a86.w */

start_second_task:
    /* 0x04F95C, 0x04F95E, 0x04F964, 0x04F968, 0x04F96C */
    r->a[7] += 6u;
    push_long(m, r, 0x04FB94u);
    push_word(m, r, 0x54u);
    push_long(m, r, 0x04F96Cu);
    if (Kk_000CD2(m, r) < 0)
        goto scheduler_yield;

first_fade:
    /* 0x04F96C */
    r->a[7] += 6u;
    /* 0x04F96E, 0x04F974, 0x04F97A, 0x04F980, 0x04F984 */
    r->a[0] = 0x0A2EC0u;
    r->d[0] = 0x0760001Fu;
    r->d[1] = 0xFF040004u;
    return yield_frames(m, r, 1u, 0x04F988u);

fade_in:
    /* 0x04F994, 0x04F99A, 0x04F9A0, 0x04F9A4 */
    r->d[0] = 0x8760001Fu;
    r->d[1] = 0x10040003u;
    return yield_frames(m, r, 1u, 0x04F9A8u);

fade_out:
    /* 0x04F9BA, 0x04F9C0, 0x04F9C6, 0x04F9CA */
    r->d[0] = 0x0760001Fu;
    r->d[1] = 0xFF040003u;
    return yield_frames(m, r, 1u, 0x04F9CEu);

final_fade:
    /* 0x04F9E2, 0x04F9E8, 0x04F9EC, 0x04F9F0 */
    r->d[1] = 0xFF060002u;
    r->d[0] |= 0x80000000u;
    return yield_frames(m, r, 1u, 0x04F9F4u);

clear_background:
    /* 0x04FA00, 0x04FA06, 0x04FA0A, 0x04FA0C */
    for (uint32_t addr = 0x610380u; addr != 0x610000u;)
        wr32(m, addr -= 4u, 0u);
    /* 0x04FA10, 0x04FA16, 0x04FA1A, 0x04FA1E, 0x04FA20, 0x04FA24, 0x04FA28, 0x04FA2A */
    r->a[0] = 0x62B000u + (int16_t)rd16(m, base - 0x7EF8u);
    for (unsigned i = 0; i < 0xE0u; ++i, r->a[0] += 2u) {
        uint16_t tile = (rd16(m, r->a[0]) & 0x3FFFu) | 0x4000u;
        r->d[0] = set_word(r->d[0], tile);
        wr16(m, r->a[0], tile);
    }
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    /* 0x04FA2E, 0x04FA32 */
    push_word(m, r, 0x54u);
    push_long(m, r, 0x04FA36u);
    if (Kk_000B56(m, r) < 0)
        goto scheduler_yield;

stop_first_task:
    /* 0x04FA36, 0x04FA38, 0x04FA3C */
    r->a[7] += 2u;
    push_word(m, r, 0x53u);
    push_long(m, r, 0x04FA40u);
    if (Kk_000B56(m, r) < 0)
        goto scheduler_yield;

finish_stopping:
    /* 0x04FA40, 0x04FA42, 0x04FA46 */
    r->a[7] += 2u;
    return yield_frames(m, r, 1u, 0x04FA4Au);

scheduler_yield:
    /* 0x000B94 */
    r->pc = 0x000A86u;
    return 0;
}
