/* ROM 0x0D6604: save the height and queue the turn animation, or finish the update. */
#include "bb_auto.h"

/* ROM 0x0D66A0: clear the attack latch when the enemy signals completion. */
static int clear_attack_latch(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    if (rd8(m, object + 0x6Du) != 0u && (rd8(m, object + 2u) & 0x80u)) /* 0x0D66A0-0x0D66AC */
        wr8(m, object + 0x6Du, 0u); /* 0x0D66AE */
    r->a[7] += 4u; /* 0x0D66B2 */
    return 0;
}

/* ROM 0x01C1A6: initialize the jump velocity, direction and mode. */
static int start_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_a6 = r->a[6];
    uint32_t object = rd32(m, sp + 10u); /* 0x01C1AA */
    push_movem(m, r, 0x4001u); /* 0x01C1A6 */
    r->a[6] = object;
    wr8(m, object + 1u, rd8(m, object + 1u) | 0x20u); /* 0x01C1AE */
    wr32(m, object + 0x40u, rd32(m, sp + 4u)); /* 0x01C1B4 */
    push_long(m, r, object); /* 0x01C1BA */
    push_word(m, r, 2u); /* 0x01C1BC */
    push_long(m, r, 0x01C1C4u); /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    wr16(m, object + 0x48u, rd16(m, object + 0xAu)); /* 0x01C1C8 */
    uint8_t direction = (uint8_t)rd16(m, sp + 8u); /* 0x01C1CE */
    wr8(m, object + 0x52u, direction); /* 0x01C1D2 */
    wr8(m, object + 0x53u, direction); /* 0x01C1D6 */
    wr16(m, object + 0x56u, 0u); /* 0x01C1DA */
    r->a[6] = saved_a6; /* 0x01C1E0 */
    r->a[7] = sp + 4u; /* 0x01C1C4 / 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: start a directional jump using the enemy's speed class. */
static int start_directional_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_a6 = r->a[6];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1];
    uint32_t object = rd32(m, sp + 6u); /* 0x01C170 */
    uint16_t direction = rd16(m, sp + 4u); /* 0x01C174 */
    int16_t speed = (int16_t)rd16(m, object + 0x4Cu); /* 0x01C178 */
    uint32_t velocity = rd32(m, 0x01BDACu + (uint32_t)((int32_t)speed * 4)); /* 0x01C17C */
    push_movem(m, r, 0x4003u); /* 0x01C16C */
    r->a[6] = object;
    r->d[0] = (saved_d0 & 0xFFFF0000u) | direction;
    r->d[1] = velocity;
    push_long(m, r, object); /* 0x01C184 */
    push_word(m, r, direction); /* 0x01C186 */
    push_long(m, r, velocity); /* 0x01C188 */
    push_long(m, r, 0x01C18Eu); /* 0x01C18A */
    if (start_jump(m, r) < 0)
        return -1;
    r->a[7] += 10u; /* 0x01C18E */
    push_long(m, r, object); /* 0x01C192 */
    push_word(m, r, 2u); /* 0x01C194 */
    push_long(m, r, 0x01C19Cu); /* 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->d[0] = saved_d0;
    r->d[1] = saved_d1;
    r->a[6] = saved_a6; /* 0x01C1A0 */
    r->a[7] = sp + 4u; /* 0x01C19C / 0x01C1A4 */
    return 0;
}

/* ROM 0x0D66B4: apply and clear the enemy's pending directional jump. */
static int run_pending_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    if (rd8(m, object + 0x70u) != 0u) { /* 0x0D66B4-0x0D66B8 */
        push_long(m, r, object); /* 0x0D66BA */
        uint16_t direction = rd8(m, object + 0x68u) != 0u ? 0xFFFFu : 1u; /* 0x0D66BC-0x0D66C8 */
        push_word(m, r, direction);
        push_long(m, r, 0x0D66D2u); /* 0x0D66CC */
        if (start_directional_jump(m, r) < 0)
            return -1;
        r->a[7] += 6u; /* 0x0D66D2 */
        wr8(m, object + 0x70u, 0u); /* 0x0D66D6 */
    }
    r->a[7] += 4u; /* 0x0D66DA */
    return 0;
}

/* ROM 0x0D62E0: apply a pending jump and update the attack latch. */
static int finish_update(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0D62E4u); /* 0x0D62E0 */
    if (run_pending_jump(m, r) < 0)
        return -1;
    push_long(m, r, 0x0D62E8u); /* 0x0D62E4 */
    clear_attack_latch(m, r);
    r->a[7] += 4u; /* 0x0D62E8 */
    return 0;
}

int Bb_0D6604(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    if (rd8(m, object + 0x66u) == 0u) /* 0x0D6604-0x0D6608 */
        return finish_update(m, r); /* 0x0D6652 */
    wr16(m, object + 0x64u, rd16(m, object + 0xAu)); /* 0x0D660A */
    wr32(m, r->a[4], 0x0D665Eu); /* 0x0D6610 / 0x0D6656 */
    r->a[7] += 4u; /* 0x0D665C */
    return 0;
}
