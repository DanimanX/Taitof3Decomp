/* ROM 0x0DD16E: step boss movement or attack, then process damage. */
#include "bb_auto.h"

/* ROM 0x0DD19C: rise until Y reaches 0x98, then start the next animation. */
static int rise(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t y = (uint16_t)(rd16(m, a6 + 0xAu) - 1u);
    wr16(m, a6 + 0xAu, y);                           /* 0x0DD19C */
    if ((int16_t)y <= 0x98) {                        /* 0x0DD1A0-0x0DD1A6 */
        wr8(m, a6 + 0x73u, rd8(m, a6 + 0x73u) + 1u); /* 0x0DD1A8 */
        wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x20u);   /* 0x0DD1AC */
        wr16(m, a6 + 0x64u, rd16(m, a6 + 0x78u));   /* 0x0DD1B2 */
        wr32(m, a6 + 0x26u, 0x0DC6A4u);             /* 0x0DD1B8 */
        wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));   /* 0x0DD1C0 */
        wr16(m, a6 + 0x2Eu, 0u);                    /* 0x0DD1C6 */
    }
    r->a[7] += 4u;                                   /* 0x0DD1CA */
    return 0;
}

/* ROM 0x0DD1CC: wait for the animation flag, then face the target player. */
static int face_player(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (rd8(m, a6 + 2u) & 0x80u) {                  /* 0x0DD1CC-0x0DD1D2 */
        wr8(m, a6 + 0x73u, rd8(m, a6 + 0x73u) + 1u); /* 0x0DD1D4 */
        wr32(m, a6 + 0x26u, 0x0DC630u);             /* 0x0DD1D8 */
        wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));   /* 0x0DD1E0 */
        wr16(m, a6 + 0x2Eu, 0u);                    /* 0x0DD1E6 */
        r->a[0] = rd32(m, a6 + 0x7Cu);              /* 0x0DD1EA */
        uint16_t dx = (uint16_t)(rd16(m, a6 + 6u) -
                                 rd16(m, r->a[0] + 6u)); /* 0x0DD1EE-0x0DD1F2 */
        r->d[0] = set_word(r->d[0], dx);
        uint8_t facing = (dx & 0x8000u) ? 0u : 1u;  /* 0x0DD1F6 */
        wr8(m, a6 + 0x62u, facing);                  /* 0x0DD1F8, 0x0DD204 */
        wr8(m, a6 + 3u, (rd8(m, a6 + 3u) & ~1u) | facing); /* 0x0DD1FC-0x0DD20A */
    }
    r->a[7] += 4u;                                   /* 0x0DD210 */
    return 0;
}

/* ROM 0x0DD368: move horizontally and change direction on wall contact. */
static void walk(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t direction = rd8(m, a6 + 0x62u) != 0u;    /* 0x0DD368-0x0DD36C */
    uint32_t x = rd32(m, a6 + 6u);

    wr32(m, a6 + 6u, direction ? x - r->d[5] : x + r->d[5]); /* 0x0DD36E, 0x0DD38E */
    wr8(m, a6 + 3u, (rd8(m, a6 + 3u) & ~1u) | direction); /* 0x0DD372, 0x0DD392 */
    if (rd8(m, a6 + 1u) & (direction ? 8u : 4u)) {  /* 0x0DD378-0x0DD37E, 0x0DD398-0x0DD39E */
        direction ^= 1u;
        wr8(m, a6 + 0x62u, direction);              /* 0x0DD380, 0x0DD3A0 */
        wr8(m, a6 + 3u, (rd8(m, a6 + 3u) & ~1u) | direction); /* 0x0DD386-0x0DD38C, 0x0DD3A4 */
    }
    r->a[7] += 4u;                                   /* 0x0DD3AA */
}

/* ROM 0x0DD212: patrol and enable the attack when its delay expires. */
static void patrol(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    push_long(m, r, 0x0DD216u);                       /* 0x0DD212 */
    walk(m, r);
    uint16_t timer = (uint16_t)(rd16(m, a6 + 0x64u) - 1u);
    wr16(m, a6 + 0x64u, timer);                       /* 0x0DD216 */
    if (timer & 0x8000u) {                           /* 0x0DD21A */
        r->d[0] = set_word(r->d[0], rd16(m, a6 + 0x78u)); /* 0x0DD21E */
        wr16(m, a6 + 0x64u, (uint16_t)r->d[0]);      /* 0x0DD222 */
        wr8(m, a6 + 0x76u, rd8(m, a6 + 0x76u) | 0x40u); /* 0x0DD226 */
    }
    r->a[7] += 4u;                                   /* 0x0DD22C */
}

/* ROM 0x0DD24E: switch to the attack windup animation. */
static void wind_up(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr32(m, a6 + 0x26u, 0x0DC674u);                 /* 0x0DD24E */
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));       /* 0x0DD256 */
    wr16(m, a6 + 0x2Eu, 0u);                         /* 0x0DD25C */
    wr8(m, a6 + 0x74u, rd8(m, a6 + 0x74u) + 1u);     /* 0x0DD260 */
    r->a[7] += 4u;                                   /* 0x0DD264 */
}

/* ROM 0x0DD33A: load the attack repeat count from the difficulty table. */
static void load_repeat_count(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd16(m, r->a[5] + 0x6D3Cu);           /* 0x0DD33A-0x0DD33C */
    uint32_t index = (uint32_t)(int32_t)(int16_t)r->d[0];
    wr8(m, r->a[6] + 0x71u, rd8(m, 0x0DD348u + index)); /* 0x0DD340 */
    r->a[7] += 4u;                                   /* 0x0DD346 */
}

/* ROM 0x0DD266: wait for windup completion, then start the attack timer. */
static void start_attack(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (rd8(m, a6 + 2u) & 0x80u) {                  /* 0x0DD266-0x0DD26C */
        r->d[0] = rd32(m, a6 + 6u);                  /* 0x0DD26E */
        r->d[1] = rd32(m, a6 + 0xAu) - 0x500000u;    /* 0x0DD272-0x0DD276 */
        wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x10u);   /* 0x0DD27C */
        push_long(m, r, 0x0DD286u);                   /* 0x0DD282 */
        load_repeat_count(m, r);
        wr16(m, a6 + 0x64u, 0x10u);                 /* 0x0DD286 */
        wr8(m, a6 + 0x74u, rd8(m, a6 + 0x74u) + 1u); /* 0x0DD28C */
    }
    r->a[7] += 4u;                                   /* 0x0DD290 */
}

/* ROM 0x042694: dispatch the two attack effects, which take zero extra words. */
static int spawn_attack_effect(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x471Fu);                        /* 0x042694 */
    uint32_t sp = r->a[7];
    r->a[6] = rd32(m, sp + 0x2Au);                    /* 0x042698 */
    uint16_t id = rd16(m, sp + 0x28u);
    r->d[0] = set_word(r->d[0], id);                  /* 0x04269C */
    r->a[0] = 0x0426DEu + id * 8u;                   /* 0x0426A0 */
    r->a[1] = rd32(m, r->a[0]);                       /* 0x0426A4 */
    r->a[0] += 4u;
    r->d[1] = rd32(m, sp + 0x32u);                    /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 0x2Eu);                    /* 0x0426AA */
    r->a[2] = sp + 0x38u;                             /* 0x0426AE, 0x0426B6 */
    r->d[4] = set_word(r->d[4], 0x12u);               /* 0x0426B2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu);             /* 0x0426B6-0x0426BA */
    push_long(m, r, r->a[6]);                         /* 0x0426C8 */
    push_long(m, r, r->a[1]);                         /* 0x0426CA */
    push_long(m, r, r->d[1]);                         /* 0x0426CC */
    push_long(m, r, r->d[2]);                         /* 0x0426CE */
    push_word(m, r, id);                             /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                       /* 0x0426D2 */
    if ((id == 0x61u ? Bb_0C84BC(m, r) : Bb_0C87FE(m, r)) < 0)
        return -1;
    r->a[7] += 0x12u;                                /* 0x0426D6 */
    for (unsigned i = 0; i < 5; ++i)                  /* 0x0426D8 */
        r->d[i] = rd32(m, sp + i * 4u);
    r->a[0] = rd32(m, sp + 20u);
    r->a[1] = rd32(m, sp + 24u);
    r->a[2] = rd32(m, sp + 28u);
    r->a[6] = rd32(m, sp + 32u);
    r->a[7] += 40u;                                  /* 0x0426D8-0x0426DC */
    return 0;
}

/* ROM 0x0DD292: emit a pair of effects each time the attack timer expires. */
static int repeat_attack(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x10u);       /* 0x0DD292 */
    uint16_t timer = (uint16_t)(rd16(m, a6 + 0x64u) - 1u);
    wr16(m, a6 + 0x64u, timer);                       /* 0x0DD298 */
    if (timer & 0x8000u) {                           /* 0x0DD29C */
        wr16(m, a6 + 0x64u, 0x28u);                 /* 0x0DD2A0 */
        r->d[0] = rd32(m, a6 + 6u);                  /* 0x0DD2A6 */
        r->d[1] = rd32(m, a6 + 0xAu) - 0x500000u;    /* 0x0DD2AA-0x0DD2AE */
        for (unsigned i = 0; i < 2; ++i) {
            push_word(m, r, 0u);                     /* 0x0DD2B4, 0x0DD2CC */
            push_long(m, r, r->d[0]);                /* 0x0DD2B8, 0x0DD2D0 */
            push_long(m, r, r->d[1]);                /* 0x0DD2BA, 0x0DD2D2 */
            push_long(m, r, a6);                     /* 0x0DD2BC, 0x0DD2D4 */
            push_word(m, r, (uint16_t)(0x61u + i * 2u)); /* 0x0DD2BE, 0x0DD2D6 */
            push_long(m, r, 0x0DD2C8u + i * 0x18u); /* 0x0DD2C2, 0x0DD2DA */
            if (spawn_attack_effect(m, r) < 0)
                return -1;
            r->a[7] += 0x10u;                        /* 0x0DD2C8, 0x0DD2E0 */
        }
        uint8_t repeats = (uint8_t)(rd8(m, a6 + 0x71u) - 1u);
        wr8(m, a6 + 0x71u, repeats);                 /* 0x0DD2E4 */
        if (repeats & 0x80u) {                       /* 0x0DD2E8 */
            wr8(m, a6 + 0x71u, 5u);                 /* 0x0DD2EA */
            wr16(m, a6 + 0x64u, rd16(m, a6 + 0x78u)); /* 0x0DD2F0 */
            wr8(m, a6 + 2u, rd8(m, a6 + 2u) & ~0x10u); /* 0x0DD2F6 */
            wr32(m, a6 + 0x26u, 0x0DC6A4u);         /* 0x0DD2FC */
            wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u)); /* 0x0DD304 */
            wr16(m, a6 + 0x2Eu, 0u);                /* 0x0DD30A */
            wr8(m, a6 + 0x74u, rd8(m, a6 + 0x74u) + 1u); /* 0x0DD30E */
        }
    }
    r->a[7] += 4u;                                   /* 0x0DD312 */
    return 0;
}

/* 0x0DD314: finish the attack when the animation completes. */
static void finish_attack(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (rd8(m, a6 + 2u) & 0x80u) {                  /* 0x0DD314-0x0DD31A */
        wr8(m, a6 + 0x76u, rd8(m, a6 + 0x76u) & ~0x40u); /* 0x0DD31C */
        wr8(m, a6 + 0x74u, 0u);                     /* 0x0DD322 */
        wr32(m, a6 + 0x26u, 0x0DC630u);             /* 0x0DD326 */
        wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));   /* 0x0DD32E */
        wr16(m, a6 + 0x2Eu, 0u);                    /* 0x0DD334 */
    }
    r->a[7] += 4u;                                   /* 0x0DD338 */
}

/* ROM 0x0DD22E: dispatch the four attack phases. */
static int attack(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[6] + 0x74u);              /* 0x0DD22E-0x0DD230 */
    push_long(m, r, 0x0DD23Au);                       /* 0x0DD234 */
    switch (rd32(m, 0x0DD23Eu + 4u * r->d[0])) {
    case 0x0DD24Eu: wind_up(m, r); break;
    case 0x0DD266u: start_attack(m, r); break;
    case 0x0DD292u:
        if (repeat_attack(m, r) < 0)
            return -1;
        break;
    case 0x0DD314u: finish_attack(m, r); break;
    default: return -1;
    }
    r->a[7] += 4u;                                   /* 0x0DD23A-0x0DD23C */
    return 0;
}

/* ROM 0x0DDA26: apply a hit, blink, and switch to the defeat handler at zero health. */
static void process_damage(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], health = r->a[5] + 0x6F0Cu;
    uint8_t properties = rd8(m, a6 + 0x76u);
    wr8(m, a6 + 0xEu, properties & 1u ? 0xAEu : 0xAAu); /* 0x0DDA26-0x0DDA36 */
    uint8_t blink = rd8(m, a6 + 0x72u);              /* 0x0DDA3C */
    if (blink != 0u) {                               /* 0x0DDA40 */
        wr8(m, a6 + 0x72u, --blink);                 /* 0x0DDA42 */
        wr8(m, a6, rd8(m, a6) ^ 4u);                 /* 0x0DDA46-0x0DDA4A */
    } else {
        wr8(m, a6, rd8(m, a6) | 4u);                 /* 0x0DDA4C */
    }
    uint8_t flags = rd8(m, a6 + 3u);
    if (flags & 0x10u) {                             /* 0x0DDA50-0x0DDA56 */
        if (!(properties & 2u)) {                    /* 0x0DDA58-0x0DDA5E */
            wr16(m, a6 + 0x60u, rd16(m, a6 + 0x60u) - 1u); /* 0x0DDA60 */
            wr16(m, health, rd16(m, health) - 1u);   /* 0x0DDA64 */
        }
        wr8(m, a6 + 3u, flags & ~0x10u);             /* 0x0DDA68 */
        if (blink == 0u)                             /* 0x0DDA6E-0x0DDA72 */
            wr8(m, a6 + 0xEu, 0x78u);               /* 0x0DDA74 */
        wr8(m, a6 + 0x72u, 4u);                     /* 0x0DDA7A */
    }
    if ((int16_t)rd16(m, a6 + 0x60u) <= 0) {         /* 0x0DDA80-0x0DDA86 */
        wr32(m, r->a[4], 0x0DCC24u);                /* 0x0DDA88 */
        wr32(m, a6 + 0x26u, 0x0DC668u);             /* 0x0DDA8E */
        wr32(m, a6 + 0x2Au, 0x0DC668u);             /* 0x0DDA96 */
        wr16(m, a6 + 0x2Eu, 0u);                    /* 0x0DDA9E */
        wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x20u);   /* 0x0DDAA2 */
        wr8(m, a6 + 0x70u, 0u);                     /* 0x0DDAA8 */
        wr8(m, a6 + 0x73u, 0u);                     /* 0x0DDAAC */
        wr8(m, a6 + 0xEu, 0xACu);                   /* 0x0DDAB0 */
    }
    r->a[7] += 4u;                                   /* 0x0DDAB6 */
}

int Bb_0DD16E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (rd8(m, a6 + 0x76u) & 0x40u) {               /* 0x0DD16E-0x0DD174 */
        push_long(m, r, 0x0DD17Au);                   /* 0x0DD176 */
        if (attack(m, r) < 0)
            return -1;
    } else {
        r->d[0] = rd8(m, a6 + 0x73u);                /* 0x0DD17C-0x0DD17E */
        push_long(m, r, 0x0DD188u);                   /* 0x0DD182 */
        switch (rd32(m, 0x0DD190u + 4u * r->d[0])) {
        case 0x0DD19Cu: rise(m, r); break;
        case 0x0DD1CCu: face_player(m, r); break;
        case 0x0DD212u: patrol(m, r); break;
        default: return -1;
        }
    }
    push_long(m, r, 0x0DD18Eu);                       /* 0x0DD17A, 0x0DD188-0x0DD18A */
    process_damage(m, r);
    r->a[7] += 4u;                                   /* 0x0DD18E */
    return 0;
}
