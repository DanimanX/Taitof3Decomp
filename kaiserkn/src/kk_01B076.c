/* ROM 0x01B076: release the defender from a throw and finish the attacker animation. */
#include "kk_auto.h"

/* ROM 0x000C34: replace the matching task and initialize its stack in the first free slot. */
static int spawn_defender_task(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t id = rd16(m, sp + 4u);
    uint32_t slot;

    push_word(m, r, id);                                           /* 0x000C34 */
    push_long(m, r, 0x000C3Cu);                                    /* 0x000C38 */
    if (Kk_000B56(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                                 /* 0x000C3C */
    push_long(m, r, r->a[6]);                                      /* 0x000C3E */
    push_long(m, r, r->d[1]);                                      /* 0x000C46 */
    for (slot = 0x408162u; slot < 0x40E162u; slot += 0x200u) {      /* 0x000C40..0x000C70 */
        if (rd16(m, slot) == 0u) {
            uint32_t stack = slot + 0x1BCu;                         /* 0x000C84 */
            push_word(m, r, (uint16_t)r->d[0]);                    /* 0x000C78 */
            push_long(m, r, r->a[0]);                              /* 0x000C7E */
            wr16(m, slot, 0xFF01u);                                /* 0x000C80 */
            wr32(m, slot + 2u, stack);                             /* 0x000C88 */
            wr16(m, slot + 6u, id);                                /* 0x000C8A */
            wr32(m, slot + 8u, 0u);                                /* 0x000C8C */
            wr16(m, slot + 14u, 0xFFFFu);                          /* 0x000C8E */
            for (unsigned i = 0; i < 15u; ++i)                    /* 0x000C98..0x000C9E */
                wr32(m, stack + 4u * i, 0u);
            wr32(m, stack + 52u, 0x410000u);                        /* 0x000CA2 */
            wr32(m, stack + 60u, rd32(m, 0x000FF6u + (int16_t)id * 4)); /* 0x000C92, 0x000CAA */
            wr32(m, stack + 64u, rd32(m, sp + 6u));                 /* 0x000CAC */
            r->a[0] = rd32(m, r->a[7]);                            /* 0x000CB0 */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u));    /* 0x000CB2 */
            break;
        }
    }
    r->d[1] = rd32(m, sp - 8u);                                    /* 0x000C72 / 0x000CB4 */
    r->a[6] = rd32(m, sp - 4u);                                    /* 0x000C74 / 0x000CB6 */
    r->a[7] = sp + 4u;                                             /* 0x000C76 / 0x000CB8 */
    return 0;
}

/* ROM 0x005ED0: spawn/update projectile/effect helper when A2+3 bit 0 is clear and 2 <= A4+6 < 4. */
static int sKk_005ED0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    int8_t tag;

    if ((rd8(m, a2 + 3u) & 1u) != 0u) {                            /* 0x005ED0..0x005ED6 btst.b #$0,$3(a2) ; bne.w $5fa2 */
        r->a[7] += 4u;                                             /* 0x005FA2 rts */
        return 0;
    }
    tag = (int8_t)rd8(m, a4 + 6u);                                 /* 0x005EDA..0x005EEA cmpi.b #$2,$6(a4) ; blt.w $5fa2 ; cmpi.b #$4,$6(a4) ; bge.w $5fa2 */
    if (tag < 2 || tag >= 4) {
        r->a[7] += 4u;                                             /* 0x005FA2 rts */
        return 0;
    }
    /* 0x005EEE (no capture reaches it yet, not counted) */
    return -1;
}

int Kk_01B076(const f3mem_t *m, f3regs_t *r)
{
    uint32_t self = r->a[2];
    uint32_t opponent = r->a[3];
    uint16_t frame, animation;
    int16_t distance;

    wr16(m, opponent + 8u, (uint16_t)r->d[0]);                    /* 0x01B076 */
    r->d[0] = set_word(r->d[0], 0x32u);                           /* 0x01B07A */
    push_long(m, r, 0x01B082u);                                   /* 0x01B07E */
    wr16(m, opponent + 0xEAu, rd16(m, opponent + 0xEAu) + 0x32u);  /* 0x007C68 */
    r->a[7] += 4u;                                                /* 0x007C6C */
    r->d[0] = set_word(r->d[0], 0x3Cu);                           /* 0x01B082 */
    push_long(m, r, 0x01B08Au);                                   /* 0x01B086 */
    wr16(m, opponent + 0xECu, rd16(m, opponent + 0xECu) + 0x3Cu);  /* 0x007C6E */
    r->a[7] += 4u;                                                /* 0x007C72 */
    push_long(m, r, opponent);                                   /* 0x01B08A */
    push_word(m, r, rd16(m, opponent + 0x14u));                    /* 0x01B08C */
    push_long(m, r, 0x01B094u);                                   /* 0x01B090 */
    if (spawn_defender_task(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                /* 0x01B094 */
    wr16(m, self + 0x1Eu, rd16(m, self + 0x20u));                  /* 0x01B096 */
    r->d[7] = UINT32_MAX;                                         /* 0x01B09C */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                             /* 0x01B09E */

    frame = rd16(m, r->a[4]);                                     /* 0x01B0A2 */
    r->d[0] = set_word(r->d[0], frame);
    if (frame == rd16(m, self + 0x62u))                           /* 0x01B0A6..0x01B0AA */
        r->a[1] += 12u;                                           /* 0x01B0AC */
    r->a[0] = rd32(m, self + 0xAAu);                              /* 0x01B0B0 */
    distance = (int16_t)(rd16(m, r->a[5] + 0x615Eu) + 0xA0u - rd16(m, self + 4u)); /* 0x01B0B4..0x01B0BC */
    r->d[0] = set_word(r->d[0], (uint16_t)distance);
    if (distance > 0x40 || distance < -0x40) {                   /* 0x01B0C0..0x01B0CA */
        unsigned facing = rd8(m, self + 0xCu) & 1u;              /* 0x01B0CC / 0x01B0D6 */
        unsigned offset = facing == (distance < 0) ? 8u : 10u;
        wr16(m, self + 0x1Cu, rd16(m, r->a[1] + offset));         /* 0x01B0DE / 0x01B0E6 */
    }
    push_long(m, r, r->d[5]);                                     /* 0x01B0EC */
    push_long(m, r, 0x01B0F4u);                                   /* 0x01B0F0 */
    if (Kk_0075F8(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                   /* 0x01B0F4 */
    r->a[7] += 4u;
    if ((uint16_t)r->d[7] != 0u)                                 /* 0x01B0F8..0x01B0FA */
        wr16(m, self + 0x1Cu, rd16(m, self + 0xBCu));              /* 0x01B0FC */

    if (rd8(m, r->a[4] + 6u) == 5u) {                            /* 0x01B102..0x01B108 */
        push_long(m, r, r->d[0]);                                /* 0x01B10A */
        r->d[0] = set_word(r->d[0], 0xB2u);                      /* 0x01B10E */
        push_long(m, r, 0x01B118u);                              /* 0x01B112 */
        if (Kk_007C16(m, r) < 0)
            return -1;
        r->d[0] = rd32(m, r->a[7]);                              /* 0x01B118 */
        r->a[7] += 4u;
    }
    push_long(m, r, 0x01B120u);                                   /* 0x01B11C */
    if (sKk_005ED0(m, r) < 0)
        return -1;

    push_long(m, r, r->a[3]);                                     /* 0x01B120 */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x01B128u);                                   /* 0x01B124 */
    if (Kk_0066DE(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                   /* 0x01B128 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    if ((uint16_t)r->d[7] == 0xFFFFu) {                           /* 0x01B12C..0x01B130 */
        r->d[7] = UINT32_MAX - 1u;                                /* 0x01B134 */
        wr8(m, self + 2u, rd8(m, self + 2u) & ~4u);               /* 0x01B136 */
        animation = rd16(m, self + 0x5Au);                       /* 0x01B13C..0x01B14C */
        if (animation == 0x4Bu)
            return Kk_005D1C(m, r);                               /* 0x01B1BC (no capture reaches it yet, not counted) */
        if (animation != 0x49u) {
            wr32(m, self + 0x34u, 0x30000u);                     /* 0x01B150 */
            wr32(m, self + 0x3Cu, 0x30000u);                     /* 0x01B158 */
            wr32(m, self + 0x40u, 0xFFFFC000u);                  /* 0x01B160 */
            r->d[7] = 0u;                                        /* 0x01B168 */
            if (rd8(m, self + 0xCu) & 1u)                        /* 0x01B16A..0x01B170 */
                wr32(m, self + 0x34u, 0xFFFD0000u);              /* 0x01B172 */

            for (;;) {
                push_long(m, r, 0x01B1BAu);                      /* 0x01B1B6 */
                if (Kk_0066DE(m, r) < 0)
                    return -1;
                if (rd16(m, self + 0x5Eu))                        /* 0x01B178..0x01B17C */
                    break;
                if ((uint16_t)r->d[7] == 0u && rd32(m, self + 8u) == 0u) { /* 0x01B196..0x01B19E */
                    wr32(m, self + 0x34u, 0u);                   /* 0x01B1A0 */
                    wr32(m, self + 0x3Cu, 0u);                   /* 0x01B1A4 */
                    wr32(m, self + 0x40u, 0u);                   /* 0x01B1A8 */
                    r->a[4] += 16u;                              /* 0x01B1AC */
                    wr16(m, self + 0x62u, 0u);                   /* 0x01B1B0 */
                    r->d[7] = UINT32_MAX;                        /* 0x01B1B4 */
                }
            }
            wr8(m, self + 3u, rd8(m, self + 3u) & ~1u);           /* 0x01B17E */
            wr16(m, self + 0x5Eu, 0u);                           /* 0x01B184 */
            wr16(m, self + 0xCu, rd16(m, self + 0xCu) ^ 0x100u); /* 0x01B188 */
            wr16(m, self + 0xA8u, 0u);                           /* 0x01B18E */
            return 0;                                            /* 0x01B192 bra.w $1a0ea */
        }
    }

    if (rd16(m, self + 0x5Eu) == 0u)                              /* 0x01AF7C..0x01AF80 */
        return -1;                                               /* 0x01AF94 (no capture reaches it yet, not counted) */
    wr8(m, self + 3u, rd8(m, self + 3u) & ~1u);                   /* 0x01AF82 */
    wr16(m, self + 0x5Eu, 0u);                                   /* 0x01AF88 */
    wr16(m, self + 0xA8u, 0u);                                   /* 0x01AF8C */
    return 0;                                                    /* 0x01AF90 bra.w $1a0ea */
}

