/* ROM 0x00EFC6: choose the fighter's ground or airborne attack animation and enter its update path.
 * ROM 0x00F016: Ghidra's separate entry for the bgt.b target at 0x00F016 (movem.l d0,-(a7) before the SFX 0xAC call) inside this routine (covered by this translation).
 * ROM 0x00F022: Ghidra's separate entry for the low address word of the jsr $7c16.l at 0x00F01E inside this routine (covered by this translation). */
#include "kk_auto.h"

/* ROM 0x007A58: test throw eligibility and directional input. */
static int check_throw(const f3mem_t *m, f3regs_t *r)
{
    uint32_t self = r->a[2];
    uint32_t opponent = rd32(m, self + 0x6Cu);                     /* 0x007A58 */
    uint8_t flags = rd8(m, opponent);

    r->a[3] = opponent;
    if (!(flags & 0x80u) &&                                       /* 0x007A5C..0x007A62 */
        (!(flags & 0x10u) || rd16(m, opponent + 0x1Au) == 0u) &&  /* 0x007A64..0x007A70 */
        ((uint16_t)r->d[1] == 3u || !(rd8(m, opponent + 1u) & 4u)) && /* 0x007A72..0x007A7E */
        !(flags & 4u) && rd16(m, opponent + 0xA6u) == 0u) {       /* 0x007A80..0x007A8C */
        int16_t mode = (int16_t)r->d[1];
        if (mode < 2) {
            uint8_t direction = (uint8_t)(~rd8(m, self + 0x67u) & 0xFu);
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | direction;         /* 0x007A92..0x007A98 / 0x007ACE..0x007AD4 */
            if (direction == 4u || direction == 8u)
                return -1;                                       /* 0x007AA8 / 0x007AB8 / 0x007AE6 (no capture reaches it yet, not counted) */
        } else {
            return -1;                                           /* 0x007AE6 (no capture reaches it yet, not counted) */
        }
    }
    r->d[0] = UINT32_MAX;                                         /* 0x007A54 */
    r->a[7] += 4u;                                                /* 0x007A56 */
    return 0;
}

/* ROM 0x005B6E: prepare the ground attack and run until its continuation. */
static int ground_attack(const f3mem_t *m, f3regs_t *r)
{
    uint32_t self = r->a[2];

    r->d[7] = 4u;                                                 /* 0x005B6E..0x005B70 */
    push_long(m, r, 0x005B80u);                                  /* 0x005B7C */
    if (Kk_0066D0(m, r) < 0)
        return -1;
    push_long(m, r, 0x005B84u);                                  /* 0x005B80 */
    if (Kk_0076F0(m, r) < 0)
        return -1;

    wr32(m, self + 0x34u, 0u);                                   /* 0x005B84 */
    wr32(m, self + 0x38u, 0u);                                   /* 0x005B88 */
    wr32(m, self + 0x3Cu, 0u);                                   /* 0x005B8C */
    wr32(m, self + 0x40u, 0u);                                   /* 0x005B90 */
    wr16(m, self + 0x62u, 0u);                                   /* 0x005B94 */
    wr16(m, self + 0x10u, 0xBu);                                 /* 0x005B98 */
    wr16(m, self + 0x54u, 0u);                                   /* 0x005B9E */

    for (;;) {
        uint16_t frame = rd16(m, self + 0x62u);                  /* 0x005BA2 */
        r->d[0] = set_word(r->d[0], frame);
        if ((int16_t)frame < (int16_t)r->d[7]) {                 /* 0x005BA6..0x005BA8 */
            push_long(m, r, r->d[7]);                           /* 0x005BAA */
            push_long(m, r, 0x005BB2u);                         /* 0x005BAE */
            if (Kk_006A32(m, r) < 0)
                return -1;
            r->d[7] = rd32(m, r->a[7]);                         /* 0x005BB2 */
            r->a[7] += 4u;
        }
        if ((rd8(m, self + 1u) & 0x20u) || rd16(m, self + 0x5Eu)) /* 0x005BB6..0x005BC2 */
            break;
        push_long(m, r, 0x005BEEu);                             /* 0x005BEA..0x005BEE */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0)
            return -1;
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x005BEE */
    }

    wr8(m, self + 1u, rd8(m, self + 1u) & ~0x20u);               /* 0x005BC4 */
    wr16(m, self + 0x5Cu, 0u);                                   /* 0x005BCA */
    wr16(m, self + 0x5Eu, 0u);                                   /* 0x005BCE */
    wr16(m, self + 0x9Au, (rd8(m, self) & 0x40u) ? 0x32u : 0u); /* 0x005BD2..0x005BDE */
    r->a[0] = rd32(m, self + 0x78u);                             /* 0x005BE4 */
    { r->pc = r->a[0]; return 0; }                            /* 0x005BE8 jmp (a0) */
}

/* ROM 0x005CA8: step the airborne attack until another move or landing. */
static int air_attack(const f3mem_t *m, f3regs_t *r)
{
    uint32_t self = r->a[2];

    if (!(rd8(m, self) & 0x80u))                                 /* 0x005CA8..0x005CB2 */
        return ground_attack(m, r);
    push_long(m, r, 0x005CDAu);                                  /* 0x005CD6 */
    if (Kk_0066D0(m, r) < 0)
        return -1;
    wr8(m, self + 3u, rd8(m, self + 3u) & ~4u);                  /* 0x005CDA */
    wr16(m, self + 0x62u, 0u);                                   /* 0x005CE0 */
    wr16(m, self + 0x10u, 0xBu);                                 /* 0x005CE4 */
    wr16(m, self + 0x54u, 0u);                                   /* 0x005CEA */

    for (;;) {
        push_long(m, r, 0x005D0Au);                              /* 0x005CEE, 0x005D06 */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0)
            return -1;
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x005D0A */
        if (rd8(m, self + 1u) & 0x20u)                           /* 0x005CF0..0x005CF6 */
            break;
        if ((int32_t)rd32(m, self + 8u) <= 0) {                  /* 0x005CF8..0x005CFC */
            wr16(m, self + 0x5Cu, 0u);                           /* 0x005CFE */
            r->pc = 0x005A70u;                                   /* 0x005D02 bra.w $5a70 */
            return 0;
        }
    }

    wr8(m, self + 1u, rd8(m, self + 1u) & ~0x20u);               /* 0x005D0C */
    wr16(m, self + 0x5Eu, 0u);                                   /* 0x005D12 */
    r->a[0] = rd32(m, self + 0x78u);                             /* 0x005D16 */
    { r->pc = r->a[0]; return 0; }                            /* 0x005D1A jmp (a0) */
}

int Kk_00EFC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t self = r->a[2];
    if (rd8(m, self) & 0x80u) {                                  /* 0x00EFC6..0x00EFCC, 0x00F332..0x00F334 */
        push_long(m, r, r->d[0]);                               /* 0x00F338 */
        r->d[0] = set_word(r->d[0], 0xACu);                    /* 0x00F33C */
        push_long(m, r, 0x00F346u);                             /* 0x00F340 */
        if (Kk_007C16(m, r) < 0)
            return -1;
        r->d[0] = rd32(m, r->a[7]);                             /* 0x00F346 */
        r->a[7] += 4u;
        wr16(m, self + 0x5Au, rd32(m, self + 0x34u) ? 0x3Eu : 0x34u); /* 0x00F34A..0x00F360 */
        return air_attack(m, r);
    }

    push_long(m, r, 0x00EFD4u);                                  /* 0x00EFD0 */
    if (Kk_006A32(m, r) < 0)
        return -1;
    if (rd8(m, self + 1u) & 0x20u) {                             /* 0x00EFD4..0x00EFDA */
        wr8(m, self + 1u, rd8(m, self + 1u) & ~0x20u);           /* 0x00EFDC */
        { r->pc = 0x00EE56u; return 0; }                                                /* 0x00EFE2 bra.w $ee56 */
    }

    push_long(m, r, 0x00EFEAu);                                  /* 0x00EFE6 */
    if (Kk_007722(m, r) < 0)
        return -1;
    if ((int16_t)r->d[0] <= 0x30) {                              /* 0x00EFEA..0x00EFEE */
        r->d[0] = 1u;                                           /* 0x00EFF0 */
        r->d[1] = 0u;                                           /* 0x00EFF2 */
        push_long(m, r, 0x00EFF8u);                             /* 0x00EFF4 */
        if (check_throw(m, r) < 0 || (int16_t)r->d[0] >= 0)     /* 0x00EFF8..0x00EFFA */
            return -1;                                           /* 0x00F7E8 (no capture reaches it yet, not counted) */
    }

    push_long(m, r, 0x00F002u);                                  /* 0x00EFFE */
    if (Kk_007722(m, r) < 0)
        return -1;
    if ((int16_t)r->d[0] <= 0x48) {                              /* 0x00F002..0x00F006 */
        r->d[0] = 5u;                                           /* 0x00F008 */
        r->d[1] = 1u;                                           /* 0x00F00A */
        push_long(m, r, 0x00F010u);                             /* 0x00F00C */
        if (check_throw(m, r) < 0 || (int16_t)r->d[0] >= 0)     /* 0x00F010..0x00F012 */
            return -1;                                           /* 0x00F892 (no capture reaches it yet, not counted) */
    }

    push_long(m, r, r->d[0]);                                    /* 0x00F016 */
    r->d[0] = set_word(r->d[0], 0xACu);                         /* 0x00F01A */
    push_long(m, r, 0x00F024u);                                  /* 0x00F01E */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                  /* 0x00F024 */
    r->a[7] += 4u;
    push_long(m, r, 0x00F02Cu);                                  /* 0x00F028 */
    if (Kk_0076F0(m, r) < 0)
        return -1;
    push_long(m, r, 0x00F030u);                                  /* 0x00F02C */
    if (Kk_007722(m, r) < 0)
        return -1;
    wr16(m, self + 0x5Au, (int16_t)r->d[0] > 0x5A ? 0x20u : 0x16u); /* 0x00F030..0x00F046 */
    return ground_attack(m, r);
}
