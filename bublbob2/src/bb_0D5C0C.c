/* ROM 0x0D5C0C: process a pending jump, then the shot timer and animation. */
#include "bb_auto.h"

/* ROM 0x01C1A6: start the enemy's jump in the requested direction. */
static int start_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t enemy = rd32(m, sp + 10u);        /* 0x01C1AA */
    uint32_t saved_d0 = r->d[0], saved_a6 = r->a[6];

    push_movem(m, r, 0x4001u);                /* 0x01C1A6 */
    r->a[6] = enemy;
    wr8(m, enemy + 1u, (uint8_t)(rd8(m, enemy + 1u) | 0x20u)); /* 0x01C1AE */
    wr32(m, enemy + 0x40u, rd32(m, sp + 4u)); /* 0x01C1B4 */
    push_long(m, r, enemy);                     /* 0x01C1BA */
    push_word(m, r, 2u);                       /* 0x01C1BC */
    push_long(m, r, 0x01C1C4u);                /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x01C1C4 */
    wr16(m, enemy + 0x48u, rd16(m, enemy + 0xAu)); /* 0x01C1C8 */
    uint8_t direction = (uint8_t)rd16(m, sp + 8u); /* 0x01C1CE */
    wr8(m, enemy + 0x52u, direction);          /* 0x01C1D2 */
    wr8(m, enemy + 0x53u, direction);          /* 0x01C1D6 */
    wr16(m, enemy + 0x56u, 0u);                /* 0x01C1DA */
    r->d[0] = saved_d0;                        /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                         /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: select the vertical velocity and set the enemy's jump mode. */
static int jump_direction(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1], saved_a6 = r->a[6];

    push_movem(m, r, 0x4003u);                  /* 0x01C16C */
    uint32_t enemy = rd32(m, sp + 6u);         /* 0x01C170 */
    uint16_t direction = rd16(m, sp + 4u);    /* 0x01C174 */
    int32_t speed = (int16_t)rd16(m, enemy + 0x4Cu); /* 0x01C178 */
    r->a[6] = enemy;
    r->d[0] = set_word(r->d[0], direction);
    r->d[1] = rd32(m, 0x01BDACu + (uint32_t)(speed * 4)); /* 0x01C17C */
    push_long(m, r, enemy);                     /* 0x01C184 */
    push_word(m, r, direction);                 /* 0x01C186 */
    push_long(m, r, r->d[1]);                   /* 0x01C188 */
    push_long(m, r, 0x01C18Eu);                 /* 0x01C18A */
    if (start_jump(m, r) < 0)
        return -1;
    r->a[7] += 10u;                            /* 0x01C18E */
    push_long(m, r, enemy);                     /* 0x01C192 */
    push_word(m, r, 2u);                       /* 0x01C194 */
    push_long(m, r, 0x01C19Cu);                 /* 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x01C19C */
    r->d[0] = saved_d0;                        /* 0x01C1A0 */
    r->d[1] = saved_d1;
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                         /* 0x01C1A4 */
    return 0;
}

/* ROM 0x0D5FC2: perform a pending jump using the enemy's facing direction. */
static int jump_if_pending(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x70u) != 0u) {         /* 0x0D5FC2-0x0D5FC6 */
        push_long(m, r, enemy);                  /* 0x0D5FC8 */
        push_word(m, r, rd8(m, enemy + 0x68u) != 0u ? 0xFFFFu : 1u); /* 0x0D5FCA-0x0D5FD6 */
        push_long(m, r, 0x0D5FE0u);             /* 0x0D5FDA */
        if (jump_direction(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x0D5FE0 */
        wr8(m, enemy + 0x70u, 0u);             /* 0x0D5FE4 */
    }
    r->a[7] += 4u;                             /* 0x0D5FE8 */
    return 0;
}

/* ROM 0x0D5F32: reload the shot timer and start firing if the target is in range. */
static void prepare_shot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], target = r->a[0];

    if (rd8(m, enemy + 0x6Du) == 0u) {          /* 0x0D5F32-0x0D5F36 */
        uint16_t time = (uint16_t)(rd16(m, enemy + 0x62u) - 1u); /* 0x0D5F38 */
        wr16(m, enemy + 0x62u, time);
        if (time & 0x8000u) {                  /* 0x0D5F3C */
            uint16_t base = rd16(m, enemy + 0x78u); /* 0x0D5F3E-0x0D5F42 */
            uint16_t reload = (uint16_t)((base << 1) + (base >> 1)); /* 0x0D5F44-0x0D5F48 */
            wr16(m, enemy + 0x62u, reload);    /* 0x0D5F4A */
            uint16_t dy = (uint16_t)(rd16(m, enemy + 0xAu) - rd16(m, target + 0xAu)); /* 0x0D5F4E-0x0D5F52 */
            if (dy & 0x8000u) dy = (uint16_t)(0u - dy); /* 0x0D5F56-0x0D5F58 */
            uint16_t dx = (uint16_t)(rd16(m, enemy + 6u) - rd16(m, target + 6u)); /* 0x0D5F5A-0x0D5F5E */
            if (dx & 0x8000u) dx = (uint16_t)(0u - dx); /* 0x0D5F62-0x0D5F64 */
            r->d[0] = set_word(r->d[0], dy);
            r->d[1] = set_word(r->d[1], dx);
            if ((int16_t)dy <= 0x80 && (dy != 0u || (int16_t)dx >= 0x40) && /* 0x0D5F66-0x0D5F74 */
                !(rd8(m, enemy + 2u) & 0x80u)) { /* 0x0D5F76-0x0D5F7C */
                wr8(m, enemy + 0x6Du, 1u);     /* 0x0D5F7E */
                wr32(m, enemy + 0x2Au, 0x0D59C8u); /* 0x0D5F84 */
                wr16(m, enemy + 0x2Eu, 0u);    /* 0x0D5F8C */
            }
        }
    }
    r->a[7] += 4u;                             /* 0x0D5F90 */
}

/* ROM 0x042694: dispatch the shot's effect (ID 0x45, zero extra arguments). */
static int spawn_shot_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t id = rd16(m, sp + 4u);            /* 0x04269C */
    uint32_t table = 0x0426DEu + (uint32_t)id * 8u; /* 0x0426A0 */
    uint32_t parent = rd32(m, sp + 6u);        /* 0x042698 */

    push_movem(m, r, 0x471Fu);                 /* 0x042694 */
    uint32_t saved = r->a[7];
    r->a[6] = parent;
    r->d[0] = set_word(r->d[0], id);
    r->a[1] = rd32(m, table);                 /* 0x0426A4 */
    r->a[0] = table + 4u;
    r->d[1] = rd32(m, sp + 0xEu);             /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 0xAu);             /* 0x0426AA */
    r->a[2] = sp + 0x14u;                     /* 0x0426AE, 0x0426B6 */
    r->d[4] = set_word(r->d[4], 0x12u);       /* 0x0426B2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu);     /* 0x0426B6-0x0426BA: zero extra args */
    push_long(m, r, parent);                    /* 0x0426C8 */
    push_long(m, r, r->a[1]);                  /* 0x0426CA */
    push_long(m, r, r->d[1]);                  /* 0x0426CC */
    push_long(m, r, r->d[2]);                  /* 0x0426CE */
    push_word(m, r, id);                       /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                /* 0x0426D2 */
    if (Bb_0C684A(m, r) < 0)
        return -1;
    r->a[7] += 0x12u;                         /* 0x0426D6 */
    for (unsigned i = 0; i < 5u; i++)
        r->d[i] = rd32(m, saved + i * 4u);     /* 0x0426D8 */
    r->a[0] = rd32(m, saved + 20u);
    r->a[1] = rd32(m, saved + 24u);
    r->a[2] = rd32(m, saved + 28u);
    r->a[6] = rd32(m, saved + 32u);
    r->a[7] = sp + 4u;                         /* 0x0426DC */
    return 0;
}

/* ROM 0x0D5F92: spawn the shot once its animation signals completion. */
static int finish_shot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 0x6Du) != 0u &&         /* 0x0D5F92-0x0D5F96 */
        (rd8(m, enemy + 2u) & 0x80u)) {        /* 0x0D5F98-0x0D5F9E */
        wr8(m, enemy + 0x6Du, 0u);             /* 0x0D5FA0 */
        push_word(m, r, 0u);                   /* 0x0D5FA4 */
        push_long(m, r, rd32(m, enemy + 6u));  /* 0x0D5FA8 */
        push_long(m, r, rd32(m, enemy + 0xAu)); /* 0x0D5FAC */
        push_long(m, r, enemy);                  /* 0x0D5FB0 */
        push_word(m, r, 0x45u);                  /* 0x0D5FB2 */
        push_long(m, r, 0x0D5FBCu);              /* 0x0D5FB6 */
        if (spawn_shot_effect(m, r) < 0)
            return -1;
        r->a[7] += 0x10u;                      /* 0x0D5FBC */
    }
    r->a[7] += 4u;                             /* 0x0D5FC0 */
    return 0;
}

int Bb_0D5C0C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0D5C10u);                /* 0x0D5C0C */
    if (jump_if_pending(m, r) < 0)
        return -1;
    push_long(m, r, 0x0D5C14u);                /* 0x0D5C10 */
    prepare_shot(m, r);
    push_long(m, r, 0x0D5C18u);                /* 0x0D5C14 */
    if (finish_shot(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0D5C18 */
    return 0;
}
