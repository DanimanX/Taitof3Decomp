/* ROM 0x004CD4: stop the round sound, update match progress, and prepare the next scene. */
/* DATA 0x052336-0x052375: palette of 32 colors, queued at 0x0569EC-0x0569F6 */
#include "kk_auto.h"

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint32_t resume)
{
    push_word(m, r, 1u);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                int (*routine)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return routine(m, r);
}

/* ROM 0x096C5C: copy a sound command into the DPRAM ring. */
static void copy_sound_command(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, ret);
    uint32_t source = r->a[5] + 0x76A2u; /* 0x096C5C */
    uint16_t count = rd8(m, source); /* 0x096C60-0x096C62 */
    uint16_t index = (uint16_t)r->d[1];
    do {
        wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)index,
            rd8(m, source++)); /* 0x096C64, 0x096C6C */
        index = (index + 1u) & 0x3FFu; /* 0x096C70-0x096C72 */
    } while (--count != 0u); /* 0x096C68-0x096C76 */
    r->d[1] = set_word(r->d[1], index);
    r->a[7] += 4u; /* 0x096C7A */
}

/* 0x096F16: clear an active sample and queue its two stop commands. */
static void stop_sample(const f3mem_t *m, f3regs_t *r)
{
    uint32_t slot = r->a[5] + 0x7622u + (rd8(m, r->a[0]) & 0x7Fu); /* 0x096F16-0x096F22 */
    uint8_t id = rd8(m, slot);
    if (id != 0u) { /* 0x096F26 */
        wr8(m, slot, 0u); /* 0x096F28 */
        uint32_t buffer = r->a[5] + 0x76A2u; /* 0x096F2C */
        wr16(m, buffer, 0x0486u); /* 0x096F30 */
        wr8(m, buffer + 2u, id); /* 0x096F34 */
        wr8(m, buffer + 3u, 0u); /* 0x096F36 */
        copy_sound_command(m, r, 0x096F3Eu); /* 0x096F3A */
        wr16(m, buffer, 0x0382u); /* 0x096F3E-0x096F42 */
        wr8(m, buffer + 2u, id); /* 0x096F46 */
        copy_sound_command(m, r, 0x096F4Cu); /* 0x096F48 */
    }
    r->a[7] += 4u; /* 0x096F4C */
}

/* ROM 0x096ED4: look up the current sound and dispatch its stop command. */
static int stop_sound(const f3mem_t *m, f3regs_t *r)
{
    for (int i = 3; i >= 0; --i) /* 0x096ED4 movem.l */
        push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);
    int16_t id = (int16_t)rd16(m, r->a[7] + 0x20u); /* 0x096ED8 */
    r->a[1] = 0xC00000u; /* 0x096EDC */
    r->d[1] = set_word(r->d[1], rd16(m, 0xC00480u) >> 1); /* 0x096EE2-0x096EE6 */
    r->a[0] = rd32(m, rd32(m, r->a[5] + 0x761Cu) + (uint32_t)(id * 4)); /* 0x096EE8-0x096EEC */
    uint8_t type = rd8(m, r->a[0]++); /* 0x096EF0-0x096EF2 */
    r->d[0] = rd16(m, 0x096F0Cu + 2u * type); /* 0x096EF4-0x096EFA */
    push_long(m, r, 0x096F00u); /* 0x096EFC */
    switch (r->d[0]) {
    case 0x0Au:
        stop_sample(m, r);
        break;
    case 0x42u:
        if (Kk_096F4E(m, r) != 0)
            return -1;
        break;
    case 0x7Eu:
        r->a[7] += 4u; /* 0x096F8A rts */
        break;
    default:
        return -1;
    }
    wr16(m, 0xC00480u, (uint16_t)(r->d[1] * 2u)); /* 0x096F00-0x096F02 */
    for (unsigned i = 0; i < 3; ++i) /* 0x096F06 movem.l */
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    for (unsigned i = 0; i < 4; ++i)
        r->a[i] = rd32(m, r->a[7] + 12u + 4u * i);
    r->a[7] += 32u; /* 0x096F06-0x096F0A */
    return 0;
}

static int report_player(const f3mem_t *m, f3regs_t *r, uint8_t player, uint32_t ret)
{
    push_word(m, r, rd16(m, r->a[5] + 0x13A6u)); /* move.w $13a6(a5),-(a7) */
    push_long(m, r, rd32(m, r->a[0] + 0xE0u)); /* move.l $e0(a0),-(a7) */
    r->a[7] -= 2u; /* move.b #player,-(a7) */
    wr8(m, r->a[7], player);
    int status = call(m, r, ret, Kk_0974E8);
    r->a[7] += 8u;
    return status;
}

/* ROM 0x064EEE: convert the palette index in D0 and preserve D0/D1/A0. */
static int queue_indexed_palette(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[0]); /* 0x064EEE movem.l */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    uint16_t index = (uint16_t)r->d[0];
    r->d[0] = (uint32_t)(uint16_t)((index << 4) | (index >> 12)) << 16; /* 0x064EF2-0x064EF4 */
    r->d[0] |= 0x1Fu; /* 0x064EF6 */
    if (call(m, r, 0x064F00u, Kk_0027FA) != 0) /* 0x064EFA */
        return -1;
    r->d[0] = rd32(m, r->a[7]); /* 0x064F00 movem.l */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 16u; /* 0x064F00-0x064F04 */
    return 0;
}

static int queue_palette(const f3mem_t *m, f3regs_t *r, uint32_t addr,
                         uint32_t range, uint32_t ret)
{
    r->a[0] = addr;
    r->d[0] = range;
    return call(m, r, ret, Kk_0027FA);
}

static uint32_t character_palette(const f3mem_t *m, uint32_t a5, unsigned offset)
{
    uint16_t index = (uint16_t)(rd16(m, a5 + 0x3222u + offset) << 7);
    if (rd16(m, a5 + 0x32BCu + offset) != 0u)
        index = (uint16_t)(index + 0x40u);
    return 0x051CB6u + (uint32_t)(int32_t)(int16_t)index;
}

/* 0x00A974: brighten the tilemap over 32 frames. */
static void brighten_tiles(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x626200u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x00A97C-0x00A982 */
    for (int row = 6; row >= 0; --row) { /* 0x00A986, 0x00A9D6 */
        for (int column = 15; column >= 0; --column, r->a[0] += 2u) { /* 0x00A988, 0x00A9B6-0x00A9B8 */
            if (column > (int16_t)r->d[3]) /* 0x00A98A-0x00A98C */
                continue;
            uint16_t tile = rd16(m, r->a[0]); /* 0x00A98E */
            r->d[1] = set_word(r->d[1], tile);
            if (tile == 0xFFFFu) /* 0x00A990-0x00A994 */
                continue;
            if (row == 6 && column > 7) { /* 0x00A996-0x00A9A0 */
                if (tile == 0x0FFFu) /* 0x00A9A2-0x00A9A6 */
                    continue;
                tile = (uint16_t)(tile + 0x0101u); /* 0x00A9A8 */
            } else {
                tile = (uint16_t)(tile + 0x1111u); /* 0x00A9B0 */
            }
            r->d[1] = set_word(r->d[1], tile);
            wr16(m, r->a[0], tile); /* 0x00A9AC, 0x00A9B4 */
        }
        for (int column = 15; column >= 0; --column, r->a[0] += 2u) { /* 0x00A9BC, 0x00A9D0-0x00A9D2 */
            if (column < (int16_t)r->d[4]) /* 0x00A9BE-0x00A9C0 */
                continue;
            uint16_t tile = rd16(m, r->a[0]); /* 0x00A9C2 */
            r->d[1] = set_word(r->d[1], tile);
            if (tile != 0xFFFFu) { /* 0x00A9C4-0x00A9C8 */
                tile = (uint16_t)(tile + 0x1111u); /* 0x00A9CA */
                r->d[1] = set_word(r->d[1], tile);
                wr16(m, r->a[0], tile); /* 0x00A9CE */
            }
        }
    }
    r->d[6] = 0xFFFFu;
    r->d[7] = 0xFFFFu;
}

/* 0x00262A: restore the playfield maps. */
static int reset_playfields(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t layer_return[] = {0x00262Eu, 0x002632u, 0x002636u, 0x00263Au};
    static const uint32_t character_return[] = {0x0024E8u, 0x002510u, 0x002538u, 0x00258Au};
    static const uint32_t fill_return[] = {0x00254Eu, 0x0025A0u};
    static const uint32_t mask_return[] = {0x00255Eu, 0x0025B0u};
    /* 0x0024D6, 0x0024FE, 0x002526, 0x002578 */
    for (unsigned layer = 0; layer < 4u; ++layer) {
        push_long(m, r, layer_return[layer]); /* 0x00262A-0x002636 */
        r->a[0] = 0x610000u + 0x1000u * layer;
        r->d[1] = 0x1000u;
        if (call(m, r, character_return[layer], Kk_001FC4) != 0)
            return -1;
        r->a[0] = 0x62A000u + 0x200u * layer;
        r->d[1] = 0x200u;
        r->d[0] = set_word(r->d[0], 0x3Fu);
        if (layer < 2u) {
            if (Kk_001FC6(m, r) != 0) /* 0x0024F8, 0x002520 */
                return -1;
            continue;
        }
        if (call(m, r, fill_return[layer - 2u], Kk_001FC6) != 0) /* 0x002548, 0x00259A */
            return -1;
        r->a[0] = 0x624000u + 0x200u * layer;
        push_long(m, r, mask_return[layer - 2u]); /* 0x00255A, 0x0025AC */
        r->d[0] = set_word(r->d[0], 0xFE00u); /* 0x0025CA */
        for (unsigned i = 0; i < 0x100u; ++i) { /* 0x0025CE-0x0025D4 */
            wr16(m, r->a[0], rd16(m, r->a[0]) & 0xFE00u);
            r->a[0] += 2u;
        }
        r->a[7] += 4u; /* 0x0025D8 */
        r->a[0] = 0x628000u + 0x200u * layer +
                  (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x00255E-0x002564, 0x0025B0-0x0025B6 */
        r->d[0] = set_word(r->d[0], 0x80u);
        r->d[1] = 0x1C0u;
        if (Kk_001FC6(m, r) != 0) /* 0x002572, 0x0025C4 */
            return -1;
    }
    if (call(m, r, 0x00263Eu, Kk_0025DA) != 0) /* 0x00263A */
        return -1;
    r->a[7] += 4u; /* 0x00263E bra $265c; rts */
    return 0;
}

int Kk_004CD4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t ret;
    uint8_t character, mode;
    uint16_t count, progress, offset;

    switch (r->pc) {
    case 0x053560u: goto L_053560;
    case 0x00A974u: goto L_00A974;
    case 0x004CF2u: r->pc = 0x004EE0u; return 0; /* 0x004CF2 */
    case 0x064EAEu:
    case 0x064EC2u:
    case 0x064ED6u: ret = r->pc; goto step_indexed_loop;
    case 0x053566u: goto L_053566;
    case 0x05356Au: goto L_05356A;
    case 0x004CD4u: break;
    case 0x004DE4u: goto resume_round;
    case 0x004E26u: goto resume_scene_reset;
    case 0x064EEAu: goto resume_indexed_palettes;
    case 0x0569BCu: goto resume_player_two_palette;
    case 0x0569EAu: goto resume_extra_palettes;
    case 0x056A14u: goto resume_more_palettes;
    case 0x056A3Eu: goto resume_last_palette;
    case 0x00A9E2u: goto resume_brightening;
    default: return -1;
    }

    r->a[7] += 2u; /* 0x004CD4 */
    push_word(m, r, rd16(m, a5 + 0x13ACu)); /* 0x004CD6 */
    if (call(m, r, 0x004CE0u, stop_sound) != 0) /* 0x004CDA */
        return -1;
    r->a[7] += 2u; /* 0x004CE0 */
    if ((int16_t)r->d[7] < 0) { /* 0x004CE2-0x004CE4 */
        if (rd8(m, a5 + 0x13CBu) != 0u) { /* 0x004CE6-0x004CEA */
            push_long(m, r, 0x004CF2u); /* 0x004CEC */
L_00A974:
            r->d[3] = 0u; /* 0x00A974 */
            r->d[4] = 15u; /* 0x00A976 */
            r->d[5] = set_word(r->d[5], 31u); /* 0x00A978 */
            goto brighten_frame;
        }
        if (rd8(m, a5 + 0x139Bu) == 0u && rd8(m, a5 + 0x32B1u) == 0u) /* 0x004CF6-0x004D00 */
            character = rd8(m, a5 + 0x32B4u); /* 0x004D02-0x004D06 */
        else if (rd8(m, a5 + 0x139Cu) == 0u && rd8(m, a5 + 0x34B1u) == 0u) /* 0x004D08-0x004D12 */
            character = rd8(m, a5 + 0x34B4u); /* 0x004D14 */
        else
            goto update_players;
        r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)character); /* 0x004D18 */
        r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x45BCu)); /* 0x004D1A */
        r->d[1] |= 1u << (r->d[0] & 31u); /* 0x004D1E */
        wr16(m, a5 + 0x45BCu, (uint16_t)r->d[1]); /* 0x004D20 */
        count = (uint16_t)(rd16(m, a5 + 0x13A6u) + 1u); /* 0x004D24 */
        wr16(m, a5 + 0x13A6u, count);
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a5 + 0x13BCu) + 1u)); /* 0x004D28-0x004D2C */
        progress = (uint16_t)(rd16(m, a5 + 0x13BEu) + (uint16_t)r->d[0]); /* 0x004D2E */
        wr16(m, a5 + 0x13BEu, progress);
        if ((int16_t)count <= 4) { /* 0x004D32-0x004D38 */
            progress = (uint16_t)(progress + 3u); /* 0x004D3A */
            wr16(m, a5 + 0x13BEu, progress);
        }
        if ((int16_t)progress > 31) { /* 0x004D3E-0x004D44 */
            progress = 31u;
            wr16(m, a5 + 0x13BEu, progress); /* 0x004D46 */
        }
        wr16(m, a5 + 0x13C0u, progress); /* 0x004D4C */
    }

update_players:
    if (rd8(m, a5 + 0x139Bu) != 0u) { /* 0x004D52-0x004D56 */
        r->a[0] = a5 + 0x31CCu; /* 0x004D58 */
        if (rd8(m, r->a[0] + 0xE5u) == 0u) { /* 0x004D5C-0x004D60 */
            wr8(m, r->a[0] + 0xE9u, 0xFFu); /* 0x004D6E */
            wr16(m, r->a[0] + 0xE6u, 0u); /* 0x004D72 */
            wr8(m, a5 + 0x139Bu, 0u); /* 0x004D76 */
            if (report_player(m, r, 0u, 0x004D8Cu) != 0) /* 0x004D7A-0x004D8C */
                return -1;
            wr8(m, a5 + 0x13C9u, 0xFFu); /* 0x004D8E */
            wr8(m, a5 + 0x139Eu, 0xFFu); /* 0x004D92 */
        } else if (rd8(m, a5 + 0x139Cu) != 0u) { /* 0x004D62-0x004D66 */
            wr16(m, r->a[0] + 0xE6u, (uint16_t)(rd16(m, r->a[0] + 0xE6u) + 1u)); /* 0x004D68-0x004D6C */
        }
    }
    if (rd8(m, a5 + 0x139Cu) != 0u) { /* 0x004D96-0x004D9A */
        r->a[0] = a5 + 0x33CCu; /* 0x004D9C */
        if (rd8(m, r->a[0] + 0xE5u) == 0u) { /* 0x004DA0-0x004DA4 */
            wr8(m, r->a[0] + 0xE9u, 0xFFu); /* 0x004DB2 */
            wr16(m, r->a[0] + 0xE6u, 0u); /* 0x004DB6 */
            wr8(m, a5 + 0x139Cu, 0u); /* 0x004DBA */
            if (report_player(m, r, 1u, 0x004DD0u) != 0) /* 0x004DBE-0x004DD0 */
                return -1;
            wr8(m, a5 + 0x13CAu, 0xFFu); /* 0x004DD2 */
            wr8(m, a5 + 0x13A0u, 0xFFu); /* 0x004DD6 */
        } else if (rd8(m, a5 + 0x139Eu) != 0u) { /* 0x004DA6-0x004DAA */
            wr16(m, r->a[0] + 0xE6u, (uint16_t)(rd16(m, r->a[0] + 0xE6u) + 1u)); /* 0x004DAC-0x004DB0 */
        }
    }
    wr8(m, a5 + 0x13CCu, 0u); /* 0x004DDA */
    push_long(m, r, 0x004DE4u); /* 0x004DDE */

    /* ROM 0x0534E2: initialize stage flags and install the inter-round palette. */
    wr16(m, a5 - 0x1E96u, 0u); /* 0x0534E2 */
    wr8(m, a5 + 0x6316u, 0u); /* 0x0534E6 */
    wr8(m, a5 + 0x6317u, 0u); /* 0x0534EA */
    wr8(m, a5 + 0x6318u, 0u); /* 0x0534EE */
    wr8(m, a5 + 0x631Au, 0u); /* 0x0534F2 */
    wr16(m, a5 + 0x6364u, 0u); /* 0x0534F6 */
    wr8(m, a5 + 0x6316u, 4u); /* 0x0534FA */
    r->a[2] = a5 + 0x31CCu; /* 0x053500 */
    r->a[3] = a5 + 0x33CCu; /* 0x053504 */
    offset = 0u; /* 0x053508 */
    if ((rd8(m, r->a[2] + 2u) & 0x80u) == 0) { /* 0x05350A-0x05350E */
        offset += 0x18u; /* 0x053512 */
        if ((rd8(m, r->a[3] + 2u) & 0x80u) == 0) /* 0x053516-0x05351A */
            offset += 0x18u; /* 0x05351E */
    }
    if (rd8(m, r->a[2] + 0xE5u) == 0u) { /* 0x053522-0x053526 */
        offset += 8u; /* 0x05352A */
        if (rd8(m, r->a[3] + 0xE5u) == 0u) /* 0x05352C-0x053530 */
            offset += 8u; /* 0x053534 */
    }
    r->d[0] = offset;
    r->a[1] = 0x053610u; /* 0x053536 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + offset)); /* 0x05353A */
    wr8(m, a5 + 0x631Bu, (uint8_t)r->d[1]); /* 0x05353E */
    mode = (uint8_t)r->d[1];
    if (rd16(m, a5 + 0x45ACu) == 11u && (mode == 2u || mode == 3u)) { /* 0x053542-0x053558 */
        r->pc = 0x053AD2u; /* the no-contest ends go on in the end of match task, Kk_053964 */
        return 0;
    }
    push_long(m, r, r->a[1]); /* 0x05355C movem.l */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
L_053560:
    push_long(m, r, 0x053566u); /* 0x053560 */

    /* ROM 0x064E96: upload the first group of inter-round palettes. */
    r->a[0] = 0x064C44u; /* 0x064E96 */
    r->d[0] = set_word(r->d[0], 0x38u); /* 0x064E9A */
    r->d[1] = set_word(r->d[1], 7u); /* 0x064E9E */
indexed_palettes:
    if (call(m, r, 0x064EA6u, queue_indexed_palette) != 0) /* 0x064EA2 */
        return -1;
    ret = 0x064EAEu;
    goto indexed_wait;

resume_indexed_palettes:
    r->a[7] += 2u; /* 0x064EEA */
    ret = rd32(m, r->a[7]); /* 0x064EEC rts */
    r->a[7] += 4u;
    if (ret != 0x064EAEu && ret != 0x064EC2u && ret != 0x064ED6u) { /* called from another place */
        r->pc = ret;
        return 0;
    }
    goto step_indexed_loop;

next_indexed_wait:
    ret = 0x064EC2u;
    goto indexed_wait;
last_indexed_wait:
    ret = 0x064ED6u;
indexed_wait:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 2u)); /* 0x064EA6, 0x064EBA, 0x064ECE */
    push_long(m, r, ret); /* 0x064EA8, 0x064EBC, 0x064ED0 */
    /* ROM 0x064EDC: yield when D1.w is 4. */
    if ((uint16_t)r->d[1] == 4u) /* 0x064EDC-0x064EE0 */
        return yield_frame(m, r, 0x064EEAu); /* 0x064EE2-0x064EE6 */
    r->a[7] += 4u; /* 0x064EEC */
step_indexed_loop:
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u)); /* 0x064EAE, 0x064EC2, 0x064ED6 */
    switch (ret) {
    case 0x064EAEu:
        if ((uint16_t)r->d[1] != 0xFFFFu)
            goto indexed_palettes;
        r->d[0] = set_word(r->d[0], 0x1C0u); /* 0x064EB2 */
        r->d[1] = set_word(r->d[1], 7u); /* 0x064EB6 */
        goto next_indexed_wait;
    case 0x064EC2u:
        if ((uint16_t)r->d[1] != 0xFFFFu)
            goto next_indexed_wait;
        r->d[0] = set_word(r->d[0], 0x28u); /* 0x064EC6 */
        r->d[1] = set_word(r->d[1], 7u); /* 0x064ECA */
        goto last_indexed_wait;
    case 0x064ED6u:
        if ((uint16_t)r->d[1] != 0xFFFFu)
            goto last_indexed_wait;
        break;
    default: return -1;
    }
    ret = rd32(m, r->a[7]); /* 0x064EDA rts */
    r->a[7] += 4u;
    if (ret != 0x053566u) { /* called from another place */
        r->pc = ret;
        return 0;
    }
L_053566:
    push_long(m, r, 0x05356Au); /* 0x053566 */

    /* ROM 0x056990: queue player and scene palettes, with waits between batches. */
    if (queue_palette(m, r, character_palette(m, a5, 0u), 0x03A0001Fu, 0x0569B4u) != 0) /* 0x056990-0x0569AE */
        return -1;
    return yield_frame(m, r, 0x0569BCu); /* 0x0569B4-0x0569B8 */

resume_player_two_palette:
    r->a[7] += 2u; /* 0x0569BC */
    if (queue_palette(m, r, character_palette(m, a5, 0x200u), 0x03C0001Fu, 0x0569E2u) != 0) /* 0x0569BE-0x0569DC */
        return -1;
    return yield_frame(m, r, 0x0569EAu); /* 0x0569E2-0x0569E6 */
resume_extra_palettes:
    r->a[7] += 2u; /* 0x0569EA */
    if (queue_palette(m, r, 0x052336u, 0x0660001Fu, 0x0569FCu) != 0 || /* 0x0569EC-0x0569F6 */
        queue_palette(m, r, 0x052376u, 0x0700001Fu, 0x056A0Cu) != 0) /* 0x0569FC-0x056A06 */
        return -1;
    return yield_frame(m, r, 0x056A14u); /* 0x056A0C-0x056A10 */
resume_more_palettes:
    r->a[7] += 2u; /* 0x056A14 */
    if (queue_palette(m, r, 0x0523B6u, 0x0680001Fu, 0x056A26u) != 0 || /* 0x056A16-0x056A20 */
        queue_palette(m, r, 0x0523FAu, 0x1180001Fu, 0x056A36u) != 0) /* 0x056A26-0x056A30 */
        return -1;
    return yield_frame(m, r, 0x056A3Eu); /* 0x056A36-0x056A3A */
resume_last_palette:
    r->a[7] += 2u; /* 0x056A3E */
    if (queue_palette(m, r, 0x05247Au, 0x1C20001Fu, 0x056A50u) != 0) /* 0x056A40-0x056A4A */
        return -1;
    r->a[7] += 4u; /* 0x056A50 rts */
L_05356A:
    if (call(m, r, 0x05356Eu, Kk_055450) != 0) /* 0x05356A */
        return -1;
    r->d[0] = rd32(m, r->a[7]); /* 0x05356E movem.l */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->pc = 0x053572u; /* capture boundary before the stage-specific task dispatch */
    return 0;

brighten_frame:
    brighten_tiles(m, r);
    return yield_frame(m, r, 0x00A9E2u); /* 0x00A9DA-0x00A9DE */
resume_brightening:
    r->a[7] += 2u; /* 0x00A9E2 */
    if ((uint16_t)r->d[4] != 0u) { /* 0x00A9E4-0x00A9E6 */
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + 1u)); /* 0x00A9E8 */
        r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u)); /* 0x00A9EA */
    }
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u)); /* 0x00A9EC */
    if ((uint16_t)r->d[5] != 0xFFFFu)
        goto brighten_frame;
    r->pc = rd32(m, r->a[7]); /* 0x00A9F0 rts */
    r->a[7] += 4u;
    if (r->pc == 0x004CF2u)
        r->pc = 0x004EE0u; /* 0x004CF2 */
    return 0;

resume_round:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (uint8_t)(rd8(m, a5 + 0x139Fu) + rd8(m, a5 + 0x13A1u)); /* 0x004DE4-0x004DE8 */
    if ((uint8_t)r->d[0] == 0u) { /* 0x004DEC */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) |
                  (uint8_t)(rd8(m, a5 + 0x139Bu) + rd8(m, a5 + 0x139Cu)); /* 0x004E30-0x004E34 */
        if ((uint8_t)r->d[0] == 0u) { /* 0x004E38 */
            r->pc = 0x004EE0u;
        } else {
            r->a[0] = a5 + 0x31CCu; /* 0x004E3C */
            r->pc = 0x004E40u;
        }
        return 0;
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (uint8_t)(rd8(m, a5 + 0x139Bu) + rd8(m, a5 + 0x139Cu)); /* 0x004DEE-0x004DF2 */
    if ((uint8_t)r->d[0] == 0u || rd8(m, a5 + 0x13CCu) != 0u) { /* 0x004DF6-0x004DFE */
        r->pc = 0x00474Eu;
        return 0;
    }
    if (call(m, r, 0x004E06u, Kk_0026BA) != 0 || /* 0x004E02 */
        call(m, r, 0x004E0Au, reset_playfields) != 0) /* 0x004E06 */
        return -1;
    push_word(m, r, 0x11u); /* 0x004E0A */
    if (call(m, r, 0x004E12u, Kk_000B98) != 0) /* 0x004E0E */
        return -1;
    r->a[7] += 2u; /* 0x004E12 */
    push_word(m, r, 0x12u); /* 0x004E14 */
    if (call(m, r, 0x004E1Cu, Kk_000B98) != 0) /* 0x004E18 */
        return -1;
    r->a[7] += 2u; /* 0x004E1C */
    return yield_frame(m, r, 0x004E26u); /* 0x004E1E-0x004E22 */

resume_scene_reset:
    r->a[7] += 2u; /* 0x004E26 */
    if (call(m, r, 0x004E2Cu, Kk_0055B2) != 0) /* 0x004E28 */
        return -1;
    r->pc = 0x004714u; /* 0x004E2C */
    return 0;
}
