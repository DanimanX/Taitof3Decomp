/* ROM 0x0B05F2: allocate and initialize an enemy of the requested type. */
#include "bb_auto.h"

/* ROM 0x0174B2: find the first free slot and return its address and index. */
static void find_slot(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x0107u);                 /* 0x0174B2 */
    uint32_t slot = rd32(m, r->a[7] + 0x1Cu);  /* 0x0174B6 */
    uint16_t last = rd16(m, r->a[7] + 0x18u);  /* 0x0174BA */
    int16_t stride = (int16_t)rd16(m, r->a[7] + 0x1Au); /* 0x0174BE */
    for (unsigned i = 0u; i <= last; ++i, slot += (uint32_t)stride) { /* 0x0174C2, 0x0174F0-0x0174F4 */
        if (!(rd8(m, slot) & 0x80u)) {         /* 0x0174C4-0x0174C8 */
            wr32(m, slot, 0u);                 /* 0x0174CA-0x0174DA */
            wr8(m, slot + 0x0Fu, 0u);          /* 0x0174E0 */
            wr32(m, r->a[7] + 0x14u, slot);    /* 0x0174E6 */
            wr16(m, r->a[7] + 0x18u, (uint16_t)i); /* 0x0174EA */
            break;                            /* 0x0174EE */
        }
    }
    r->a[7] += 20u;                            /* 0x0174F8-0x0174FC */
}

static int set_initial_mode(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_word(m, r, 4u);
    push_long(m, r, ret);
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 10u;                            /* discard args and return from initializer */
    return 0;
}

/* ROM 0x0B7950: initialize enemy type 0x12. */
static int init_0B7950(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a5 = r->a[5];
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0B7950 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0B7956 */
    wr8(m, a6 + 3u, 0xC0u);                   /* 0x0B795C */
    wr8(m, a6 + 0xFu, 1u);                    /* 0x0B7962 */
    wr16(m, a6 + 4u, 0xC27u);                 /* 0x0B7968 */
    wr16(m, a6 + 0x10u, 0u);                  /* 0x0B796E */
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a5 + 0x6E1Au) - 1u)); /* 0x0B7972-0x0B7978 */
    wr8(m, a6 + 0xEu, rd8(m, a5 + 0x6E20u));  /* 0x0B797C */
    wr16(m, a6 + 0x18u, 0x1818u);             /* 0x0B7982 */
    wr16(m, a6 + 0x60u, 0x50u);               /* 0x0B7988 */
    return set_initial_mode(m, r, 0x0B799Au); /* 0x0B798E-0x0B799E */
}

/* ROM 0x0B7A9C: initialize enemy type 0x13. */
static int init_0B7A9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a5 = r->a[5];
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0B7A9C */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0B7AA2 */
    wr8(m, a6 + 3u, 0xC0u);                   /* 0x0B7AA8 */
    wr8(m, a6 + 0xFu, 1u);                    /* 0x0B7AAE */
    wr16(m, a6 + 4u, 0xC24u);                 /* 0x0B7AB4 */
    wr16(m, a6 + 0x10u, 0u);                  /* 0x0B7ABA */
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a5 + 0x6E1Au) - 2u)); /* 0x0B7ABE-0x0B7AC4 */
    wr8(m, a6 + 0xEu, 0xAAu);                /* 0x0B7AC8 */
    wr16(m, a6 + 0x18u, 0x3B3Bu);             /* 0x0B7ACE */
    wr16(m, a6 + 0x16u, 6u);                  /* 0x0B7AD4 */
    wr16(m, a6 + 0x66u, 0u);                  /* 0x0B7ADA */
    return set_initial_mode(m, r, 0x0B7AEAu); /* 0x0B7ADE-0x0B7AEE */
}

/* ROM 0x0B7C0A: initialize enemy type 0x14 and enter the common setup. */
/* ROM 0x0B7C18: initialize enemy type 0x15 and enter the common setup. */
static int init_0B7C(const f3mem_t *m, f3regs_t *r, uint32_t entry)
{
    uint32_t a6 = r->a[6], a5 = r->a[5];
    uint8_t flags = rd8(m, a6 + 0x72u);
    if (entry == 0x0B7C0Au) {
        wr8(m, a6 + 0x72u, (uint8_t)(flags | 8u)); /* 0x0B7C0A */
        wr16(m, a6 + 4u, 0xC22u);              /* 0x0B7C10-0x0B7C16 */
    } else {
        wr8(m, a6 + 0x72u, (uint8_t)(flags & ~8u)); /* 0x0B7C18 */
        wr16(m, a6 + 4u, 0xC26u);              /* 0x0B7C1E */
    }
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0B7C24 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0B7C2A */
    wr8(m, a6 + 3u, 0xC0u);                   /* 0x0B7C30 */
    wr8(m, a6 + 0xFu, 1u);                    /* 0x0B7C36 */
    wr16(m, a6 + 0x10u, 0u);                  /* 0x0B7C3C */
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a5 + 0x6E1Au) - 4u)); /* 0x0B7C40-0x0B7C46 */
    wr8(m, a6 + 0xEu, 0xAAu);                /* 0x0B7C4A */
    wr16(m, a6 + 0x18u, 0x3A3Au);             /* 0x0B7C50 */
    wr16(m, a6 + 0x16u, 6u);                  /* 0x0B7C56 */
    return set_initial_mode(m, r, 0x0B7C68u); /* 0x0B7C5C-0x0B7C6C */
}

/* ROM 0x0B8036: initialize enemy type 0x16. */
static int init_0B8036(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a5 = r->a[5];
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0B8036 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0B803C */
    wr8(m, a6 + 3u, 0x80u);                   /* 0x0B8042 */
    wr8(m, a6 + 0xFu, 1u);                    /* 0x0B8048 */
    wr16(m, a6 + 0x18u, 0x797Au);             /* 0x0B804E */
    wr16(m, a6 + 0x16u, 6u);                  /* 0x0B8054 */
    wr8(m, a6 + 0xEu, 0u);                    /* 0x0B805A */
    wr16(m, a6 + 0x10u, 0u);                  /* 0x0B805E */
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a5 + 0x6E1Au) - 0x10u)); /* 0x0B8062-0x0B8068 */
    wr16(m, a6 + 0x60u, 1u);                  /* 0x0B806E */
    wr16(m, a6 + 0x66u, 0u);                  /* 0x0B8074 */
    return set_initial_mode(m, r, 0x0B8084u); /* 0x0B8078-0x0B8088 */
}

/* ROM 0x0B7E82: initialize enemy type 0x17, including its launch velocity. */
static int init_0B7E82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a5 = r->a[5];
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0B7E82 */
    wr8(m, a6 + 3u, 0x80u);                   /* 0x0B7E88 */
    wr8(m, a6 + 0xFu, 1u);                    /* 0x0B7E8E */
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a5 + 0x6E1Au) - 0x10u)); /* 0x0B7E94-0x0B7E9A */
    wr16(m, a6 + 4u, 0xC32u);                 /* 0x0B7EA0 */
    wr16(m, a6 + 0x18u, 0x1111u);             /* 0x0B7EA6 */
    wr16(m, a6 + 0x16u, 0u);                  /* 0x0B7EAC */
    push_word(m, r, rd16(m, a5 + 0x6E1Cu));   /* 0x0B7EB0 */
    push_word(m, r, 0x200u);                  /* 0x0B7EB4 */
    push_long(m, r, 0u);                       /* 0x0B7EB8 */
    push_long(m, r, 0u);                       /* 0x0B7EBE */
    push_long(m, r, 0x0B7ECAu);                /* 0x0B7EC4 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    r->d[3] = rd32(m, r->a[7] + 4u);          /* 0x0B7ECA */
    r->d[4] = rd32(m, r->a[7]);               /* 0x0B7ECE */
    r->a[7] += 12u;                            /* 0x0B7ED0 */
    r->a[0] = rd32(m, a5 + 0x6CFCu);          /* 0x0B7ED4 */
    if (rd8(m, r->a[0] + 3u) & 1u)            /* 0x0B7ED8-0x0B7EDE */
        r->d[3] = 0u - r->d[3];                /* 0x0B7EE0 */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[3]); /* 0x0B7EE2 */
    wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) + r->d[4]); /* 0x0B7EE6 */
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 2); /* 0x0B7EEA */
    r->d[4] = (uint32_t)((int32_t)r->d[4] >> 2); /* 0x0B7EEC */
    wr32(m, a6 + 0x68u, r->d[3]);             /* 0x0B7EEE */
    wr32(m, a6 + 0x6Cu, r->d[4]);             /* 0x0B7EF2 */
    wr16(m, a6 + 0x64u, rd16(m, a5 + 0x6E1Eu)); /* 0x0B7EF6 */
    wr8(m, a6 + 0x64u, 6u);                   /* 0x0B7EFC */
    wr32(m, a6 + 0x26u, 0x0B6B0Cu);           /* 0x0B7F02 */
    wr32(m, a6 + 0x2Au, 0x0B6B0Cu);           /* 0x0B7F0A */
    wr16(m, a6 + 0x2Eu, 0u);                  /* 0x0B7F12 */
    return set_initial_mode(m, r, 0x0B7F22u); /* 0x0B7F16-0x0B7F26 */
}

/* ROM 0x0BAB9C: initialize enemy type 0x1A. */
static int init_0BAB9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a5 = r->a[5];
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0BAB9C */
    wr8(m, a6 + 3u, 0xC0u);                   /* 0x0BABA2 */
    wr8(m, a6 + 0xFu, 1u);                    /* 0x0BABA8 */
    wr16(m, a6 + 0x16u, 6u);                  /* 0x0BABAE */
    wr16(m, a6 + 0x10u, 0u);                  /* 0x0BABB4 */
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a5 + 0x6E44u) - 1u)); /* 0x0BABB8-0x0BABBE */
    wr8(m, a6 + 0xEu, rd8(m, a5 + 0x6E46u));  /* 0x0BABC2 */
    wr16(m, a6 + 0x18u, 0x6F6Fu);             /* 0x0BABC8 */
    wr16(m, a6 + 0x60u, 0xFu);                /* 0x0BABCE */
    return set_initial_mode(m, r, 0x0BABE0u); /* 0x0BABD4-0x0BABE4 */
}

static int initialize(const f3mem_t *m, f3regs_t *r)
{
    switch (r->a[2]) {                         /* 0x0B0658 jsr (a2) */
    case 0x0B7950u: return init_0B7950(m, r);
    case 0x0B7A9Cu: return init_0B7A9C(m, r);
    case 0x0B7C0Au:
    case 0x0B7C18u: return init_0B7C(m, r, r->a[2]);
    case 0x0B8036u: return init_0B8036(m, r);
    case 0x0B7E82u: return init_0B7E82(m, r);
    case 0x0BAB9Cu: return init_0BAB9C(m, r);
    default: return -1;
    }
}

int Bb_0B05F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x5EFFu);                 /* 0x0B05F2 */
    uint32_t frame = r->a[7];
    push_long(m, r, r->a[5] - 0x3EB8u);       /* 0x0B05F6 */
    push_word(m, r, 0x80u);                   /* 0x0B05FA */
    push_word(m, r, 0xFu);                    /* 0x0B05FE */
    push_long(m, r, 0u);                       /* 0x0B0602 */
    push_long(m, r, 0x0B060Eu);                /* 0x0B0608 */
    find_slot(m, r);
    uint32_t enemy = rd32(m, r->a[7]);         /* 0x0B060E */
    r->a[0] = enemy;
    r->a[7] += 12u;                            /* 0x0B0610 */
    if (enemy == 0u) {                         /* 0x0B0614-0x0B061A */
        r->sr |= 1u;                          /* 0x0B0696 */
        r->a[7] = sp + 4u;                     /* 0x0B0692, 0x0B069A */
        return 0;
    }
    wr32(m, enemy, 0u);                        /* 0x0B061C */
    wr8(m, enemy, 0x84u);                     /* 0x0B061E */
    uint16_t type = rd16(m, frame + 0x3Cu);    /* 0x0B0622 */
    r->d[1] = set_word(r->d[1], type);
    wr16(m, enemy + 8u, 0u);                   /* 0x0B0626 */
    wr16(m, enemy + 0xCu, 0u);                 /* 0x0B062A */
    wr16(m, enemy + 6u, rd16(m, frame + 0x3Au)); /* 0x0B062E */
    wr16(m, enemy + 0xAu, rd16(m, frame + 0x38u)); /* 0x0B0634 */
    uint32_t entry = 0x051BD0u + (uint32_t)(int32_t)(int16_t)type * 8u;
    wr32(m, enemy + 0x22u, rd32(m, entry + 4u)); /* 0x0B063A */
    r->a[3] = rd32(m, entry);                  /* 0x0B0644 */
    r->a[2] = rd32(m, r->a[3]);                /* 0x0B064C */
    r->a[3] += 4u;
    wr32(m, enemy + 0x32u, r->a[3]);           /* 0x0B064E */
    push_movem(m, r, 0x4100u);                 /* 0x0B0652 */
    r->a[6] = enemy;                           /* 0x0B0656 */
    push_long(m, r, 0x0B065Au);                /* 0x0B0658 */
    if (initialize(m, r) < 0)
        return -1;
    r->a[0] = rd32(m, r->a[7]);                /* 0x0B065A */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    push_long(m, r, enemy);                    /* 0x0B065E */
    push_word(m, r, rd16(m, enemy + 0x3Eu));   /* 0x0B0660 */
    push_long(m, r, 0x0B066Au);                /* 0x0B0664 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0B066A */
    wr16(m, enemy + 0x54u, rd16(m, enemy + 0x3Eu)); /* 0x0B066E */
    wr32(m, enemy + 0x40u, 0u);                /* 0x0B0674 */
    push_long(m, r, enemy);                    /* 0x0B067C */
    push_long(m, r, 0x0B0684u);                /* 0x0B067E */
    if (Bb_01B34E(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0B0684 */
    for (unsigned i = 0; i < 8; ++i)           /* 0x0B0688 movem.l */
        r->d[i] = rd32(m, frame + i * 4u);
    for (unsigned i = 1; i <= 4; ++i)
        r->a[i] = rd32(m, frame + 28u + i * 4u);
    r->a[6] = rd32(m, frame + 48u);
    r->sr &= (uint16_t)~1u;                    /* 0x0B068C */
    r->a[7] = sp + 4u;                         /* 0x0B0690 */
    return 0;
}
