/* ROM 0x0DD752: dispatch the nine states of the boss's aerial attack. 
 * Fixed: the 0x0DD892/0x0DD95E sound-id word push that the ROM leaves on the stack.
 */
#include "bb_auto.h"

/* ROM 0x042694: dispatch an effect descriptor with zero extra argument words. */
static int dispatch_effect(const f3mem_t *m, f3regs_t *r,
                           uint16_t effect_id, uint32_t x, uint32_t y,
                           uint32_t caller_return, int (*effect)(const f3mem_t *, f3regs_t *))
{
    uint32_t sp = r->a[7];
    uint32_t boss = r->a[6];
    uint32_t saved_d[] = {r->d[0], r->d[1], r->d[2], r->d[3], r->d[4]};
    uint32_t saved_a[] = {r->a[0], r->a[1], r->a[2], r->a[6]};
    uint32_t descriptor = 0x0426DEu + 8u * effect_id; /* 0x0426A0 */

    /* Caller arguments: extra count, x, y, parent, ID. */
    push_word(m, r, 0u);
    push_long(m, r, x);
    push_long(m, r, y);
    push_long(m, r, boss);
    push_word(m, r, effect_id);
    push_long(m, r, caller_return);
    push_movem(m, r, 0x471Fu); /* 0x042694 */
    r->a[6] = boss; /* 0x042698 */
    r->d[0] = set_word(r->d[0], effect_id); /* 0x04269C */
    r->a[1] = rd32(m, descriptor); /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = x; /* 0x0426A6 */
    r->d[2] = y; /* 0x0426AA */
    r->a[2] = r->a[7] + 0x38u; /* 0x0426AE, 0x0426B6 */
    r->d[4] = set_word(r->d[4], 0x12u); /* 0x0426B2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu); /* 0x0426B6–0x0426BA */
    push_long(m, r, boss); /* 0x0426C8 */
    push_long(m, r, r->a[1]); /* 0x0426CA */
    push_long(m, r, x); /* 0x0426CC */
    push_long(m, r, y); /* 0x0426CE */
    push_word(m, r, effect_id); /* 0x0426D0 */
    push_long(m, r, 0x0426D6u); /* 0x0426D2 */
    if (effect(m, r) < 0)
        return -1;
    for (unsigned i = 0; i < 5u; ++i) /* 0x0426D6–0x0426D8 */
        r->d[i] = saved_d[i];
    for (unsigned i = 0; i < 3u; ++i)
        r->a[i] = saved_a[i];
    r->a[6] = saved_a[3];
    r->a[7] = sp; /* 0x0426DC and caller argument cleanup */
    return 0;
}

/* ROM 0x0DD79E: on animation completion, create the four attack effects. */
static int spawn_attack(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6], globals = r->a[5];
    if (!(rd8(m, boss + 2u) & 0x80u)) /* 0x0DD79E–0x0DD7A4 */
        return 0; /* 0x0DD862 */
    wr16(m, boss + 0x64u, 0x20u); /* 0x0DD7A8 */
    wr8(m, boss + 2u, rd8(m, boss + 2u) | 0x10u); /* 0x0DD7AE */
    r->d[0] = rd32(m, boss + 0xAu) - 0x500000u; /* 0x0DD7B4–0x0DD7B8 */
    if (dispatch_effect(m, r, 0x63u, rd32(m, boss + 6u), r->d[0],
                        0x0DD7D4u, Bb_0C87FE) < 0) /* 0x0DD7BE–0x0DD7D4 */
        return -1;
    wr8(m, boss + 2u, rd8(m, boss + 2u) & ~0x20u); /* 0x0DD7D8 */
    if (dispatch_effect(m, r, 0x67u, rd32(m, boss + 6u), rd32(m, boss + 0xAu),
                        0x0DD7F6u, Bb_0C88DA) < 0) /* 0x0DD7DE–0x0DD7F6 */
        return -1;
    r->d[0] = rd32(m, boss + 6u) + 0x400000u; /* 0x0DD7FA, 0x0DD802 */
    r->d[1] = rd32(m, boss + 0xAu) - 0x180000u; /* 0x0DD7FE, 0x0DD808 */
    wr8(m, globals + 0x6EA2u, 1u); /* 0x0DD80E */
    if (dispatch_effect(m, r, 0x68u, r->d[0], r->d[1],
                        0x0DD828u, Bb_0C8A12) < 0) /* 0x0DD814–0x0DD828 */
        return -1;
    r->d[0] = rd32(m, boss + 6u) - 0x400000u; /* 0x0DD82C, 0x0DD834 */
    r->d[1] = rd32(m, boss + 0xAu) - 0x180000u; /* 0x0DD830, 0x0DD83A */
    wr8(m, globals + 0x6EA2u, 0u); /* 0x0DD840 */
    if (dispatch_effect(m, r, 0x68u, r->d[0], r->d[1],
                        0x0DD85Au, Bb_0C8A12) < 0) /* 0x0DD846–0x0DD85A */
        return -1;
    wr8(m, boss + 0x74u, rd8(m, boss + 0x74u) + 1u); /* 0x0DD85E */
    return 0; /* 0x0DD862 */
}

static int attack_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    uint32_t globals = r->a[5];
    if (rd8(m, globals - 0x7E62u) == 0u &&
        rd8(m, globals + 0x21Cu) != 0u &&
        rd8(m, globals - 0x326Bu) != 2u) {
        /* 0x0DD892/0x0DD95E: the ROM pushes the id, compares it and drops it
         * again, so the word stays on the stack. */
        push_word(m, r, sound);
        r->a[7] += 2u;                              /* 0x0DD89A / 0x0DD966 */
        return 0;
    }
    wr16(m, globals - 0x32B4u, sound);
    push_word(m, r, sound);
    push_long(m, r, ret);
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    return 0;
}

/* ROM 0x0DD864: count down before the boss rises. */
static int wait_to_rise(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6];
    wr8(m, boss + 2u, rd8(m, boss + 2u) | 0x10u); /* 0x0DD864 */
    uint16_t timer = rd16(m, boss + 0x64u) - 1u; /* 0x0DD86A */
    wr16(m, boss + 0x64u, timer);
    if (timer & 0x8000u) { /* 0x0DD86E */
        wr8(m, boss + 0x74u, rd8(m, boss + 0x74u) + 1u); /* 0x0DD870 */
        r->d[0] = rd32(m, boss + 0xAu) - 0x500000u; /* 0x0DD874–0x0DD878 */
        return attack_sound(m, r, 0x5Du, 0x0DD8B0u); /* 0x0DD87E–0x0DD8B0 */
    }
    return 0; /* 0x0DD8B2 */
}

/* ROM 0x0DD8B4: rise off-screen, then line up with the target player. */
static void rise_above_player(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6];
    wr8(m, boss + 3u, rd8(m, boss + 3u) | 0x40u); /* 0x0DD8B4 */
    wr8(m, boss + 2u, rd8(m, boss + 2u) | 0x40u); /* 0x0DD8BA */
    wr8(m, boss + 2u, rd8(m, boss + 2u) | 0x10u); /* 0x0DD8C0 */
    uint16_t y = rd16(m, boss + 0xAu); /* 0x0DD8C6 */
    if ((int16_t)y > -40) { /* 0x0DD8CC */
        wr16(m, boss + 0xAu, y - 8u); /* 0x0DD8F6 */
    } else {
        wr8(m, boss + 0x74u, rd8(m, boss + 0x74u) + 1u); /* 0x0DD8CE */
        wr16(m, boss + 0x64u, 0x3Cu); /* 0x0DD8D2 */
        r->a[0] = rd32(m, boss + 0x7Cu); /* 0x0DD8D8 */
        wr16(m, boss + 6u, rd16(m, r->a[0] + 6u)); /* 0x0DD8DC */
        wr32(m, boss + 0x26u, 0x0DC690u); /* 0x0DD8E2 */
        wr32(m, boss + 0x2Au, 0x0DC690u); /* 0x0DD8EA */
        wr16(m, boss + 0x2Eu, 0u); /* 0x0DD8F0 */
    }
    /* 0x0DD8F4, 0x0DD8FC */
}

/* ROM 0x0DD8FE: count down before starting the fall. */
static void wait_to_fall(const f3mem_t *m, uint32_t boss)
{
    uint16_t timer = rd16(m, boss + 0x64u) - 1u; /* 0x0DD8FE */
    wr16(m, boss + 0x64u, timer);
    if (timer & 0x8000u) { /* 0x0DD902 */
        wr8(m, boss + 0x74u, rd8(m, boss + 0x74u) + 1u); /* 0x0DD904 */
        wr32(m, boss + 0x6Cu, 0x80000u); /* 0x0DD908 */
    }
    /* 0x0DD910 rts */
}

/* ROM 0x0DD912: accelerate downward and trigger the impact at y=0xD4. */
static int fall_and_hit(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6], globals = r->a[5];
    if ((int16_t)rd16(m, boss + 0xAu) >= 0xD4) { /* 0x0DD912–0x0DD918 */
        wr8(m, boss + 0x74u, rd8(m, boss + 0x74u) + 1u); /* 0x0DD91A */
        wr16(m, boss + 0xAu, 0xD4u); /* 0x0DD91E */
        wr16(m, boss + 0x64u, 0x40u); /* 0x0DD924 */
        wr8(m, globals + 0x6EA1u, 0u); /* 0x0DD92A */
        if (dispatch_effect(m, r, 0x2Fu, rd32(m, boss + 6u), rd32(m, boss + 0xAu),
                            0x0DD946u, Bb_0C911E) < 0) /* 0x0DD92E–0x0DD946 */
            return -1;
        if (attack_sound(m, r, 0xC7u, 0x0DD97Cu) < 0) /* 0x0DD94A–0x0DD97C */
            return -1;
        wr16(m, globals + 0x6F40u, rd16(m, globals - 0x7D60u)); /* 0x0DD97E */
    }
    r->d[0] = rd32(m, boss + 0x6Cu); /* 0x0DD984 */
    wr32(m, boss + 0xAu, rd32(m, boss + 0xAu) + r->d[0]); /* 0x0DD988 */
    wr32(m, boss + 0x6Cu, r->d[0] + 0x4000u); /* 0x0DD98C */
    return 0; /* 0x0DD994 */
}

/* ROM 0x0DD996: shake the screen during impact recovery, then restore scroll. */
static void shake_screen(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6], globals = r->a[5];
    uint8_t flags = rd8(m, boss + 0x76u); /* 0x0DD996–0x0DD99C */
    uint16_t scroll = rd16(m, globals - 0x7D60u);
    wr16(m, globals - 0x7D60u, flags & 0x20u ? scroll - 8u : scroll + 8u); /* 0x0DD99E–0x0DD9A4 */
    wr8(m, boss + 0x76u, flags ^ 0x20u); /* 0x0DD9A8 */
    uint16_t timer = rd16(m, boss + 0x64u) - 1u; /* 0x0DD9AE */
    wr16(m, boss + 0x64u, timer);
    if (timer & 0x8000u) { /* 0x0DD9B2 */
        wr16(m, globals - 0x7D60u, rd16(m, globals + 0x6F40u)); /* 0x0DD9B4 */
        wr8(m, boss + 2u, rd8(m, boss + 2u) | 0x20u); /* 0x0DD9BA */
        wr32(m, boss + 0x26u, 0x0DC6A4u); /* 0x0DD9C0 */
        wr32(m, boss + 0x2Au, 0x0DC6A4u); /* 0x0DD9C8 */
        wr16(m, boss + 0x2Eu, 0u); /* 0x0DD9CE */
        wr8(m, boss + 0x74u, rd8(m, boss + 0x74u) + 1u); /* 0x0DD9D2 */
    }
    /* 0x0DD9D6 rts */
}

/* ROM 0x0DD9D8: restore the regular animation once recovery completes. */
static void recover_after_impact(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6], globals = r->a[5];
    if (rd8(m, boss + 2u) & 0x80u) { /* 0x0DD9D8–0x0DD9DE */
        wr16(m, globals - 0x7D60u, rd16(m, globals + 0x6F40u)); /* 0x0DD9E0 */
        wr32(m, boss + 0x26u, 0x0DC630u); /* 0x0DD9E6 */
        wr32(m, boss + 0x2Au, 0x0DC630u); /* 0x0DD9EE */
        wr16(m, boss + 0x2Eu, 0u); /* 0x0DD9F4 */
        wr8(m, boss + 0x74u, rd8(m, boss + 0x74u) + 1u); /* 0x0DD9F8 */
    }
    /* 0x0DD9FC rts */
}

/* ROM 0x0DD786: select the initial attack animation and advance the attack state. */
static void start_attack(const f3mem_t *m, uint32_t boss)
{
    wr32(m, boss + 0x26u, 0x0DC674u); /* 0x0DD786 */
    wr32(m, boss + 0x2Au, 0x0DC674u); /* 0x0DD78E */
    wr16(m, boss + 0x2Eu, 0u); /* 0x0DD794 */
    wr8(m, boss + 0x74u, rd8(m, boss + 0x74u) + 1u); /* 0x0DD798 */
    /* 0x0DD79C rts */
}

/* ROM 0x0DD9FE: rise to y=0x80 and resume the regular movement phase. */
static void finish_attack(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6];
    if ((int16_t)rd16(m, boss + 0xAu) <= 0x80) { /* 0x0DD9FE–0x0DDA04 */
        uint16_t duration = rd16(m, boss + 0x78u) >> 3; /* 0x0DDA06–0x0DDA0A */
        r->d[0] = set_word(r->d[0], duration);
        wr16(m, boss + 0x64u, duration); /* 0x0DDA0C */
        wr8(m, boss + 0x74u, 0u); /* 0x0DDA10 */
        wr8(m, boss + 0x76u, rd8(m, boss + 0x76u) & ~0x40u); /* 0x0DDA14 */
    } else { /* 0x0DDA1C */
        wr32(m, boss + 0xAu, rd32(m, boss + 0xAu) - 0x18000u);
    }
    /* 0x0DDA1A, 0x0DDA24 */
}

int Bb_0DD752(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    r->d[0] = rd8(m, r->a[6] + 0x74u); /* 0x0DD752–0x0DD754 */
    push_long(m, r, 0x0DD75Eu); /* 0x0DD758 */
    switch (r->d[0]) {
    case 0u: start_attack(m, r->a[6]); break;
    case 1u: if (spawn_attack(m, r) < 0) return -1; break;
    case 2u: if (wait_to_rise(m, r) < 0) return -1; break;
    case 3u: rise_above_player(m, r); break;
    case 4u: wait_to_fall(m, r->a[6]); break;
    case 5u: if (fall_and_hit(m, r) < 0) return -1; break;
    case 6u: shake_screen(m, r); break;
    case 7u: recover_after_impact(m, r); break;
    case 8u: finish_attack(m, r); break;
    default: return -1;
    }
    r->a[7] = sp + 4u; /* 0x0DD75E–0x0DD760 */
    return 0;
}
