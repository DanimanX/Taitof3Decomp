/* ROM 0x013CB2: dispatch the grounded or aerial attack, including the throw check. */
#include "kk_auto.h"

/* ROM 0x007A58: check whether the grounded opponent can be thrown. */
static int check_ground_throw(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x007A58u;
    if (Kk_007A58(m, r) < 0) return -1;
    return r->pc == 0x000A86u ? -1 : 0;   /* a yield here has no resume point in this file */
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
