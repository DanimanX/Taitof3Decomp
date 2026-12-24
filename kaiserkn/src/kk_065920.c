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

/* ROM 0x096C5C: copy a length-prefixed command to the sound DPRAM ring. */
static void copy_sound_command(const f3mem_t *m, f3regs_t *r)
{
    uint32_t source = r->a[5] + 0x76A2u; /* 0x096C5C */
    uint16_t left = rd8(m, source); /* 0x096C60-0x096C62 */
    uint16_t index = (uint16_t)r->d[1];
    do {
        wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)index,
            rd8(m, source++)); /* 0x096C64, 0x096C6C */
        index = (index + 1u) & 0x3FFu; /* 0x096C70-0x096C72 */
    } while (--left != 0u); /* 0x096C68-0x096C76 */
    r->a[2] = source;
    r->d[0] = 0xFFFFu;
    r->d[1] = set_word(r->d[1], index);
    r->a[7] += 4u; /* 0x096C7A */
}

static void send_sound_command(const f3mem_t *m, f3regs_t *r, uint16_t command,
                               const uint8_t *args, uint32_t ret)
{
    uint32_t buffer = r->a[5] + 0x76A2u;
    wr16(m, buffer, command);
    for (unsigned i = 0; i < (command >> 8) - 2u; ++i)
        wr8(m, buffer + 2u + i, args[i]);
    push_long(m, r, ret);
    copy_sound_command(m, r);
}

/* 0x096DE8 (not run in this copy, not counted here: validated in another file): queue channel commands. */
static void start_channel_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t desc = r->a[0];
    uint8_t id = rd8(m, desc); /* 0x096DE8-0x096DEC */
    wr8(m, r->a[5] + 0x7622u + (id & 0x7Fu), id); /* 0x096DF0-0x096DF4 */
    send_sound_command(m, r, 0x0381u, (uint8_t[]){id}, 0x096E06u); /* 0x096DF8-0x096E02 */
    send_sound_command(m, r, 0x0486u, (uint8_t[]){id, rd8(m, desc + 1u)}, 0x096E18u); /* 0x096E06-0x096E14 */
    send_sound_command(m, r, 0x0488u, (uint8_t[]){id, rd8(m, desc + 2u)}, 0x096E2Au); /* 0x096E18-0x096E26 */
    r->a[7] += 4u; /* 0x096E2A */
}

/* 0x096D76 (not run in this copy, not counted here: validated in another file) */
static void start_sample(const f3mem_t *m, f3regs_t *r)
{
    uint8_t id = rd8(m, r->a[0]); /* 0x096D76-0x096D7A */
    uint8_t volume = rd8(m, r->a[0] + 1u);
    uint8_t slot = id & 0x7Fu;
    wr8(m, r->a[5] + 0x7622u + slot, id); /* 0x096D7C-0x096D80 or 0x096DA6-0x096DB2 */
    if (id & 0x80u) {
        send_sound_command(m, r, 0x0381u, (uint8_t[]){id}, 0x096DC2u); /* 0x096DB4-0x096DBE */
        send_sound_command(m, r, 0x0486u, (uint8_t[]){id, volume}, 0x096DD4u); /* 0x096DC2-0x096DD0 */
        send_sound_command(m, r, 0x0486u, (uint8_t[]){slot, volume}, 0x096DE6u); /* 0x096DD4-0x096DE2 */
    } else {
        send_sound_command(m, r, 0x0381u, (uint8_t[]){id}, 0x096D92u); /* 0x096D84-0x096D8E */
        send_sound_command(m, r, 0x0486u, (uint8_t[]){id, volume}, 0x096DA4u); /* 0x096D92-0x096DA0 */
    }
    r->a[7] += 4u; /* 0x096DA4 or 0x096DE6 */
}

/* 0x096EBC (not run in this copy, not counted here: validated in another file) */
static void copy_sound_bytes(const f3mem_t *m, f3regs_t *r)
{
    uint8_t count = rd8(m, r->a[0]++); /* 0x096EBC-0x096EC0 */
    uint16_t index = (uint16_t)r->d[1];
    for (unsigned i = 0; i < count; ++i) { /* 0x096ECC */
        wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)index,
            rd8(m, r->a[0]++)); /* 0x096EC2 */
        index = (index + 1u) & 0x3FFu; /* 0x096EC6-0x096EC8 */
    }
    r->d[1] = set_word(r->d[1], index);
    r->a[7] += 4u; /* 0x096ED0 */
}

/* ROM 0x096E2C: replace the active effect in a sound slot and set its lifetime. */
static void start_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t desc = r->a[0];
    uint8_t bank = rd8(m, desc); /* 0x096E2C-0x096E2E */
    uint8_t slot = rd8(m, desc + 2u); /* 0x096E36 */
    uint16_t index = (uint16_t)((bank - 1u) * 8u); /* 0x096E30-0x096E34 */
    index = (index & 0xFF00u) | (uint8_t)(index + slot); /* 0x096E36 */
    uint32_t timer = r->a[5] + 0x7C0Eu + (uint32_t)((int16_t)index * 2);
    uint32_t active = r->a[5] + 0x7BFFu + (uint32_t)(int32_t)(int16_t)index;
    push_long(m, r, timer); /* 0x096E3A */
    push_long(m, r, active); /* 0x096E40 */
    if (rd16(m, timer) != 0u && rd8(m, active) != 0u) /* 0x096E46-0x096E54 */
        send_sound_command(m, r, 0x058Fu, (uint8_t[]){bank, slot, rd8(m, active)},
                           0x096E6Au); /* 0x096E56-0x096E66 */
    send_sound_command(m, r, 0x068Du, (uint8_t[]){bank, slot, rd8(m, desc + 3u), rd8(m, desc + 4u)},
                       0x096E84u); /* 0x096E6A-0x096E80 */
    send_sound_command(m, r, 0x068Eu, (uint8_t[]){bank, slot, rd8(m, desc + 5u), rd8(m, desc + 1u)},
                       0x096E9Eu); /* 0x096E84-0x096E9A */
    wr8(m, rd32(m, r->a[7]), rd8(m, desc + 5u)); /* 0x096E9E-0x096EA0 */
    int16_t lifetime = (int8_t)rd8(m, desc + 6u); /* 0x096EA6-0x096EAE */
    if (lifetime >= 0)
        lifetime = (lifetime == 0 ? 1 : lifetime) * 60; /* 0x096EB0-0x096EB4 */
    wr16(m, rd32(m, r->a[7] + 4u), (uint16_t)lifetime); /* 0x096EA4, 0x096EB8 */
    r->a[7] += 12u; /* 0x096EBA rts after the two address pops */
}

/* ROM 0x096D0A: dispatch the countdown sound when sound playback is enabled. */
static int start_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (((rd8(m, a5 + 0x1398u) & 0x80u) == 0 &&
         (rd8(m, a5 + 0x3156u) & 0x40u) == 0) || /* 0x096D0A-0x096D18 */
        rd8(m, a5 + 0x13C6u) != 0u) { /* 0x096D1A-0x096D20 */
        r->a[7] += 4u;
        return 0;
    }
    save_registers(m, r, 3u, 3u); /* 0x096D22 */
    int16_t id = (int16_t)rd16(m, r->a[7] + 0x1Cu); /* 0x096D2C */
    if (rd8(m, a5 + 0x7620u) == 0u && id >= 0 &&
        id <= (int16_t)rd16(m, 0x10DCB8u)) { /* 0x096D26-0x096D3A */
        r->a[1] = 0xC00000u; /* 0x096D3C */
        r->d[1] = set_word(r->d[1], rd16(m, 0xC00480u) >> 1); /* 0x096D42-0x096D46 */
        r->a[0] = rd32(m, rd32(m, a5 + 0x761Cu) + (uint32_t)id * 4u); /* 0x096D48-0x096D4C */
        uint8_t type = rd8(m, r->a[0]++); /* 0x096D50-0x096D52 */
        r->d[0] = rd16(m, 0x096D6Cu + 2u * type); /* 0x096D54-0x096D5A */
        push_long(m, r, 0x096D60u); /* 0x096D5C */
        switch (r->d[0]) {
        case 0x0Au: start_sample(m, r); break;
        case 0x7Cu: start_channel_sound(m, r); break;
        case 0xC0u: start_effect(m, r); break;
        case 0x150u: copy_sound_bytes(m, r); break;
        case 0x166u: r->a[7] += 4u; break; /* 0x096ED2 rts */
        default: return -1;
        }
        wr16(m, 0xC00480u, (uint16_t)(r->d[1] * 2u)); /* 0x096D60-0x096D62 */
    }
    restore_registers(m, r, 3u, 3u); /* 0x096D66 */
    r->a[7] += 4u; /* 0x096D6A */
    return 0;
}

/* 0x096F16 (not run in this copy, not counted here: validated in another file) */
static void stop_sample(const f3mem_t *m, f3regs_t *r)
{
    uint8_t slot = rd8(m, r->a[0]) & 0x7Fu; /* 0x096F16-0x096F1A */
    uint32_t addr = r->a[5] + 0x7622u + slot; /* 0x096F1E */
    uint8_t id = rd8(m, addr); /* 0x096F22 */
    if (id != 0u) { /* 0x096F26 */
        wr8(m, addr, 0u); /* 0x096F28 */
        send_sound_command(m, r, 0x0486u, (uint8_t[]){id, 0u}, 0x096F3Eu); /* 0x096F2C-0x096F3A */
        send_sound_command(m, r, 0x0382u, (uint8_t[]){id}, 0x096F4Cu); /* 0x096F3E-0x096F48 */
    }
    r->a[7] += 4u; /* 0x096F4C */
}

/* ROM 0x096ED4: dispatch the matching sound stop command. */
static int stop_sound(const f3mem_t *m, f3regs_t *r)
{
    save_registers(m, r, 3u, 4u); /* 0x096ED4 */
    int16_t id = (int16_t)rd16(m, r->a[7] + 0x20u); /* 0x096ED8 */
    r->a[1] = 0xC00000u; /* 0x096EDC */
    r->d[1] = set_word(r->d[1], rd16(m, 0xC00480u) >> 1); /* 0x096EE2-0x096EE6 */
    r->a[0] = rd32(m, rd32(m, r->a[5] + 0x761Cu) + (uint32_t)(id * 4)); /* 0x096EE8-0x096EEC */
    uint8_t type = rd8(m, r->a[0]++); /* 0x096EF0-0x096EF2 */
    r->d[0] = rd16(m, 0x096F0Cu + 2u * type); /* 0x096EF4-0x096EFA */
    push_long(m, r, 0x096F00u); /* 0x096EFC */
    switch (r->d[0]) {
    case 0x0Au: stop_sample(m, r); break;
    case 0x42u:
        if (Kk_096F4E(m, r) != 0)
            return -1;
        break;
    case 0x7Eu: r->a[7] += 4u; break; /* 0x096F8A rts */
    default: return -1;
    }
    wr16(m, 0xC00480u, (uint16_t)(r->d[1] * 2u)); /* 0x096F00-0x096F02 */
    restore_registers(m, r, 3u, 4u); /* 0x096F06 */
    r->a[7] += 4u; /* 0x096F0A */
    return 0;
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
    if (start_sound(m, r) != 0)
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
        if (stop_sound(m, r) != 0)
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
    if (stop_sound(m, r) != 0)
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
    if (stop_sound(m, r) != 0)
        return -1;
    r->a[7] += 2u; /* 0x065AAE */
    return yield_frame(m, r, 0x065AB8u); /* 0x065AB0-0x065AB4 */
}
