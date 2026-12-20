/* ROM 0x04CDBC: manage the palette backup, dimming, and restoration task. */
#include "kk_auto.h"

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint32_t resume)
{
    push_word(m, r, 1u);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x002CC2: enqueue a longword palette transfer and return its ticket in A0. */
static void queue_palette(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, ret);                                       /* 0x04D04C or 0x04D1A2 */
    push_long(m, r, r->a[1]);                                   /* 0x002C92..0x002C98 */
    push_long(m, r, r->a[0]);
    wr32(m, r->a[7] - 4u, 0x002CC4u);                           /* 0x002CC2 */
    uint32_t slot = r->a[5] - 0x28Cu;                           /* 0x002C9A */
    for (unsigned i = 0; i < 16; ++i, slot += 0x12u) {           /* 0x002C9E..0x002CAC */
        if (rd32(m, slot) != 0u)
            continue;
        wr32(m, slot + 6u, r->d[0]);                            /* 0x002C70 */
        wr32(m, slot + 10u, r->a[0]);                            /* 0x002C74 */
        wr32(m, slot + 14u, r->a[1]);                            /* 0x002C78 */
        wr32(m, r->a[7] - 4u, 0x002C80u);                       /* 0x002C7E */
        uint16_t ticket = rd16(m, r->a[5] - 0x16Cu) + 1u;        /* 0x002CAE..0x002CB4 */
        if (ticket == 0u)                                       /* 0x002CB6..0x002CB8 */
            ticket = 1u;
        wr16(m, r->a[5] - 0x16Cu, ticket);                      /* 0x002CBA */
        wr16(m, slot + 4u, ticket);                             /* 0x002CBE */
        wr32(m, slot, 0x002DB2u);                               /* 0x002CC6, 0x002C80 */
        r->a[0] = slot + 4u;
        r->d[1] = 0u;                                          /* 0x002C84 */
        r->a[7] += 12u;                                         /* 0x002C86..0x002C8A */
        return;
    }
    r->d[1] = 0xFFFFu;                                         /* 0x002C9E, 0x002CA8 */
    r->a[7] += 12u;                                             /* 0x002C8C..0x002C90 */
}

/* ROM 0x04D060: dispatch the six attenuation steps for the lower three color bytes. */
static int attenuate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    static const uint8_t first[] = {4, 3, 3, 2, 2, 2};
    static const uint8_t second[] = {8, 8, 1, 8, 2, 1};
    const uint16_t step = (uint16_t)r->d[6];                     /* 0x04D060..0x04D07C */
    if (step >= sizeof(first))
        return -1;

    push_long(m, r, ret);                                       /* 0x04CFA8, 0x04CFD4, 0x04D000, 0x04D01E */
    r->a[3] = r->a[0];                                          /* 0x04D080, 0x04D0B6, 0x04D0EC, 0x04D116, 0x04D14C, 0x04D176 */
    uint16_t count = (uint16_t)r->d[0];                          /* 0x04D082, 0x04D0B8, 0x04D0EE, 0x04D118, 0x04D14E, 0x04D178 */
    do {
        uint32_t rgb = rd32(m, r->a[2]);                        /* 0x04D084, 0x04D0BA, 0x04D0F0, 0x04D11A, 0x04D150, 0x04D17A */
        r->a[2] += 4u;
        for (unsigned i = 0; i < 3; ++i) {                     /* 0x04D086..0x04D0AA and parallel steps */
            const uint8_t component = (uint8_t)rgb;
            const uint8_t removed = component >> first[step];
            const uint8_t extra = removed >> second[step];
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | (second[step] == 8u ? removed : extra);
            rgb = (rgb & 0xFFFFFF00u) | (uint8_t)(component - removed - extra);
            if (i < 2)
                rgb = (rgb >> 8) | (rgb << 24);
        }
        r->d[1] = (rgb >> 16) | (rgb << 16);
        wr32(m, r->a[3], r->d[1]);                              /* 0x04D0AC, 0x04D0E2, 0x04D10C, 0x04D142, 0x04D16C, 0x04D196 */
        r->a[3] += 4u;
    } while (count-- != 0u);                                    /* 0x04D0AE, 0x04D0E4, 0x04D10E, 0x04D144, 0x04D16E, 0x04D198 */
    r->d[3] = set_word(r->d[3], count);
    r->d[0] &= 0xFFFFu;                                         /* 0x04D19C..0x04D1A0 */
    queue_palette(m, r, 0x04D1A6u);                             /* 0x04D1A2 */
    if (r->d[1] != 0u) {                                       /* 0x04D1A6 */
        yield_frame(m, r, 0x04D1B0u);                           /* 0x04D1A8..0x04D1AC */
        return 1;
    }
    r->a[7] += 4u;                                             /* 0x04D1B4 */
    return 0;
}

static int copy_palette(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                        uint32_t from, uint32_t to, uint16_t count)
{
    r->a[0] = from;
    r->a[1] = to;
    r->d[0] = set_word(r->d[0], count);
    push_long(m, r, ret);
    if (Kk_04D046(m, r) == 0)
        return 0;
    r->d[1] = 0xFFFFu;                                         /* 0x002C9E, 0x002CA8 */
    yield_frame(m, r, 0x04D05Au);                               /* 0x04D052..0x04D056 */
    return 1;
}

int Kk_04CDBC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t caller;
    int result;

    if (r->pc == 0x04CDBCu) {
        wr8(m, a5 + 0x5796u, 0u);                              /* 0x04CDBC */
        wr8(m, a5 + 0x5797u, 0u);                              /* 0x04CDC0 */
        goto idle;
    }
    r->a[7] += 2u;                                             /* discard the previous wait argument */
    switch (r->pc) {
    case 0x04CDCCu: goto request;
    case 0x04CDF0u: goto wait_after_lock;
    case 0x04CDFAu: goto load_mode_palette;
    case 0x04CE12u: goto first_upload;
    case 0x04CE2Cu: goto upload;
    case 0x04CE3Cu: goto wait_mode_palette;
    case 0x04CE4Au: goto backup_first;
    case 0x04CE6Cu: goto wait_backup_first;
    case 0x04CE92u: goto wait_backup_second;
    case 0x04CEE0u: goto hold_dimmed;
    case 0x04CF12u: goto wait_restore_first;
    case 0x04CF38u: goto wait_restore_second;
    case 0x04CFB8u: goto wait_dim_first;
    case 0x04CFE4u: goto wait_dim_second;
    case 0x04D032u: goto wait_both;
    case 0x04D05Au: goto retry_copy;
    case 0x04D1B0u: goto retry_attenuate;
    default: return -1;
    }

request:
    if (rd8(m, a5 + 0x5797u) == 0u)                             /* 0x04CDCE..0x04CDD2 */
        goto idle;
    wr8(m, a5 + 0x5796u, 0xFFu);                               /* 0x04CDD4 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x45ACu));          /* 0x04CDD8 */
    if ((uint16_t)r->d[0] == 9u || (uint16_t)r->d[0] == 11u) {    /* 0x04CDDC..0x04CDE6 */
        push_word(m, r, 9u);                                    /* 0x04CDE8 */
        push_long(m, r, 0x04CDF0u);                             /* 0x04CDEC */
        if (Kk_000B98(m, r) < 0) {
            r->a[7] += 8u;                                     /* 0x000B86 */
            wr16(m, r->a[7] + 4u, 1u);                         /* 0x000B8E */
            r->pc = 0x000A86u;                                  /* 0x000B94 */
            return 0;
        }
        r->a[7] += 2u;                                         /* 0x04CDF0 */
    }
wait_after_lock:
    return yield_frame(m, r, 0x04CDFAu);                        /* 0x04CDF2..0x04CDF6 */

load_mode_palette:
    if (rd16(m, a5 + 0x45ACu) != 9u)                            /* 0x04CDFC..0x04CE02 */
        goto backup_first;
    push_long(m, r, 0x04CE0Au);                                 /* 0x04CE04 */
    if (Kk_00276A(m, r) < 0)
        return -1;
    return yield_frame(m, r, 0x04CE12u);                        /* 0x04CE0A..0x04CE0E */

first_upload:
    r->d[0] = 0x0E60001Fu;                                     /* 0x04CE14 */
    r->a[0] = 0x04BBBCu;                                       /* 0x04CE1A */
upload:
    push_long(m, r, 0x04CE22u);                                 /* 0x04CE1E */
    if (Kk_0027FA(m, r) < 0)
        return -1;
    if (r->d[1] != 0u) {                                       /* 0x04CE22 */
        r->d[1] = 0xFFFFu;                                     /* 0x002C9E, 0x002CA8 */
        return yield_frame(m, r, 0x04CE2Cu);                    /* 0x04CE24..0x04CE28 */
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                /* 0x04CE30 */
    if ((uint16_t)r->d[0] != 0u)                                /* 0x04CE32 */
        goto yield_mode_palette;
    goto mode_palette_ready;
wait_mode_palette:
    if ((uint16_t)r->d[0] == rd16(m, r->a[0]))                   /* 0x04CE3E..0x04CE40 */
        goto yield_mode_palette;
mode_palette_ready:
    return yield_frame(m, r, 0x04CE4Au);                        /* 0x04CE42..0x04CE46 */
yield_mode_palette:
    return yield_frame(m, r, 0x04CE3Cu);                        /* 0x04CE34..0x04CE38 */

backup_first:
    if (copy_palette(m, r, 0x04CE60u, 0x443800u, 0x41AD50u, 0x1FFu)) /* 0x04CE4C..0x04CE5C */
        return 0;
after_backup_first:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                /* 0x04CE60 */
    if ((uint16_t)r->d[0] != 0u)                                /* 0x04CE62 */
        goto yield_backup_first;
    goto backup_second;
wait_backup_first:
    if ((uint16_t)r->d[0] == rd16(m, r->a[0]))                   /* 0x04CE6E..0x04CE70 */
        goto yield_backup_first;
backup_second:
    if (copy_palette(m, r, 0x04CE86u, 0x444800u, 0x41B550u, 0x17Fu)) /* 0x04CE72..0x04CE82 */
        return 0;
after_backup_second:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                /* 0x04CE86 */
    if ((uint16_t)r->d[0] != 0u)                                /* 0x04CE88 */
        goto yield_backup_second;
    goto backup_third;
wait_backup_second:
    if ((uint16_t)r->d[0] == rd16(m, r->a[0]))                   /* 0x04CE94..0x04CE96 */
        goto yield_backup_second;
backup_third:
    if (copy_palette(m, r, 0x04CEACu, 0x446C00u, 0x41BD50u, 0xFFu)) /* 0x04CE98..0x04CEA8 */
        return 0;
after_backup_third:
    r->a[4] = r->a[0];                                          /* 0x04CEAC */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4]));                /* 0x04CEAE */
    if (copy_palette(m, r, 0x04CEC4u, 0x447C00u, 0x41C150u, 0xFFu)) /* 0x04CEB0..0x04CEC0 */
        return 0;
after_backup_fourth:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                /* 0x04CEC4 */
    push_long(m, r, 0x04CECAu);                                 /* 0x04CEC6 */
    goto test_both;

hold_dimmed:
    if (rd8(m, a5 + 0x5797u) != 0u)                             /* 0x04CEE2..0x04CEE6 */
        goto yield_dimmed;
    r->d[6] = 4u;                                              /* 0x04CEE8 */
    goto brighten;

restore_first:
    if (copy_palette(m, r, 0x04CF06u, 0x41AD50u, 0x443800u, 0x1FFu)) /* 0x04CEF2..0x04CF02 */
        return 0;
after_restore_first:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                /* 0x04CF06 */
    if ((uint16_t)r->d[0] != 0u)                                /* 0x04CF08 */
        goto yield_restore_first;
    goto restore_second;
wait_restore_first:
    if ((uint16_t)r->d[0] == rd16(m, r->a[0]))                   /* 0x04CF14..0x04CF16 */
        goto yield_restore_first;
restore_second:
    if (copy_palette(m, r, 0x04CF2Cu, 0x41B550u, 0x444800u, 0x17Fu)) /* 0x04CF18..0x04CF28 */
        return 0;
after_restore_second:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                /* 0x04CF2C */
    if ((uint16_t)r->d[0] != 0u)                                /* 0x04CF2E */
        goto yield_restore_second;
    goto restore_third;
wait_restore_second:
    if ((uint16_t)r->d[0] == rd16(m, r->a[0]))                   /* 0x04CF3A..0x04CF3C */
        goto yield_restore_second;
restore_third:
    if (copy_palette(m, r, 0x04CF52u, 0x41BD50u, 0x446C00u, 0xFFu)) /* 0x04CF3E..0x04CF4E */
        return 0;
after_restore_third:
    r->a[4] = r->a[0];                                          /* 0x04CF52 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4]));                /* 0x04CF54 */
    if (copy_palette(m, r, 0x04CF6Au, 0x41C150u, 0x447C00u, 0xFFu)) /* 0x04CF56..0x04CF66 */
        return 0;
after_restore_fourth:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                /* 0x04CF6A */
    push_long(m, r, 0x04CF70u);                                 /* 0x04CF6C */
    goto test_both;
restore_done:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x45ACu));          /* 0x04CF70 */
    if ((uint16_t)r->d[0] == 9u || (uint16_t)r->d[0] == 11u) {    /* 0x04CF74..0x04CF7E */
        push_word(m, r, 9u);                                    /* 0x04CF80 */
        push_long(m, r, 0x04CF88u);                             /* 0x04CF84 */
        if (Kk_000BEA(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                         /* 0x04CF88 */
    }
    wr8(m, a5 + 0x5796u, 0u);                                  /* 0x04CF8A..0x04CF8E */
idle:
    return yield_frame(m, r, 0x04CDCCu);                        /* 0x04CDC4..0x04CDC8 */
yield_backup_first:
    return yield_frame(m, r, 0x04CE6Cu);                        /* 0x04CE64..0x04CE68 */
yield_backup_second:
    return yield_frame(m, r, 0x04CE92u);                        /* 0x04CE8A..0x04CE8E */
yield_dimmed:
    return yield_frame(m, r, 0x04CEE0u);                        /* 0x04CED8..0x04CEDC */
yield_restore_first:
    return yield_frame(m, r, 0x04CF12u);                        /* 0x04CF0A..0x04CF0E */
yield_restore_second:
    return yield_frame(m, r, 0x04CF38u);                        /* 0x04CF30..0x04CF34 */

dim_start:
    r->d[6] = 0u;                                              /* 0x04CECA */
dim:
    push_long(m, r, 0x04CED0u);                                 /* 0x04CECC */
    goto fade_first;
dim_next:
    r->d[6] = set_word(r->d[6], r->d[6] + 1u);                  /* 0x04CED0 */
    if ((uint16_t)r->d[6] <= 5u)                                /* 0x04CED2..0x04CED6 */
        goto dim;
    goto yield_dimmed;
brighten:
    push_long(m, r, 0x04CEEEu);                                 /* 0x04CEEA */
    goto fade_first;
brighten_next:
    r->d[6] = set_word(r->d[6], r->d[6] - 1u);                  /* 0x04CEEE */
    if ((uint16_t)r->d[6] != 0xFFFFu)
        goto brighten;
    goto restore_first;

fade_first:
    r->a[1] = 0x443800u; r->a[0] = 0x41C550u; r->a[2] = 0x41AD50u; /* 0x04CF92..0x04CF9E */
    r->d[0] = set_word(r->d[0], 0x1FFu);                         /* 0x04CFA4 */
    result = attenuate(m, r, 0x04CFACu);                         /* 0x04CFA8 */
    if (result != 0)
        return result < 0 ? -1 : 0;
after_dim_first:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                /* 0x04CFAC */
    if ((uint16_t)r->d[0] != 0u)                                /* 0x04CFAE */
        goto yield_dim_first;
    goto fade_second;
wait_dim_first:
    if ((uint16_t)r->d[0] == rd16(m, r->a[0]))                   /* 0x04CFBA..0x04CFBC */
        goto yield_dim_first;
fade_second:
    r->a[1] = 0x444800u; r->a[0] = 0x41C550u; r->a[2] = 0x41B550u; /* 0x04CFBE..0x04CFCA */
    r->d[0] = set_word(r->d[0], 0x17Fu);                         /* 0x04CFD0 */
    result = attenuate(m, r, 0x04CFD8u);                         /* 0x04CFD4 */
    if (result != 0)
        return result < 0 ? -1 : 0;
after_dim_second:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                /* 0x04CFD8 */
    if ((uint16_t)r->d[0] != 0u)                                /* 0x04CFDA */
        goto yield_dim_second;
    goto fade_third;
wait_dim_second:
    if ((uint16_t)r->d[0] == rd16(m, r->a[0]))                   /* 0x04CFE6..0x04CFE8 */
        goto yield_dim_second;
fade_third:
    r->a[1] = 0x446C00u; r->a[0] = 0x41C550u; r->a[2] = 0x41BD50u; /* 0x04CFEA..0x04CFF6 */
    r->d[0] = set_word(r->d[0], 0xFFu);                          /* 0x04CFFC */
    result = attenuate(m, r, 0x04D004u);                         /* 0x04D000 */
    if (result != 0)
        return result < 0 ? -1 : 0;
after_dim_third:
    r->a[4] = r->a[0];                                          /* 0x04D004 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4]));                /* 0x04D006 */
    r->a[1] = 0x447C00u; r->a[0] = 0x41C950u; r->a[2] = 0x41C150u; /* 0x04D008..0x04D014 */
    r->d[0] = set_word(r->d[0], 0xFFu);                          /* 0x04D01A */
    result = attenuate(m, r, 0x04D022u);                         /* 0x04D01E */
    if (result != 0)
        return result < 0 ? -1 : 0;
after_dim_fourth:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                /* 0x04D022 */
test_both:
    r->d[1] = set_word(r->d[1], r->d[0] | r->d[7]);              /* 0x04D024..0x04D026 */
    if ((uint16_t)r->d[1] == 0u)                                /* 0x04D028 */
        goto both_done;
    goto yield_both;
wait_both:
    if (((uint16_t)r->d[0] != 0u && (uint16_t)r->d[0] == rd16(m, r->a[0])) ||  /* 0x04D034..0x04D03A */
        ((uint16_t)r->d[7] != 0u && (uint16_t)r->d[7] == rd16(m, r->a[4])))   /* 0x04D03C..0x04D042 */
        goto yield_both;
both_done:
    caller = rd32(m, r->a[7]);                                  /* 0x04D044 */
    r->a[7] += 4u;
    switch (caller) {
    case 0x04CECAu: goto dim_start;
    case 0x04CF70u: goto restore_done;
    case 0x04CED0u: goto dim_next;
    case 0x04CEEEu: goto brighten_next;
    default: return -1;
    }
yield_dim_first:
    return yield_frame(m, r, 0x04CFB8u);                        /* 0x04CFB0..0x04CFB4 */
yield_dim_second:
    return yield_frame(m, r, 0x04CFE4u);                        /* 0x04CFDC..0x04CFE0 */
yield_both:
    return yield_frame(m, r, 0x04D032u);                        /* 0x04D02A..0x04D02E */

retry_copy:
    queue_palette(m, r, 0x04D050u);                             /* 0x04D05C, 0x04D04C */
    if (r->d[1] != 0u)                                         /* 0x04D050 */
        return yield_frame(m, r, 0x04D05Au);                    /* 0x04D052..0x04D056 */
    caller = rd32(m, r->a[7]);                                  /* 0x04D05E */
    r->a[7] += 4u;
    switch (caller) {
    case 0x04CE60u: goto after_backup_first;
    case 0x04CE86u: goto after_backup_second;
    case 0x04CEACu: goto after_backup_third;
    case 0x04CEC4u: goto after_backup_fourth;
    case 0x04CF06u: goto after_restore_first;
    case 0x04CF2Cu: goto after_restore_second;
    case 0x04CF52u: goto after_restore_third;
    case 0x04CF6Au: goto after_restore_fourth;
    default: return -1;
    }
retry_attenuate:
    queue_palette(m, r, 0x04D1A6u);                             /* 0x04D1B2, 0x04D1A2 */
    if (r->d[1] != 0u)                                         /* 0x04D1A6 */
        return yield_frame(m, r, 0x04D1B0u);                    /* 0x04D1A8..0x04D1AC */
    caller = rd32(m, r->a[7]);                                  /* 0x04D1B4 */
    r->a[7] += 4u;
    switch (caller) {
    case 0x04CFACu: goto after_dim_first;
    case 0x04CFD8u: goto after_dim_second;
    case 0x04D004u: goto after_dim_third;
    case 0x04D022u: goto after_dim_fourth;
    default: return -1;
    }
}
