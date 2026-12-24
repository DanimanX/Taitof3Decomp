/* ROM 0x065920: draw the countdown tilemap and update its sound cue between frames. */
#include "kk_auto.h"

static void save_registers(const f3mem_t *m, f3regs_t *r, unsigned data, unsigned addr)
{
    r->a[7] -= 4u * (data + addr);
    for (unsigned i = 0; i < data; ++i)
        wr32(m, r->a[7] + 4u * i, r->d[i]);
    for (unsigned i = 0; i < addr; ++i)
        wr32(m, r->a[7] + 4u * (data + i), r->a[i]);
}

static void restore_registers(const f3mem_t *m, f3regs_t *r, unsigned data, unsigned addr)
{
    for (unsigned i = 0; i < data; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    for (unsigned i = 0; i < addr; ++i)
        r->a[i] = rd32(m, r->a[7] + 4u * (data + i));
    r->a[7] += 4u * (data + addr);
}

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint32_t resume)
{
    push_word(m, r, 1u);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

static int draw_countdown_digit(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    push_long(m, r, 0x06595Cu); /* 0x065958 */
    if (Kk_065A40(m, r) != 0)
        return -1;

    uint16_t digit = rd16(m, a5 + 0x68C4u);
    r->d[0] = (uint16_t)(digit * 4u); /* 0x06595C, 0x065960-0x065966 */
    r->d[1] = 0u; /* 0x06595E */
    r->a[1] = rd16(m, 0x1FFFFEu) == 1u ? 0x065AEEu : 0x065B16u; /* 0x065968-0x065978 */
    save_registers(m, r, 8u, 4u); /* 0x06597E */
    restore_registers(m, r, 8u, 4u); /* 0x065982 */
    r->a[0] = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x065986 */
    r->a[1] = rd32(m, r->a[0]); /* 0x06598A */
    uint16_t width = rd8(m, r->a[0] + 4u); /* 0x06598C */
    r->d[5] = set_word(r->d[5], width); /* 0x065990 */
    uint16_t rows = rd8(m, r->a[0] + 5u); /* 0x065992 */
    r->d[3] = set_word(r->d[3], (digit & 0xFu) + 0x9D30u); /* 0x06599A-0x0659AC */
    r->d[6] = set_word(r->d[6], 0x9D00u); /* 0x0659A2-0x0659A6 */

    do {
        unsigned bit = 7u; /* 0x065996, 0x0659DE */
        for (unsigned column = 0; column <= width; ++column) { /* 0x0659D0 */
            uint32_t cell = r->a[1] - 2u * column; /* 0x0659B0, 0x0659C2 */
            wr16(m, cell, 0u); /* 0x0659B2 */
            if ((rd8(m, r->a[0] + 6u) >> bit) & 1u) /* 0x0659B8-0x0659BC */
                wr16(m, cell, (uint16_t)r->d[3]); /* 0x0659BE */
            if (bit-- == 0u) { /* 0x0659C4-0x0659C6 */
                bit = 7u; /* 0x0659CA */
                ++r->a[0]; /* 0x0659CE */
            }
        }
        r->a[1] -= 0x80u; /* 0x0659DA */
    } while (rows-- != 0u); /* 0x0659E2 */
    r->d[0] = width; /* 0x0659D4-0x0659D6 */
    r->d[1] = 0xFFFFu; /* 0x0659E2 */
    r->d[2] = set_word(r->d[2], 7u); /* 0x0659DE */
    r->d[4] = 0u; /* 0x0659D8 */
    return 0;
}

/* 0x000CFE (task termination leads to the scheduler at 0x000A92) */
static int end_task(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, ret);
    r->a[6] = rd32(m, 0x40E162u); /* 0x000CFE */
    wr16(m, r->a[6] - 2u, 0u); /* 0x000D04 */
    r->pc = 0x000A92u; /* 0x000D08 */
    return 0;
}

int Kk_065920(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t digit;

    switch (r->pc) {
    case 0x065920u:
        if (rd8(m, a5 - 0x7EF4u) == 0u) { /* 0x065920-0x065924 */
            wr8(m, a5 + 0x6316u, rd8(m, a5 + 0x6316u) | 8u); /* 0x065928 */
            return yield_frame(m, r, 0x065936u); /* 0x06592E-0x065932 */
        }
        break;
    case 0x065936u:
        r->a[7] += 2u; /* 0x065936 */
        return end_task(m, r, 0x06593Cu); /* 0x065938 */
    case 0x065A00u: goto resume_countdown;
    case 0x065A7Au: goto resume_final_wait;
    case 0x065AB8u:
        r->a[7] += 2u; /* 0x065AB8 */
        return end_task(m, r, 0x065ABEu); /* 0x065ABA */
    default: return -1;
    }

    wr16(m, a5 + 0x68C4u, 9u); /* 0x06593C */
    wr16(m, a5 + 0x68C6u, 0u); /* 0x065942 */
    push_long(m, r, 0x06594Cu); /* 0x065946 */
    if (Kk_065ABE(m, r) != 0)
        return -1;
next_digit:
    push_word(m, r, 0xBDu); /* 0x06594C */
    push_long(m, r, 0x065956u); /* 0x065950 */
    if (Kk_096D0A(m, r) != 0)
        return -1;
    r->a[7] += 2u; /* 0x065956 */
    if (draw_countdown_digit(m, r) != 0)
        return -1;
    digit = (uint16_t)(rd16(m, a5 + 0x68C4u) - 1u); /* 0x0659E6 */
    wr16(m, a5 + 0x68C4u, digit);
    r->d[7] = set_word(r->d[7], 0x5Fu); /* 0x0659EE or 0x065A6A */
    if (digit & 0x8000u) /* 0x0659EA */
        goto final_wait;
countdown_wait:
    push_long(m, r, 0x0659F8u); /* 0x0659F2 */
    if (Kk_065ABE(m, r) != 0)
        return -1;
    return yield_frame(m, r, 0x065A00u); /* 0x0659F8-0x0659FC */

resume_countdown:
    r->a[7] += 2u; /* 0x065A00 */
    if (rd8(m, a5 + 0x6317u) & 0x80u) { /* 0x065A02-0x065A08 */
        push_word(m, r, 0xBDu); /* 0x065A2A */
        push_long(m, r, 0x065A34u); /* 0x065A2E */
        if (Kk_096ED4(m, r) != 0)
            return -1;
        r->a[7] += 2u; /* 0x065A34 */
        wr8(m, a5 + 0x6317u, rd8(m, a5 + 0x6317u) & 0x7Fu); /* 0x065A36 */
        goto next_digit; /* 0x065A3C */
    }
    if (rd8(m, a5 + 0x631Au) & 4u) /* 0x065A0C-0x065A12 */
        goto finish;
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u)); /* 0x065A16 */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto countdown_wait;
    push_word(m, r, 0xBDu); /* 0x065A1A */
    push_long(m, r, 0x065A24u); /* 0x065A1E */
    if (Kk_096ED4(m, r) != 0)
        return -1;
    r->a[7] += 2u; /* 0x065A24 */
    goto next_digit; /* 0x065A26 */

final_wait:
    push_long(m, r, 0x065A72u); /* 0x065A6E */
    if (Kk_065ABE(m, r) != 0)
        return -1;
    return yield_frame(m, r, 0x065A7Au); /* 0x065A72-0x065A76 */

resume_final_wait:
    r->a[7] += 2u; /* 0x065A7A */
    if ((rd8(m, a5 + 0x6317u) & 0x80u) == 0) { /* 0x065A7C-0x065A82 */
        if (rd8(m, a5 + 0x6316u) & 0x20u) /* 0x065A86-0x065A8C */
            goto finish;
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u)); /* 0x065A90 */
        if ((uint16_t)r->d[7] != 0xFFFFu)
            goto final_wait;
    }
    wr8(m, a5 + 0x6316u, rd8(m, a5 + 0x6316u) | 8u); /* 0x065A94-0x065A9A */

finish:
    push_long(m, r, 0x065AA4u); /* 0x065A9E */
    if (Kk_0025DA(m, r) != 0)
        return -1;
    push_word(m, r, 0xBDu); /* 0x065AA4 */
    push_long(m, r, 0x065AAEu); /* 0x065AA8 */
    if (Kk_096ED4(m, r) != 0)
        return -1;
    r->a[7] += 2u; /* 0x065AAE */
    return yield_frame(m, r, 0x065AB8u); /* 0x065AB0-0x065AB4 */
}
