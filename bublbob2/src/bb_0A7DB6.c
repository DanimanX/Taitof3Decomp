/* ROM 0x0A7DB6: transfer +0x71 bits 2..3 into +0x01, run 0x0A7D1C, then clear +0x71 bits 2..3. */
/* Fixed (stack check): use bsr 0x0A7EB6 (not bra) in check_edge_and_step, bsr 0x0A8B56 in check_wall_bounce, and update D0/D1 in launch_vertical before 0x01C1A6. */
#include "bb_auto.h"

/* ROM 0x01C1A6: install vertical speed, set airborne mode and initialize takeoff height/direction. */
static int launch_01C1A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], saved_a6 = r->a[6];
    uint32_t enemy = rd32(m, sp + 10u);

    r->a[7] -= 8u;                                        /* 0x01C1A6 */
    wr32(m, sp - 8u, saved_d0);
    wr32(m, sp - 4u, saved_a6);
    r->a[6] = enemy;                                      /* 0x01C1AA */
    wr8(m, enemy + 1u, (uint8_t)(rd8(m, enemy + 1u) | 0x20u)); /* 0x01C1AE */
    wr32(m, enemy + 0x40u, rd32(m, sp + 4u));             /* 0x01C1B4 */
    r->a[7] -= 6u;                                        /* 0x01C1BA-0x01C1BC */
    wr32(m, r->a[7] + 2u, enemy);
    wr16(m, r->a[7], 2u);
    push_long(m, r, 0x0001C1C4u);                         /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                        /* 0x01C1C4 */
    wr16(m, enemy + 0x48u, rd16(m, enemy + 0x0Au));       /* 0x01C1C8 */
    uint16_t dir = rd16(m, sp + 8u);                      /* 0x01C1CE */
    wr8(m, enemy + 0x52u, (uint8_t)dir);                  /* 0x01C1D2 */
    wr8(m, enemy + 0x53u, (uint8_t)dir);                  /* 0x01C1D6 */
    wr16(m, enemy + 0x56u, 0u);                           /* 0x01C1DA */
    r->d[0] = saved_d0;                                   /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                                    /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: launch enemy SP+6 with vertical speed from 0x01BD68[+0x4C] and direction SP+4, then set mode 2. */
static int launch_vertical(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv0 = r->d[0], sv1 = r->d[1], sva6 = r->a[6];
    uint32_t enemy = rd32(m, sp + 6u);
    uint16_t dir = rd16(m, sp + 4u);

    r->a[7] -= 12u;                                       /* 0x01C16C */
    wr32(m, sp - 12u, sv0);
    wr32(m, sp - 8u, sv1);
    wr32(m, sp - 4u, sva6);
    r->a[6] = enemy;                                      /* 0x01C170 */
    r->d[0] = set_word(r->d[0], dir);                     /* 0x01C174 */
    int16_t sc = (int16_t)rd16(m, enemy + 0x4Cu);         /* 0x01C178 */
    uint32_t vy = rd32(m, 0x0001BDACu + (uint32_t)(int32_t)sc * 4u); /* 0x01C17C */
    r->d[1] = vy;
    r->a[7] -= 10u;                                       /* 0x01C184-0x01C188 */
    wr32(m, r->a[7] + 6u, enemy);
    wr16(m, r->a[7] + 4u, dir);
    wr32(m, r->a[7], vy);
    push_long(m, r, 0x0001C18Eu);                         /* 0x01C18A */
    if (launch_01C1A6(m, r) < 0)
        return -1;
    r->a[7] += 10u;                                       /* 0x01C18E */
    r->a[7] -= 6u;                                        /* 0x01C192-0x01C194 */
    wr32(m, r->a[7] + 2u, enemy);
    wr16(m, r->a[7], 2u);
    push_long(m, r, 0x0001C19Cu);                         /* 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                        /* 0x01C19C */
    r->d[0] = sv0;                                        /* 0x01C1A0 */
    r->d[1] = sv1;
    r->a[6] = sva6;
    r->a[7] = sp + 4u;                                    /* 0x01C1A4 */
    return 0;
}

/* ROM 0x0A7D00: select target pointer into A3 from A5+0x6A38/0x6A3C via A6+0x60, or A6. */
static void select_target(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    if (rd8(m, a5 + 0x6A2Fu) == 0u) {                     /* 0x0A7D00-0x0A7D04 */
        r->a[3] = a6;                                     /* 0x0A7D18 */
    } else if (rd8(m, a6 + 0x60u) != 0u) {                /* 0x0A7D06-0x0A7D0A */
        r->a[3] = rd32(m, a5 + 0x6A3Cu);                  /* 0x0A7D0C */
    } else {
        r->a[3] = rd32(m, a5 + 0x6A38u);                  /* 0x0A7D12 */
    }
    r->a[7] += 4u;                                        /* 0x0A7D10/0x0A7D16/0x0A7D1A */
}

/* ROM 0x0A8800: save current X/Y to +0x68/+0x6A and arm jump-recovery flag. */
static void save_anchor_pos(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Cu) == 5u) {                       /* 0x0A8800-0x0A8806 */
        wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x40u)); /* 0x0A881C */
        wr16(m, a6 + 0x68u, rd16(m, a6 + 0x06u));         /* 0x0A8822 */
        wr16(m, a6 + 0x6Au, rd16(m, a6 + 0x0Au));         /* 0x0A8828 */
        wr8(m, a6 + 0x6Cu, 0u);                           /* 0x0A882E */
    } else {
        wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) | 0x40u)); /* 0x0A8808 */
        wr16(m, a6 + 0x68u, rd16(m, a6 + 0x06u));         /* 0x0A880E */
        wr16(m, a6 + 0x6Au, rd16(m, a6 + 0x0Au));         /* 0x0A8814 */
    }
    r->a[7] += 4u;                                        /* 0x0A881A/0x0A8832 */
}

/* ROM 0x0A82B6: countdown patrol-turn state (+0x66/+0x67) then launch jump. */
static int patrol_turn_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t c;

    if ((rd8(m, a6 + 0x64u) & 0x01u) == 0u) {             /* 0x0A82B6-0x0A82BC */
        wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x01u)); /* 0x0A82BE */
        wr8(m, a6 + 0x66u, 0x03u);                        /* 0x0A82C4 */
        wr8(m, a6 + 0x67u, 0x0Au);                        /* 0x0A82CA */
    }
    c = (uint8_t)(rd8(m, a6 + 0x67u) - 1u);               /* 0x0A82D0 */
    wr8(m, a6 + 0x67u, c);
    if (c != 0u) {                                        /* 0x0A82D4 */
        r->a[7] += 4u;                                    /* 0x0A82D6 */
        return 0;
    }
    wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A82D8 */
    wr8(m, a6 + 0x67u, 0x0Au);                            /* 0x0A82DE */
    c = (uint8_t)(rd8(m, a6 + 0x66u) - 1u);               /* 0x0A82E4 */
    wr8(m, a6 + 0x66u, c);
    if (c != 0u) {                                        /* 0x0A82E8 */
        r->a[7] += 4u;                                    /* 0x0A82EA */
        return 0;
    }
    wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) & ~0x01u)); /* 0x0A82EC */
    wr8(m, a6 + 0x66u, 0u);                               /* 0x0A82F2 */
    wr8(m, a6 + 0x67u, 0u);                               /* 0x0A82F6 */
    wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A82FA */
    push_long(m, r, 0x000A8304u);                         /* 0x0A8300 */
    save_anchor_pos(m, r);
    push_long(m, r, a6);                                  /* 0x0A8304 */
    push_word(m, r, 0u);                                  /* 0x0A8306 */
    push_long(m, r, 0x000A8310u);                         /* 0x0A830A */
    if (Bb_01C132(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                        /* 0x0A8310 */
    r->a[7] += 4u;                                        /* 0x0A8314 */
    return 0;
}

/* ROM 0x0A7FF2: post-landing X/Y anchor check (+0x65 bit 6). */
static void check_landing_anchor65(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0;

    if ((rd8(m, a6 + 0x65u) & 0x40u) == 0u) {             /* 0x0A7FF2-0x0A7FF8 */
        r->a[7] += 4u;                                    /* 0x0A8052 */
        return;
    }
    wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x40u)); /* 0x0A7FFA */
    d0 = (uint16_t)(rd16(m, a6 + 0x06u) - rd16(m, a6 + 0x68u)); /* 0x0A8000-0x0A8004 */
    if ((int16_t)d0 <= 0)                                 /* 0x0A8008 */
        d0 = (uint16_t)(-d0);                             /* 0x0A800A */
    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d0 <= 4) {                               /* 0x0A800C-0x0A8010 */
        wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A8012 */
        d0 = rd16(m, a6 + 0x0Au);                         /* 0x0A8018 */
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == rd16(m, a6 + 0x6Au)) {                  /* 0x0A801C-0x0A8020 */
            uint8_t b = (uint8_t)(rd8(m, a6 + 0x65u) & 0x30u); /* 0x0A8022-0x0A8026 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
            if (b == 0x30u)                               /* 0x0A802A-0x0A802E */
                wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) | 0x80u)); /* 0x0A8030 */
        }
    } else {
        if ((rd8(m, a6 + 0x03u) & 0x01u) != 0u)           /* 0x0A803A-0x0A8040 */
            wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x10u)); /* 0x0A8042 */
        else
            wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x20u)); /* 0x0A804A */
    }
    r->a[7] += 4u;                                        /* 0x0A8036/0x0A8038/0x0A8048/0x0A8050/0x0A8052 */
}

/* ROM 0x0A8054: post-landing Y anchor check (+0x64 bit 6). */
static int check_landing_anchor64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a3 = r->a[3];
    uint16_t d0;

    if ((rd8(m, a6 + 0x64u) & 0x40u) == 0u) {             /* 0x0A8054-0x0A805A */
        r->a[7] += 4u;                                    /* 0x0A80C0 */
        return 0;
    }
    wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) & ~0x40u)); /* 0x0A805C */
    d0 = rd16(m, a6 + 0x0Au);                             /* 0x0A8062 */
    r->d[0] = set_word(r->d[0], d0);
    if (d0 == rd16(m, a6 + 0x6Au)) {                      /* 0x0A8066-0x0A806A */
        if ((rd8(m, a6 + 0x65u) & 0x08u) == 0u) {         /* 0x0A806C-0x0A8072 */
            wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x02u)); /* 0x0A8074 */
            wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x80u)); /* 0x0A807A */
        }
        r->a[7] += 4u;                                    /* 0x0A8080/0x0A8082 */
        return 0;
    }
    if ((rd8(m, a6 + 0x65u) & 0x08u) != 0u) {             /* 0x0A808C-0x0A8092 */
        wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x08u)); /* 0x0A8084 */
        r->a[7] += 4u;                                    /* 0x0A808A */
        return 0;
    }
    d0 = (uint16_t)(rd16(m, a3 + 0x06u) - rd16(m, a6 + 0x06u)); /* 0x0A8094-0x0A8098 */
    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d0 <= 0) {                               /* 0x0A809C */
        wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) | 0x01u)); /* 0x0A809E */
    } else {
        wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) & ~0x01u)); /* 0x0A80B0 */
    }
    wr8(m, a6 + 0x6Cu, 5u);                               /* 0x0A80A4/0x0A80B6 */
    push_long(m, r, 0x000A80C0u);                         /* 0x0A80AA/0x0A80BC */
    if (patrol_turn_jump(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                        /* 0x0A80C0 */
    return 0;
}

/* ROM 0x0A80C2: increment +0x6C when +0x65 bit 7 and +0x02 bit 7 are set. */
static void tick_retry_counter(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if ((rd8(m, a6 + 0x65u) & 0x80u) != 0u &&             /* 0x0A80C2 */
        (rd8(m, a6 + 0x02u) & 0x80u) != 0u) {             /* 0x0A80CA */
        wr8(m, a6 + 0x6Cu, (uint8_t)(rd8(m, a6 + 0x6Cu) + 1u)); /* 0x0A80D2 */
    }
    r->a[7] += 4u;                                        /* 0x0A80D6/0x0A80D8 */
}

/* ROM 0x0A832C: vertical chase jump toward target A3 when +0x64 bit 1 is set. */
static int chase_target_y(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a3 = r->a[3];
    uint16_t d0 = rd16(m, a3 + 0x0Au);                    /* 0x0A832C */

    r->d[0] = set_word(r->d[0], d0);
    if (d0 != rd16(m, a6 + 0x0Au)) {                      /* 0x0A8330-0x0A8334 */
        uint8_t c = (uint8_t)(rd8(m, a6 + 0x6Cu) + 1u);   /* 0x0A8336 */
        wr8(m, a6 + 0x6Cu, c);
        if (c != 5u) {                                    /* 0x0A833A-0x0A8340 */
            uint16_t dir = (rd8(m, a6 + 0x03u) & 0x01u) ? 0xFFFFu : 0x0001u; /* 0x0A8346 */
            push_long(m, r, 0x000A8346u);                 /* 0x0A8342 */
            save_anchor_pos(m, r);
            push_long(m, r, a6);                          /* 0x0A834E/0x0A8360 */
            push_word(m, r, dir);                         /* 0x0A8350/0x0A8362 */
            push_long(m, r, (dir == 0xFFFFu) ? 0x000A835Au : 0x000A836Cu); /* 0x0A8354/0x0A8366 */
            if (Bb_01C132(m, r) < 0)
                return -1;
            r->a[7] += 6u;                                /* 0x0A835A/0x0A836C */
            r->a[7] += 4u;                                /* 0x0A835E/0x0A8370 */
            return 0;
        }
    }
    wr8(m, a6 + 0x6Cu, 0u);                               /* 0x0A8372 */
    wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) & ~0x02u)); /* 0x0A8376 */
    wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x04u)); /* 0x0A837C */
    r->a[7] += 4u;                                        /* 0x0A8382 */
    return 0;
}

/* ROM 0x0A8AEE: clear +0x64 bits 4/3 and face target A3 if |dY| <= 8. */
static void face_nearby_target(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a3 = r->a[3];
    uint16_t d0;

    if ((rd8(m, a6 + 0x64u) & 0x10u) != 0u) {             /* 0x0A8AEE-0x0A8AF4 */
        wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) & ~0x10u)); /* 0x0A8AF6 */
        if ((rd8(m, a6 + 0x64u) & 0x08u) != 0u) {         /* 0x0A8AFC-0x0A8B02 */
            wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) & ~0x08u)); /* 0x0A8B04 */
            d0 = (uint16_t)(rd16(m, a3 + 0x0Au) - rd16(m, a6 + 0x0Au)); /* 0x0A8B0A-0x0A8B0E */
            if ((int16_t)d0 < 0)                          /* 0x0A8B12 */
                d0 = (uint16_t)(-d0);                     /* 0x0A8B14 */
            r->d[0] = set_word(r->d[0], d0);
            if ((int16_t)d0 <= 8) {                       /* 0x0A8B16-0x0A8B1A */
                d0 = (uint16_t)(rd16(m, a3 + 0x06u) - rd16(m, a6 + 0x06u)); /* 0x0A8B1C-0x0A8B20 */
                r->d[0] = set_word(r->d[0], d0);
                if ((int16_t)d0 < 0)                      /* 0x0A8B24 */
                    wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) | 0x01u)); /* 0x0A8B26 */
                else
                    wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) & ~0x01u)); /* 0x0A8B2E */
            }
        }
    }
    r->a[7] += 4u;                                        /* 0x0A8B34 */
}

/* ROM 0x0A8264: check whether player A2 is in attack range in front of enemy A6; returns 1/0 in D0.B. */
static void check_player_in_front(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a2 = r->a[2];
    uint16_t d0 = (uint16_t)(rd16(m, a2 + 0x0Au) - rd16(m, a6 + 0x0Au)); /* 0x0A8264-0x0A8268 */
    uint16_t max_dy;
    uint8_t res = 0u;

    if ((int16_t)d0 < 0)                                  /* 0x0A826C */
        d0 = (uint16_t)(-d0);                             /* 0x0A826E */
    r->d[0] = set_word(r->d[0], d0);
    max_dy = ((int8_t)rd8(m, a6 + 0x77u) < 3) ? 0x23u : 0x90u; /* 0x0A8270-0x0A8282 */
    if ((int16_t)d0 <= (int16_t)max_dy) {                 /* 0x0A827A-0x0A8286 */
        d0 = (uint16_t)(rd16(m, a2 + 0x06u) - rd16(m, a6 + 0x06u)); /* 0x0A8288-0x0A828C */
        r->d[0] = set_word(r->d[0], d0);
        if ((rd8(m, a6 + 0x03u) & 0x01u) != 0u) {         /* 0x0A8290-0x0A8296 */
            if (d0 <= 0xFFC0u)                            /* 0x0A8298-0x0A829C */
                res = 1u;
        } else {
            if (d0 >= 0x0040u)                            /* 0x0A82A4-0x0A82A8 */
                res = 1u;
        }
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | res;              /* 0x0A829E/0x0A82AA/0x0A82B0 */
    r->a[7] += 4u;                                        /* 0x0A82A2/0x0A82AE/0x0A82B4 */
}

/* ROM 0x0A80DA: handle attack animation/trigger state (+0x64 bit 2). */
static int handle_attack_state(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    if ((int8_t)rd8(m, a6 + 0x77u) >= 8) {                /* 0x0A80DA-0x0A80E0 */
        r->a[7] += 4u;                                    /* 0x0A8134 */
        return 0;
    }
    if ((rd8(m, a6 + 0x64u) & 0x04u) != 0u) {             /* 0x0A80E2-0x0A80E8 */
        uint8_t t = (uint8_t)(rd8(m, a6 + 0x6Eu) - 1u);   /* 0x0A81CA */
        wr8(m, a6 + 0x6Eu, t);
        if (t == 0u) {                                    /* 0x0A81CE */
            uint16_t type = rd8(m, a6 + 0x77u);           /* 0x0A81D8-0x0A81DC */
            uint16_t step = rd8(m, a6 + 0x6Fu);           /* 0x0A81E2-0x0A81E4 */
            uint32_t a1;
            uint16_t tile;

            r->a[2] = 0x000A8BD8u;                        /* 0x0A81D2 */
            a1 = rd32(m, r->a[2] + (uint32_t)type * 4u) + (uint32_t)step * 4u; /* 0x0A81DE-0x0A81EA */
            r->a[1] = a1;
            r->d[0] = set_word(r->d[0], step);
            wr8(m, a6 + 0x6Fu, (uint8_t)(step + 1u));     /* 0x0A81EC */
            tile = rd16(m, a1);                           /* 0x0A81F0 */
            if (tile == 0u) {                             /* 0x0A81F2 */
                wr8(m, a6 + 0x02u, (uint8_t)(rd8(m, a6 + 0x02u) & ~0x10u)); /* 0x0A8256 */
                wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) & ~0x04u)); /* 0x0A825C */
            } else {
                uint8_t act;
                wr16(m, a6 + 0x04u, tile);                /* 0x0A81F4 */
                wr8(m, a6 + 0x6Eu, rd8(m, a1 + 2u));      /* 0x0A81F8 */
                act = rd8(m, a1 + 3u);                    /* 0x0A81FC */
                r->a[1] = a1 + 4u;
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | act;
                if (act != 0u)                            /* 0x0A81FE */
                    return -1; /* 0x0A8200-0x0A8250 (no capture reaches it yet, not counted; calls 0x042694) */
            }
        }
        r->a[7] += 4u;                                    /* 0x0A8254/0x0A8262 */
        return 0;
    }
    if ((rd8(m, a6 + 0x71u) & 0x20u) == 0u) {             /* 0x0A80EC-0x0A80F2 */
        uint8_t d0b, d1b;
        if ((rd8(m, a6 + 0x62u) & 0x01u) == 0u &&         /* 0x0A80F4 */
            (rd8(m, a6 + 0x02u) & 0x80u) == 0u) {         /* 0x0A80FC */
            r->a[7] += 4u;                                /* 0x0A8134 */
            return 0;
        }
        wr8(m, a6 + 0x6Du, (uint8_t)(rd8(m, a6 + 0x6Du) + 1u)); /* 0x0A8104 */
        d0b = rd8(m, a6 + 0x4Du);                         /* 0x0A8108 */
        d1b = rd8(m, a6 + 0x61u);                         /* 0x0A810C */
        uint16_t d0w = (uint16_t)(((r->d[0] & 0xFF00u) | d0b) + 1u); /* 0x0A8110 */
        d0b = (uint8_t)d0w;
        if (rd8(m, a6 + 0x77u) == 6u)                     /* 0x0A8112-0x0A8118 */
            d1b = (uint8_t)(d1b + d0b);                   /* 0x0A8128 */
        else
            d1b = (uint8_t)(d1b - d0b);                   /* 0x0A811C */
        d0b = rd8(m, a6 + 0x6Du);                         /* 0x0A811E/0x0A812A */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (d0w & 0xFF00u) | d0b;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        if ((int8_t)d0b < (int8_t)d1b) {                  /* 0x0A8122-0x0A8130 */
            r->a[7] += 4u;                                /* 0x0A8126/0x0A8132 */
            return 0;
        }
    }
    wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) & ~0x20u)); /* 0x0A8136 */
    wr8(m, a6 + 0x6Du, 0u);                               /* 0x0A813C */
    if (rd8(m, a5 - 0x3280u) == 2u) {                     /* 0x0A8140-0x0A8146 */
        r->a[2] = 0x00404948u;                            /* 0x0A8148 */
        push_long(m, r, 0x000A8152u);                     /* 0x0A814E */
        check_player_in_front(m, r);
        if ((uint8_t)r->d[0] != 0u)                       /* 0x0A8152-0x0A8154 */
            goto start_attack;
    }
    if (rd8(m, a5 - 0x327Fu) == 2u) {                     /* 0x0A8156-0x0A815C */
        r->a[2] = 0x004049C8u;                            /* 0x0A815E */
        push_long(m, r, 0x000A8168u);                     /* 0x0A8164 */
        check_player_in_front(m, r);
        if ((uint8_t)r->d[0] != 0u)                       /* 0x0A8168-0x0A816A */
            goto start_attack;
    }
    r->a[7] += 4u;                                        /* 0x0A816C */
    return 0;

start_attack:
    wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x04u)); /* 0x0A816E */
    r->a[2] = 0x000A8BD8u;                                /* 0x0A8174 */
    uint16_t type = rd8(m, a6 + 0x77u);                   /* 0x0A817A-0x0A817C */
    r->d[0] = set_word(r->d[0], type);
    uint32_t a1 = rd32(m, r->a[2] + (uint32_t)type * 4u); /* 0x0A8180 */
    wr16(m, a6 + 0x04u, rd16(m, a1));                     /* 0x0A8184 */
    wr8(m, a6 + 0x6Eu, rd8(m, a1 + 2u));                  /* 0x0A8188 */
    r->a[1] = a1 + 3u;
    wr8(m, a6 + 0x6Fu, 1u);                               /* 0x0A818C */
    wr8(m, a6 + 0x02u, (uint8_t)(rd8(m, a6 + 0x02u) | 0x10u)); /* 0x0A8192 */
    wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x10u));           /* 0x0A8198 */
    if ((rd8(m, a6 + 0x03u) & 0x01u) != 0u)               /* 0x0A819C-0x0A81A2 */
        wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x02u));        /* 0x0A81A4 */
    else
        wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x02u));       /* 0x0A81AA */
    if (rd8(m, a6 + 0x77u) != 4u) {                       /* 0x0A81AE-0x0A81B4 */
        push_long(m, r, a6);                              /* 0x0A81B8 */
        push_word(m, r, 0u);                              /* 0x0A81BA */
        push_long(m, r, 0x000A81C4u);                     /* 0x0A81BE */
        if (launch_vertical(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                    /* 0x0A81C4 */
    }
    r->a[7] += 4u;                                        /* 0x0A81C8 */
    return 0;
}

/* ROM 0x0A7EB6: apply horizontal velocity D7 to X (+0x06), or launch vertical jump if D7 == 0. */
static int apply_horiz_step(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (r->d[7] != 0u) {                                  /* 0x0A7EB6-0x0A7EB8 */
        wr32(m, a6 + 0x06u, rd32(m, a6 + 0x06u) + r->d[7]); /* 0x0A7EBA */
        wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) & ~0x10u)); /* 0x0A7EBE */
        if ((rd8(m, a6 + 0x71u) & 0x02u) == 0u) {         /* 0x0A7EC4-0x0A7ECA */
            wr8(m, a6 + 0x72u, 0u);                       /* 0x0A7ECC */
            wr8(m, a6 + 0x73u, 0u);                       /* 0x0A7ED0 */
        }
        r->a[7] += 4u;                                    /* 0x0A7ED4 */
        return 0;
    }
    if ((int8_t)rd8(m, a6 + 0x77u) >= 0x20) {             /* 0x0A7ED6-0x0A7EDC */
        uint8_t c = (uint8_t)(rd8(m, a6 + 0x72u) + 1u);   /* 0x0A7EDE */
        wr8(m, a6 + 0x72u, c);
        if ((int8_t)c < 3) {                              /* 0x0A7EE2-0x0A7EE8 */
            push_long(m, r, a6);                          /* 0x0A7EEA */
            push_word(m, r, 0u);                          /* 0x0A7EEC */
            push_long(m, r, 0x000A7EF6u);                 /* 0x0A7EF0 */
            if (launch_vertical(m, r) < 0)
                return -1;
            r->a[7] += 6u;                                /* 0x0A7EF6 */
            r->a[7] += 4u;                                /* 0x0A7EFA */
            return 0;
        }
    }
    wr8(m, a6 + 0x72u, 0u);                               /* 0x0A7EFC */
    uint16_t dir = (rd8(m, a6 + 0x03u) & 0x01u) ? 0xFFFFu : 0x0001u; /* 0x0A7F00 */
    push_long(m, r, a6);                                  /* 0x0A7F08/0x0A7F26 */
    push_word(m, r, dir);                                 /* 0x0A7F0A/0x0A7F28 */
    push_long(m, r, (dir == 0xFFFFu) ? 0x000A7F14u : 0x000A7F32u); /* 0x0A7F0E/0x0A7F2C */
    if (launch_vertical(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                        /* 0x0A7F14/0x0A7F32 */
    if ((rd8(m, a6 + 0x65u) & 0x80u) != 0u)               /* 0x0A7F18/0x0A7F36 */
        wr8(m, a6 + 0x6Cu, (uint8_t)(rd8(m, a6 + 0x6Cu) + 1u)); /* 0x0A7F20/0x0A7F3E */
    r->a[7] += 4u;                                        /* 0x0A7F24/0x0A7F42 */
    return 0;
}

/* ROM 0x0A853C: advance edge counter +0x57 and apply horizontal step (Line-A 0xA014 if threshold reached). */
static int check_edge_and_step(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t cnt = (uint8_t)(rd8(m, a6 + 0x57u) + 1u);     /* 0x0A853C */
    uint16_t idx = (uint16_t)(rd16(m, a6 + 0x4Cu) + 1u);  /* 0x0A8546-0x0A854A */
    uint16_t limit;

    wr8(m, a6 + 0x57u, cnt);
    r->a[2] = 0x000A950Cu;                                /* 0x0A8540 */
    limit = rd16(m, 0x000A950Cu + (uint32_t)(int32_t)(int16_t)idx); /* 0x0A854C */
    r->d[0] = set_word(r->d[0], limit);
    if ((uint8_t)limit <= cnt)                            /* 0x0A8550-0x0A8554 */
        return -1; /* 0x0A8558-0x0A85B6 (no capture reaches it yet, not counted; Line-A 0xA014) */
    push_long(m, r, 0x000A85BEu);                         /* 0x0A85BA bsr.w 0x0A7EB6 */
    if (apply_horiz_step(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                        /* 0x0A85BE rts */
    return 0;
}

/* ROM 0x0A7F94: promote +0x65 bits 0..1 to bit 2 when both are set. */
static void update_bounce_bits(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t b = (uint8_t)(rd8(m, a6 + 0x65u) & 0x03u);    /* 0x0A7F94-0x0A7F98 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b == 0x03u) {                                     /* 0x0A7F9C-0x0A7FA0 */
        wr8(m, a6 + 0x65u, (uint8_t)((rd8(m, a6 + 0x65u) | 0x04u) & ~0x03u)); /* 0x0A7FA4-0x0A7FB0 */
    }
    r->a[7] += 4u;                                        /* 0x0A7FA2/0x0A7FB6 */
}

/* ROM 0x0A7F44: handle wall-contact bits in +0x01 and bounce/jump off walls. */
static int check_wall_bounce(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, 0x000A7F48u);                         /* 0x0A7F44 bsr 0x0A8B56 */
    r->a[7] += 4u;                                        /* 0x0A8B56 rts */
    if ((rd8(m, a6 + 0x03u) & 0x01u) != 0u) {             /* 0x0A7F48-0x0A7F4E */
        if ((rd8(m, a6 + 0x01u) & 0x08u) != 0u) {         /* 0x0A7F50-0x0A7F56 */
            if ((rd8(m, a6 + 0x65u) & 0x04u) != 0u) {     /* 0x0A7F5A-0x0A7F60 */
                wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) | 0x10u)); /* 0x0A7FB8 */
                push_long(m, r, 0x000A7FC2u);             /* 0x0A7FBE */
                save_anchor_pos(m, r);
                push_long(m, r, a6);                      /* 0x0A7FC2 */
                push_word(m, r, 0xFFFFu);                 /* 0x0A7FC4 */
                push_long(m, r, 0x000A7FCEu);             /* 0x0A7FC8 */
                if (Bb_01C132(m, r) < 0)
                    return -1;
                r->a[7] += 6u;                            /* 0x0A7FCE */
                r->a[7] += 4u;                            /* 0x0A7FD2 */
                return 0;
            }
            wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A7F64 */
            wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) | 0x01u)); /* 0x0A7F6A */
            push_long(m, r, 0x000A7F74u);                 /* 0x0A7F70 */
            update_bounce_bits(m, r);
            r->a[7] += 4u;                                /* 0x0A7F74 */
            return 0;
        }
    } else {
        if ((rd8(m, a6 + 0x01u) & 0x04u) != 0u) {         /* 0x0A7F76-0x0A7F7C */
            if ((rd8(m, a6 + 0x65u) & 0x04u) != 0u) {     /* 0x0A7F7E-0x0A7F84 */
                wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) | 0x20u)); /* 0x0A7FD4 */
                push_long(m, r, 0x000A7FDEu);             /* 0x0A7FDA */
                save_anchor_pos(m, r);
                push_long(m, r, a6);                      /* 0x0A7FDE */
                push_word(m, r, 1u);                      /* 0x0A7FE0 */
                push_long(m, r, 0x000A7FEAu);             /* 0x0A7FE4 */
                if (Bb_01C132(m, r) < 0)
                    return -1;
                r->a[7] += 6u;                            /* 0x0A7FEA */
                r->a[7] += 4u;                            /* 0x0A7FEE */
                return 0;
            }
            wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A7F88 */
            wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) | 0x02u)); /* 0x0A7F8E */
            update_bounce_bits(m, r);                     /* 0x0A7F94 fallthrough */
            return 0;
        }
    }
    r->a[7] += 4u;                                        /* 0x0A7FF0 */
    return 0;
}

/* ROM 0x0A8384: patrol turn countdown or map-tile floor check, edge step and wall bounce. */
static int move_and_check_floor(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if ((rd8(m, a6 + 0x64u) & 0x01u) != 0u) {             /* 0x0A8384-0x0A838A */
        uint8_t c = (uint8_t)(rd8(m, a6 + 0x67u) - 1u);   /* 0x0A84FA */
        wr8(m, a6 + 0x67u, c);
        if (c == 0u) {                                    /* 0x0A84FE */
            wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A8502 */
            wr8(m, a6 + 0x67u, 0x0Au);                    /* 0x0A8508 */
            c = (uint8_t)(rd8(m, a6 + 0x66u) - 1u);       /* 0x0A850E */
            wr8(m, a6 + 0x66u, c);
            if (c == 0u) {                                /* 0x0A8512 */
                wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) & ~0x01u)); /* 0x0A8516 */
                wr8(m, a6 + 0x66u, 0u);                   /* 0x0A851C */
                wr8(m, a6 + 0x67u, 0u);                   /* 0x0A8520 */
                wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A8524 */
                push_long(m, r, a6);                      /* 0x0A852A */
                push_word(m, r, 0u);                      /* 0x0A852C */
                push_long(m, r, 0x000A8536u);             /* 0x0A8530 */
                if (Bb_01C132(m, r) < 0)
                    return -1;
                r->a[7] += 6u;                            /* 0x0A8536 */
            }
        }
        r->a[7] += 4u;                                    /* 0x0A8500/0x0A8514/0x0A853A */
        return 0;
    }

    uint16_t d1 = (uint16_t)((rd16(m, a6 + 0x0Au) >> 3) - 2u); /* 0x0A838E-0x0A8394 */
    if ((int16_t)d1 <= 0)                                 /* 0x0A8396 */
        d1 = 0u;                                          /* 0x0A83A0 */
    else if ((int16_t)d1 >= 0x1A)                         /* 0x0A8398-0x0A839C */
        d1 = 0x1Au;                                       /* 0x0A83A4 */
    r->d[1] = set_word(r->d[1], d1);

    uint16_t d3 = rd16(m, 0x000A8CF8u + (uint32_t)(int32_t)(int16_t)d1 * 2u); /* 0x0A83A8-0x0A83AE */
    r->a[2] = 0x000A8CF8u;
    r->d[3] = set_word(r->d[3], d3);

    uint32_t sum = rd32(m, a6 + 0x06u) + r->d[7];         /* 0x0A83B2-0x0A83B6 */
    uint32_t d2 = (sum >> 16) | (sum << 16);              /* 0x0A83B8 swap d2 */
    uint16_t d0 = rd8(m, a6 + 0x74u);                     /* 0x0A83BA-0x0A83BC */
    if ((rd8(m, a6 + 0x03u) & 0x01u) != 0u)               /* 0x0A83C0 */
        d0 = (uint16_t)(-d0);                             /* 0x0A83C8 */
    r->d[0] = set_word(r->d[0], d0);

    uint16_t d2w = (uint16_t)((((uint16_t)((uint16_t)d2 + d0)) >> 3) - 2u); /* 0x0A83CA-0x0A83CE */
    d2 = (d2 & 0xFFFF0000u) | d2w;
    r->d[2] = d2;

    if ((int16_t)d2w > 0 && (int16_t)d2w < 0x24) {        /* 0x0A83D0-0x0A83D6 */
        uint8_t tile;
        d3 = (uint16_t)(d3 + d2w);                        /* 0x0A83D8 */
        r->d[3] = set_word(r->d[3], d3);
        r->a[2] = 0x00407528u;                            /* 0x0A83DA */
        tile = rd8(m, 0x00407528u + (uint32_t)(int32_t)(int16_t)d3); /* 0x0A83E0 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | tile;
        if (tile != 0u)                                   /* 0x0A83E4-0x0A83E6 */
            return -1; /* 0x0A840E (no capture reaches it yet, not counted; Line-A 0xA014) */
    }
    push_long(m, r, 0x000A83ECu);                         /* 0x0A83E8 */
    if (check_edge_and_step(m, r) < 0)
        return -1;
    push_long(m, r, 0x000A83F0u);                         /* 0x0A83EC */
    if (check_wall_bounce(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                        /* 0x0A83F0 */
    return 0;
}

/* ROM 0x0A7D1C: main enemy AI tick (target selection, jump/turn/attack triggers, tile check and horizontal movement). */
static int tick_enemy_0A7D1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) & ~0x40u)); /* 0x0A7D1C */
    wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) & ~0x10u)); /* 0x0A7D22 */
    wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) & ~0x20u)); /* 0x0A7D28 */
    if ((rd8(m, a6 + 0x62u) & 0x40u) != 0u) {             /* 0x0A7D2E-0x0A7D34 */
        wr8(m, a6 + 0x02u, (uint8_t)(rd8(m, a6 + 0x02u) & ~0x10u)); /* 0x0A7D36 */
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) & ~0x40u)); /* 0x0A7D3C */
    }
    wr8(m, a6 + 0x56u, (uint8_t)(rd8(m, a6 + 0x56u) + 1u)); /* 0x0A7D42 */
    if ((rd8(m, a6 + 0x71u) & 0x01u) != 0u) {             /* 0x0A7D46-0x0A7D4C */
        wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A7D4E */
        wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) & ~0x01u)); /* 0x0A7D54 */
    }
    push_long(m, r, 0x000A7D5Cu);                         /* 0x0A7D5A */
    select_target(m, r);
    push_long(m, r, 0x000A7D60u);                         /* 0x0A7D5C */
    check_landing_anchor65(m, r);
    push_long(m, r, 0x000A7D64u);                         /* 0x0A7D60 */
    if (check_landing_anchor64(m, r) < 0)
        return -1;
    push_long(m, r, 0x000A7D68u);                         /* 0x0A7D64 */
    tick_retry_counter(m, r);
    if (rd8(m, a6 + 0x6Cu) == 5u)                         /* 0x0A7D68-0x0A7D6E */
        return patrol_turn_jump(m, r);
    if ((rd8(m, a6 + 0x64u) & 0x02u) != 0u)               /* 0x0A7D72-0x0A7D78 */
        return chase_target_y(m, r);
    push_long(m, r, 0x000A7D80u);                         /* 0x0A7D7C */
    face_nearby_target(m, r);
    push_long(m, r, 0x000A7D84u);                         /* 0x0A7D80 */
    if (handle_attack_state(m, r) < 0)
        return -1;
    if ((rd8(m, a6 + 0x64u) & 0x04u) != 0u) {             /* 0x0A7D84-0x0A7D8A */
        r->a[7] += 4u;                                    /* 0x0A7DB4 */
        return 0;
    }
    uint32_t d1 = rd8(m, a6 + 0x77u);                     /* 0x0A7D8C-0x0A7D94 */
    uint32_t a2 = rd32(m, 0x000A8C68u + d1 * 4u);         /* 0x0A7D8E-0x0A7D98 */
    uint16_t idx = (uint16_t)(rd16(m, a6 + 0x4Cu) + 1u);  /* 0x0A7D9C-0x0A7DA0 */
    uint32_t d7 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)idx * 4u); /* 0x0A7DA2 */

    r->a[2] = a2;
    r->d[1] = idx;
    if ((rd8(m, a6 + 0x03u) & 0x01u) != 0u)               /* 0x0A7DA6 */
        d7 = (uint32_t)(-(int32_t)d7);                    /* 0x0A7DAE */
    r->d[7] = d7;
    return move_and_check_floor(m, r);                    /* 0x0A7DB0 bra 0x0A8384 */
}

int Bb_0A7DB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t d0 = (uint8_t)(rd8(m, a6 + 0x71u) & 0x0Cu);   /* 0x0A7DB6-0x0A7DBA */
    uint8_t d1 = rd8(m, a6 + 0x01u);                      /* 0x0A7DBE */

    d0 |= d1;                                             /* 0x0A7DC2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;
    wr8(m, a6 + 0x01u, d0);                               /* 0x0A7DC4 */
    push_long(m, r, 0x000A7DCCu);                         /* 0x0A7DC8 */
    if (tick_enemy_0A7D1C(m, r) < 0)
        return -1;
    wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) & 0xF3u)); /* 0x0A7DCC */
    r->a[7] += 4u;                                        /* 0x0A7DD2 */
    return 0;
}
