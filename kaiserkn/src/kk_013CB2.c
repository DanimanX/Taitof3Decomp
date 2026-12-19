/* ROM 0x013CB2: dispatch the grounded or aerial attack, including the throw check. */
#include "kk_auto.h"

/* ROM 0x007A58: check whether the grounded opponent can be thrown. */
static int check_ground_throw(const f3mem_t *m, f3regs_t *r)
{
    uint32_t fighter = r->a[2];
    uint32_t target = rd32(m, fighter + 0x6Cu);                /* 0x007A58 */
    uint8_t flags = rd8(m, target);
    r->a[3] = target;
    if ((flags & 0x80u) ||                                    /* 0x007A5C..0x007A62 */
        ((flags & 0x10u) && rd16(m, target + 0x1Au)) ||      /* 0x007A64..0x007A70 */
        ((uint16_t)r->d[1] != 3u && (rd8(m, target + 1u) & 4u)) || /* 0x007A72..0x007A7E */
        (flags & 4u) || rd16(m, target + 0xA6u))             /* 0x007A80..0x007A8C */
        goto reject;

    uint16_t mode = (uint16_t)r->d[1];
    if ((int16_t)mode < 2) {                                 /* 0x007A8E..0x007A90, 0x007AC8..0x007ACC */
        uint8_t direction = (uint8_t)(~rd8(m, fighter + 0x67u) & 0xFu);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | direction;       /* 0x007A92..0x007A98, 0x007ACE..0x007AD4 */
        if (direction != 4u && direction != 8u)              /* 0x007A9C..0x007AA6, 0x007AD8..0x007AE2 */
            goto reject;
    }
    uint8_t facing;
    if (mode == 0u) {
        facing = (uint8_t)r->d[1] == 8u;                     /* 0x007AA0..0x007AA6 */
    } else {
        uint16_t dx = rd16(m, fighter + 4u) - rd16(m, target + 4u);
        r->d[2] = set_word(r->d[2], dx);                     /* 0x007AE6..0x007AEA */
        facing = (int16_t)dx >= 0;                           /* 0x007AEE */
    }
    wr8(m, fighter + 0xCu, (rd8(m, fighter + 0xCu) & 0xFEu) | facing); /* 0x007AA8 / 0x007AB8 / 0x007AF0 */
    wr8(m, target + 0x84u, (rd8(m, target + 0x84u) & 0xFEu) | (facing ^ 1u)); /* 0x007AAE / 0x007ABE / 0x007AF6 */

    push_word(m, r, rd16(m, target + 0x14u));                 /* 0x007B4A */
    push_long(m, r, 0x007B52u);                              /* 0x007B4E */
    if (Kk_000B98(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x007B52 */
    push_word(m, r, 0x10u);                                  /* 0x007B54 */
    push_long(m, r, 0x007B5Cu);                              /* 0x007B58 */
    if (Kk_000B56(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x007B5C */
    wr8(m, fighter + 2u, rd8(m, fighter + 2u) & 0xEFu);      /* 0x007B5E */
    wr16(m, target + 0x12u, 0x10u);                          /* 0x007B64 */
    if (rd16(m, target + 0x14u) != 6u)                       /* 0x007B6A..0x007B70 */
        wr16(m, target + 0x12u, 0x12u);                      /* 0x007B72 */
    uint32_t scripts = rd32(m, 0x08B250u + (uint32_t)((int16_t)r->d[0] * 4)); /* 0x007B76..0x007B7C */
    uint16_t character = rd16(m, target + 0x56u);             /* 0x007B80 */
    r->d[0] = set_word(r->d[0], character);
    r->a[1] = rd32(m, scripts + (uint32_t)((int16_t)character * 4)); /* 0x007B84 */
    r->a[7] += 4u;                                          /* 0x007B88 */
    return 0;

reject:
    r->d[0] = UINT32_MAX;                                   /* 0x007A54 */
    r->a[7] += 4u;                                          /* 0x007A56 */
    return 0;
}

static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t next)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, next);
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_013CB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t fighter = r->a[2];
    int airborne = (rd8(m, fighter) & 0x80u) != 0;            /* 0x013CB2..0x013CB8, 0x013FBC..0x013FBE */
    if (airborne) {
        push_long(m, r, 0x013FC6u);                          /* 0x013FC2 */
        if (Kk_0074EE(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x013CC0u);                          /* 0x013CBC */
        if (Kk_006A32(m, r) < 0)
            return -1;
    }
    uint8_t flags = rd8(m, fighter + 1u);
    if (flags & 0x20u) {                                    /* 0x013CC0..0x013CC6 / 0x013FC6..0x013FCC */
        wr8(m, fighter + 1u, flags & 0xDFu);                 /* 0x013CC8 / 0x013FCE */
        r->pc = 0x013A98u;                                  /* 0x013CCE / 0x013FD4 */
        return 0;
    }
    if (!airborne) {
        push_long(m, r, 0x013CD6u);                          /* 0x013CD2 */
        if (Kk_007722(m, r) < 0)
            return -1;
        if ((int16_t)r->d[0] <= 0x44) {                     /* 0x013CD6..0x013CDA */
            r->d[0] = 0xBu;                                 /* 0x013CDC */
            r->d[1] = 0;                                    /* 0x013CDE */
            push_long(m, r, 0x013CE4u);                      /* 0x013CE0 */
            if (check_ground_throw(m, r) < 0)
                return -1;
            if ((int16_t)r->d[0] >= 0) {                    /* 0x013CE4..0x013CE6 */
                r->pc = 0x0147B8u;
                return 0;
            }
        }
    }
    if (airborne) {
        if (play_sound(m, r, 0xADu, 0x013FE6u) < 0 ||        /* 0x013FD8..0x013FE6 */
            play_sound(m, r, 0x21u, 0x013FF8u) < 0)          /* 0x013FEA..0x013FF8 */
            return -1;
        if (rd32(m, fighter + 0x34u))                       /* 0x013FFC..0x014000 */
            wr16(m, fighter + 0x5Au, 0x3Fu);                /* 0x01400C */
        else
            wr16(m, fighter + 0x5Au, 0x35u);                /* 0x014002 */
        r->pc = 0x005CB4u;                                  /* 0x014008 / 0x014012 */
        return 0;
    }
    if (play_sound(m, r, 0xADu, 0x013CF8u) < 0 ||            /* 0x013CEA..0x013CF8 */
        play_sound(m, r, 0x21u, 0x013D0Au) < 0)              /* 0x013CFC..0x013D0A */
        return -1;
    push_long(m, r, 0x013D12u);                              /* 0x013D0E */
    if (Kk_0076F0(m, r) < 0)
        return -1;
    push_long(m, r, 0x013D16u);                              /* 0x013D12 */
    if (Kk_007722(m, r) < 0)
        return -1;
    if ((int16_t)r->d[0] > 0x4D)                            /* 0x013D16..0x013D1A */
        wr16(m, fighter + 0x5Au, 0x21u);                    /* 0x013D1C */
    else
        wr16(m, fighter + 0x5Au, 0x17u);                    /* 0x013D26 */
    r->pc = 0x005B72u;                                      /* 0x013D22 / 0x013D2C */
    return 0;
}
