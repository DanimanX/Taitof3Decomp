/* ROM 0x01EB78: run the fighter's throw, reposition the defender, and reset the attacker on landing. */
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

/* ROM 0x01EB6A: advance one throw frame while preserving D6, A1 and A3. */
static int advance_throw(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[3]);                                      /* 0x01EB6A */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x01EB72u);                                    /* 0x01EB6E */
    if (Kk_0066DE(m, r) < 0)
        return -1;
    r->d[6] = rd32(m, r->a[7]);                                    /* 0x01EB72 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 16u;                                                /* 0x01EB76 rts */
    return 0;
}

/* ROM 0x005A70: reset the attacker on landing and load its continuation. */
static int land(const f3mem_t *m, f3regs_t *r)
{
    uint32_t self = r->a[2];
    uint16_t sound;

    r->d[7] = 0u;                                                  /* 0x005A70..0x005A72 */
    wr16(m, self + 0x5Au, 8u);                                     /* 0x005A76 */
    push_long(m, r, 0x005A80u);                                    /* 0x005A7C */
    if (Kk_0066D0(m, r) < 0)
        return -1;

    push_long(m, r, 0x005A84u);                                    /* 0x005A80 */
    r->a[0] = 0x005B52u;                                           /* 0x005B2A */
    sound = rd16(m, r->a[0] + (int16_t)(rd16(m, self + 0x56u) * 2u)); /* 0x005B2E..0x005B34 */
    r->d[0] = set_word(r->d[0], sound);
    if ((int16_t)sound >= 0)                                       /* 0x005B38 */
        return -1;                                                 /* 0x005B3A (no capture reaches it yet, not counted) */
    r->a[7] += 4u;                                                 /* 0x005B50 */

    wr8(m, self + 3u, rd8(m, self + 3u) & ~0x86u);                 /* 0x005A84..0x005A90 */
    wr32(m, self + 8u, 0u);                                        /* 0x005A96 */
    wr32(m, self + 0x34u, 0u);                                     /* 0x005A9A */
    wr32(m, self + 0x38u, 0u);                                     /* 0x005A9E */
    wr32(m, self + 0x3Cu, 0u);                                     /* 0x005AA2 */
    wr32(m, self + 0x40u, 0u);                                     /* 0x005AA6 */
    wr16(m, self + 0x96u, 0u);                                     /* 0x005AAA */
    wr16(m, self + 0x98u, 0u);                                     /* 0x005AAE */
    wr16(m, self + 0x9Cu, 0u);                                     /* 0x005AB2 */
    wr16(m, self + 0xA0u, 0u);                                     /* 0x005AB6 */
    wr16(m, self + 0xA2u, 0u);                                     /* 0x005ABA */
    wr16(m, self + 0xA4u, 0u);                                     /* 0x005ABE */
    wr16(m, self + 0x62u, 0u);                                     /* 0x005AC2 */
    wr16(m, self + 0x58u, 0u);                                     /* 0x005AC6 */
    wr16(m, self + 0x5Cu, 0u);                                     /* 0x005ACA */
    wr16(m, self + 0x1Cu, rd16(m, self + 0xBCu));                    /* 0x005ACE */
    wr16(m, self + 0x1Eu, rd16(m, self + 0x20u));                    /* 0x005AD4 */
    wr16(m, self + 0xA8u, 0u);                                     /* 0x005ADA */
    wr16(m, self + 0x10u, 0xAu);                                   /* 0x005ADE */
    if (rd16(m, self + 0x5Eu) == 0u)                               /* 0x005AE4..0x005AE8 */
        return -1;                                                 /* 0x005B06 (no capture reaches it yet, not counted) */
    wr8(m, self, rd8(m, self) & ~0x80u);                           /* 0x005AEA..0x005AF6 */
    wr16(m, self + 0x5Eu, 0u);                                     /* 0x005AFC */
    r->a[0] = rd32(m, self + 0x78u);                               /* 0x005B00 */
    return 0;                                                      /* 0x005B04 jmp (a0) */
}

static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t id, uint32_t resume)
{
    push_long(m, r, r->d[0]);                                      /* 0x01EB8A / 0x01EC86 / 0x01EC98 */
    r->d[0] = set_word(r->d[0], id);                               /* 0x01EB8E / 0x01EC8A / 0x01EC9C */
    push_long(m, r, resume);                                      /* 0x01EB92 / 0x01EC8E / 0x01ECA0 */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01EB98 / 0x01EC94 / 0x01ECA6 */
    r->a[7] += 4u;
    return 0;
}

int Kk_01EB78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t self = r->a[2];
    uint32_t opponent = r->a[3];
    uint16_t facing;

    push_long(m, r, r->d[0]);                                      /* 0x01EB78 */
    r->d[0] = set_word(r->d[0], rd16(m, opponent + 0x14u));          /* 0x01EB7C */
    push_long(m, r, 0x01EB86u);                                    /* 0x01EB80 */
    if (Kk_007C2E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01EB86 */
    r->a[7] += 4u;
    if (play_sound(m, r, 0xACu, 0x01EB98u) < 0)
        return -1;

    wr16(m, opponent + 0x1Au, 0x29u);                              /* 0x01EB9C */
    wr8(m, opponent, rd8(m, opponent) | 5u);                       /* 0x01EBA2..0x01EBA8 */
    wr8(m, self + 2u, rd8(m, self + 2u) | 4u);                     /* 0x01EBAE */
    wr8(m, self + 3u, rd8(m, self + 3u) & ~0xCu);                   /* 0x01EBB4..0x01EBBA */
    wr16(m, self + 0x5Au, 0x51u);                                  /* 0x01EBC0 */
    wr16(m, opponent + 0x5Au, 0u);                                 /* 0x01EBC6 */
    facing = rd16(m, self + 0xCu) ^ 0x100u;                        /* 0x01EBCA */
    wr16(m, self + 0xCu, facing);
    wr16(m, opponent + 0xCu, facing);                              /* 0x01EBD0 */
    wr32(m, opponent + 4u, rd32(m, self + 4u));                     /* 0x01EBD6 */
    wr32(m, self + 0x34u, 0u);                                     /* 0x01EBDC */
    wr32(m, self + 0x38u, 0u);                                     /* 0x01EBE0 */
    wr32(m, self + 0x3Cu, 0u);                                     /* 0x01EBE4 */
    wr32(m, self + 0x40u, 0u);                                     /* 0x01EBE8 */
    wr16(m, self + 0x62u, 0u);                                     /* 0x01EBEC */
    wr16(m, self + 0x10u, 0xBu);                                   /* 0x01EBF0 */
    wr16(m, opponent + 0x10u, 0xAu);                               /* 0x01EBF6 */
    r->d[6] = set_word(r->d[6], rd16(m, self + 0x1Cu));              /* 0x01EBFC */
    wr16(m, self + 0x1Eu, 0u);                                     /* 0x01EC00 */
    push_long(m, r, 0x01EC08u);                                    /* 0x01EC04 */
    if (Kk_0066D0(m, r) < 0)
        return -1;

    while (rd8(m, r->a[4] + 6u) != 1u) {                          /* 0x01EC08..0x01EC0E */
        push_long(m, r, 0x01EC14u);                               /* 0x01EC10..0x01EC14 */
        if (Kk_01EB46(m, r) < 0)
            return -1;
    }

    push_long(m, r, r->a[1]);                                      /* 0x01EC16 */
    wr16(m, opponent + 0x1Au, 0x29u);                              /* 0x01EC18 */
    r->a[0] = r->a[4];                                             /* 0x01EC1E */
    r->a[1] = opponent;                                            /* 0x01EC20 */
    push_long(m, r, 0x01EC28u);                                    /* 0x01EC22 */
    if (Kk_03CF3E(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x32u);                            /* 0x01EC28 */
    push_long(m, r, 0x01EC32u);                                    /* 0x01EC2C */
    wr16(m, opponent + 0xEAu, rd16(m, opponent + 0xEAu) + 0x32u);    /* 0x007C68 */
    r->a[7] += 4u;                                                 /* 0x007C6C */
    r->d[0] = set_word(r->d[0], 0x3Cu);                            /* 0x01EC32 */
    push_long(m, r, 0x01EC3Cu);                                    /* 0x01EC36 */
    wr16(m, opponent + 0xECu, rd16(m, opponent + 0xECu) + 0x3Cu);    /* 0x007C6E */
    r->a[7] += 4u;                                                 /* 0x007C72 */
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x01EC3C */
    r->a[7] += 4u;
    push_long(m, r, 0x01EC44u);                                    /* 0x01EC3E */
    if (Kk_01E9B0(m, r) < 0)
        return -1;
    push_long(m, r, 0x01EC48u);                                    /* 0x01EC44 */
    if (Kk_01EB46(m, r) < 0)
        return -1;
    facing = rd16(m, opponent + 0xCu) ^ 0x100u;                    /* 0x01EC48..0x01EC4C */
    r->d[0] = set_word(r->d[0], facing);
    wr16(m, opponent + 0xCu, facing);                              /* 0x01EC50 */
    wr16(m, opponent + 0x84u, facing);                             /* 0x01EC54 */
    wr16(m, opponent + 0x1Au, 0x29u);                              /* 0x01EC58 */
    push_long(m, r, 0x01EC62u);                                    /* 0x01EC5E */
    if (Kk_01E98C(m, r) < 0)
        return -1;

    push_long(m, r, opponent);                                    /* 0x01EC62 */
    push_word(m, r, rd16(m, opponent + 0x14u));                     /* 0x01EC64 */
    push_long(m, r, 0x01EC6Cu);                                    /* 0x01EC68 */
    if (spawn_defender_task(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                 /* 0x01EC6C */
    wr16(m, self + 0x1Eu, rd16(m, self + 0x20u));                    /* 0x01EC6E */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                              /* 0x01EC74 */
    push_long(m, r, 0x01EC7Cu);                                    /* 0x01EC78 */
    if (Kk_01EB46(m, r) < 0)
        return -1;
    wr8(m, self + 2u, rd8(m, self + 2u) & ~4u);                    /* 0x01EC7C */
    wr16(m, self + 0x1Cu, (uint16_t)r->d[6]);                       /* 0x01EC82 */
    if (play_sound(m, r, 0xAEu, 0x01EC94u) < 0 ||
        play_sound(m, r, 0x63u, 0x01ECA6u) < 0)
        return -1;

    while (rd8(m, r->a[4] + 6u) != 3u) {                          /* 0x01ECAA..0x01ECB0 */
        push_long(m, r, 0x01ECB6u);                               /* 0x01ECB2..0x01ECB6 */
        if (advance_throw(m, r) < 0)
            return -1;
    }
    wr32(m, self + 0x40u, rd32(m, self + 0x50u));                    /* 0x01ECB8 */
    while ((int32_t)rd32(m, self + 8u) > 0) {                     /* 0x01ECBE..0x01ECC2 */
        push_long(m, r, 0x01ECC8u);                               /* 0x01ECC4..0x01ECC8 */
        if (advance_throw(m, r) < 0)
            return -1;
    }
    wr8(m, self + 3u, rd8(m, self + 3u) & ~1u);                    /* 0x01ECCA */
    return land(m, r);                                             /* 0x01ECD0 */
}
