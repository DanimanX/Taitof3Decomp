/* ROM 0x0D62A2: update enemy movement, attacks, and the next state handler.
 * Fixed (stack compare): tile_at (ROM 0x002160) movem.l d0/a0 frame added; d0 = row at each call site, d0 = tile after the call
 */
/* Stack fix: tile_at now pushes the 0x002160 movem.l d0/a0 frame; d0 = row/tile as the ROM leaves it. */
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

/* ROM 0x0D6604: save the height and queue the turn animation, or finish the update. */
static int queue_turn(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    if (rd8(m, object + 0x66u) == 0u) /* 0x0D6604-0x0D6608 */
        return finish_update(m, r); /* 0x0D6652 */
    wr16(m, object + 0x64u, rd16(m, object + 0xAu)); /* 0x0D660A */
    wr32(m, r->a[4], 0x0D665Eu); /* 0x0D6610 / 0x0D6656 */
    r->a[7] += 4u; /* 0x0D665C */
    return 0;
}

/* ROM 0x0D66DC: queue a turn when the wall-contact counter reaches 30. */
static int check_wall_count(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    if (rd8(m, object + 0x66u) == 0u && rd8(m, object + 0x6Cu) == 0x1Eu) { /* 0x0D66DC-0x0D66E8 */
        wr8(m, object + 0x6Cu, 0u); /* 0x0D66EA */
        wr8(m, object + 0x66u, 3u); /* 0x0D66EE */
    }
    r->a[7] += 4u; /* 0x0D66F4 */
    return 0;
}

/* ROM 0x002160: read a byte at row * 36 + column in the collision map. */
static uint16_t tile_at(const f3mem_t *m, f3regs_t *r, uint16_t row, uint16_t col, uint32_t ret)
{
    uint32_t sp = r->a[7], base = r->a[5] - 0xAD8u;
    r->a[7] -= 6u;
    wr16(m, sp - 2u, col);
    wr16(m, sp - 4u, row);
    wr16(m, sp - 6u, 0u);
    push_long(m, r, base);
    push_long(m, r, ret);
    push_movem(m, r, 0x0101u); /* 0x002160 movem.l d0/a0,-(a7) */
    uint32_t fsp = r->a[7];
    int16_t index = (int16_t)(36u * row + col); /* 0x002164-0x002170 */
    uint16_t tile = rd8(m, base + (uint32_t)(int32_t)index); /* 0x002174-0x002178 */
    wr16(m, fsp + 0x10u, tile); /* 0x00217C */
    r->d[0] = rd32(m, fsp); /* 0x002180 movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, fsp + 4u);
    r->a[7] = sp; /* 0x002184 and caller cleanup */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | tile; /* 0x0D63AE / 0x0D6498 / 0x0D658E: move.w $4(a7),d0 */
    return tile;
}

/* ROM 0x042694: dispatch attack effect 0x3C. */
static int spawn_attack_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    f3regs_t saved = *r;
    uint32_t entry = 0x0426DEu + 0x3Cu * 8u; /* 0x04269C-0x0426A0 */
    uint32_t owner = rd32(m, sp + 6u); /* 0x042698 */
    uint32_t x = rd32(m, sp + 14u), y = rd32(m, sp + 10u); /* 0x0426A6-0x0426AA */
    if (rd32(m, entry + 4u) != 0x0C5FE8u)
        return -1;
    push_movem(m, r, 0x471Fu); /* 0x042694 */
    r->a[0] = entry + 4u;
    r->a[1] = rd32(m, entry); /* 0x0426A4 */
    r->a[2] = sp + 20u; /* 0x0426AE-0x0426B6 */
    r->a[6] = owner;
    r->d[0] = (saved.d[0] & 0xFFFF0000u) | 0x3Cu;
    r->d[1] = x;
    r->d[2] = y;
    r->d[3] = saved.d[3] | 0xFFFFu; /* 0x0426B6-0x0426BA */
    r->d[4] = (saved.d[4] & 0xFFFF0000u) | 0x12u; /* 0x0426B2 */
    push_long(m, r, owner); /* 0x0426C8 */
    push_long(m, r, r->a[1]); /* 0x0426CA */
    push_long(m, r, x); /* 0x0426CC */
    push_long(m, r, y); /* 0x0426CE */
    push_word(m, r, 0x3Cu); /* 0x0426D0 */
    push_long(m, r, 0x0426D6u); /* 0x0426D2 */
    if (Bb_0C5FE8(m, r) < 0)
        return -1;
    r->a[7] += 18u; /* 0x0426D6 */
    for (unsigned i = 0; i < 5u; ++i)
        r->d[i] = saved.d[i]; /* 0x0426D8 */
    for (unsigned i = 0; i < 3u; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp;
    r->a[7] += 4u; /* 0x0426DC */
    return 0;
}

/* ROM 0x0D63C6: enter the attack state. */
static int start_attack(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    if (!(rd8(m, object + 2u) & 0x80u)) { /* 0x0D63C6-0x0D63CC */
        wr8(m, object + 0x6Du, 1u); /* 0x0D63CE */
        wr32(m, object + 0x2Au, 0x0D60B8u); /* 0x0D63D4 */
        wr16(m, object + 0x2Eu, 0u); /* 0x0D63DC */
        push_word(m, r, 0u); /* 0x0D63E0 */
        push_long(m, r, rd32(m, object + 6u)); /* 0x0D63E4 */
        push_long(m, r, rd32(m, object + 0xAu)); /* 0x0D63E8 */
        push_long(m, r, object); /* 0x0D63EC */
        push_word(m, r, 0x3Cu); /* 0x0D63EE */
        push_long(m, r, 0x0D63F8u); /* 0x0D63F2 */
        if (spawn_attack_effect(m, r) < 0)
            return -1;
        r->a[7] += 16u; /* 0x0D63F8 */
    }
    r->a[7] += 4u; /* 0x0D63FC */
    return 0;
}

/* ROM 0x0D6344: check target direction and range before timing an attack. */
static int check_attack(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6], target = rd32(m, object + 0x7Cu); /* 0x0D6344 */
    uint16_t dx = (uint16_t)(rd16(m, target + 6u) - rd16(m, object + 6u)); /* 0x0D6348-0x0D634C */
    int left = rd8(m, object + 0x68u) != 0u; /* 0x0D6350-0x0D6354 */
    r->a[0] = target;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | dx;
    if (left != ((dx & 0x8000u) != 0u)) /* 0x0D6356-0x0D635E */
        goto out;
    if (left) {
        dx = (uint16_t)(0u - dx); /* 0x0D6360 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | dx;
    }
    uint16_t dy = (uint16_t)(rd16(m, target + 0xAu) - rd16(m, object + 0xAu)); /* 0x0D6362-0x0D6366 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | dy;
    if (dy == 0u ? (int16_t)dx <= 0x50 : (int16_t)dy < 0 || (int16_t)dy > 0x50) /* 0x0D636A-0x0D637A */
        goto out;
    uint16_t timer = (uint16_t)(rd16(m, object + 0x62u) - 1u);
    wr16(m, object + 0x62u, timer); /* 0x0D637C */
    if (timer & 0x8000u) { /* 0x0D6380 */
        uint16_t col = (uint16_t)((rd16(m, object + 6u) >> 3) - 1u); /* 0x0D6382-0x0D6388 */
        if (rd8(m, object + 3u) & 1u) /* 0x0D638A-0x0D6392 */
            col = (uint16_t)(col - 2u);
        uint16_t row = (uint16_t)((rd16(m, object + 0xAu) >> 3) - 1u); /* 0x0D6394-0x0D639A */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | row;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | col; /* 0x0D6392: d0 still holds the column */
        if (tile_at(m, r, row, col, 0x0D63AEu) == 0u) { /* 0x0D639C-0x0D63B8 */
            wr16(m, object + 0x62u, rd16(m, object + 0x78u)); /* 0x0D63BA */
            push_long(m, r, 0x0D63C4u); /* 0x0D63C0 */
            if (start_attack(m, r) < 0)
                return -1;
        }
    }
out:
    r->a[7] += 4u; /* 0x0D63C4 */
    return 0;
}

/* ROM 0x0D63FE: undo movement into a wall and reverse direction. */
static void bounce(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    uint8_t flags = rd8(m, object + 1u);
    if (flags & 4u) /* 0x0D63FE-0x0D6404 */
        wr32(m, object + 6u, rd32(m, object + 6u) - r->d[5]); /* 0x0D6406 */
    else if (flags & 8u) /* 0x0D6416-0x0D641C */
        wr32(m, object + 6u, rd32(m, object + 6u) + r->d[5]); /* 0x0D641E */
    else
        goto out;
    wr8(m, object + 0x68u, rd8(m, object + 0x68u) ^ 1u); /* 0x0D640A / 0x0D6422 */
    wr8(m, object + 0x6Cu, (uint8_t)(rd8(m, object + 0x6Cu) + 1u)); /* 0x0D6410 / 0x0D6428 */
out:
    r->a[7] += 4u; /* 0x0D6414 / 0x0D642C */
}

/* ROM 0x0D642E: update the turn timer and scan for an opening above the enemy. */
static void update_turn_timer(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    if (rd8(m, object + 0x69u) == 0u) { /* 0x0D642E-0x0D6432 */
        uint16_t timer = (uint16_t)(rd16(m, object + 0x60u) - 1u);
        wr16(m, object + 0x60u, timer); /* 0x0D6434 */
        if (!(timer & 0x8000u)) { /* 0x0D6438 */
            push_long(m, r, 0x0D6450u); /* 0x0D644E */
            bounce(m, r);
            goto out;
        }
        timer = (uint16_t)(rd16(m, object + 0x7Au) << 2); /* 0x0D643A-0x0D643E */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | timer;
        wr16(m, object + 0x60u, timer); /* 0x0D6440 */
        wr8(m, object + 0x69u, 1u); /* 0x0D6444 */
    }
    uint16_t y = rd16(m, object + 0xAu);
    if (rd8(m, object + 0x66u) == 1u) { /* 0x0D6522-0x0D6528 */
        uint16_t previous_y = rd16(m, object + 0x64u); /* 0x0D652A */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | previous_y;
        if ((int16_t)previous_y <= (int16_t)y) { /* 0x0D652E-0x0D6532 */
            wr8(m, object + 0x66u, 2u); /* 0x0D6534 */
            goto out;
        }
        wr8(m, object + 0x66u, 0u); /* 0x0D653C */
    }
    int left = rd8(m, object + 0x68u) != 0u; /* 0x0D6540 */
    if (rd8(m, object + 1u) & (left ? 8u : 4u)) { /* 0x0D6546 / 0x0D65A2 */
        uint32_t x = rd32(m, object + 6u);
        wr32(m, object + 6u, left ? x + r->d[5] : x - r->d[5]); /* 0x0D654E / 0x0D65AA */
        wr8(m, object + 0x68u, rd8(m, object + 0x68u) ^ 1u); /* 0x0D6552 / 0x0D65AE */
        wr8(m, object + 0x6Cu, (uint8_t)(rd8(m, object + 0x6Cu) + 1u)); /* 0x0D6558 / 0x0D65B4 */
    } else if ((int16_t)y > 0x38) { /* 0x0D655E-0x0D6564 / 0x0D65BA-0x0D65C0 */
        uint16_t col = (uint16_t)((rd16(m, object + 6u) >> 3) - 2u); /* 0x0D6566-0x0D656C / 0x0D65C2-0x0D65C8 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | col;
        for (int offset = 4; offset >= 0; --offset) { /* 0x0D656E / 0x0D65CA */
            r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)offset;
            uint16_t row = (uint16_t)((y >> 3) - offset - 2); /* 0x0D6574-0x0D657C / 0x0D65D0-0x0D65D8 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | row;
            if (tile_at(m, r, row, col, left ? 0x0D65EAu : 0x0D658Eu) == 0u) { /* 0x0D6572-0x0D6598 / 0x0D65CE-0x0D65F4 */
                wr8(m, object + 0x66u, 1u); /* 0x0D65FC */
                goto out;
            }
        }
        r->d[2] |= 0xFFFFu; /* 0x0D659C / 0x0D65F6 */
    }
out:
    r->a[7] += 4u; /* 0x0D6450-0x0D6602: RTS of the selected path */
}

/* 0x0D6452: reverse at a wall, otherwise check the floor and jump cooldown. */
static void check_floor(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    int left = rd8(m, object + 0x68u) != 0u; /* 0x0D6452-0x0D6456 */
    uint8_t cooldown = rd8(m, object + 0x6Eu);
    if (rd8(m, object + 1u) & (left ? 8u : 4u)) { /* 0x0D645A / 0x0D64BC */
        wr8(m, object + 0x68u, rd8(m, object + 0x68u) ^ 1u); /* 0x0D6462 / 0x0D64C4 */
        wr8(m, object + 0x6Cu, (uint8_t)(rd8(m, object + 0x6Cu) + 1u)); /* 0x0D6468 / 0x0D64CA */
    } else if (cooldown != 0u) { /* 0x0D646E-0x0D6472 / 0x0D64D0-0x0D64D4 */
        wr8(m, object + 0x6Eu, (uint8_t)(cooldown - 1u)); /* 0x0D651C */
    } else {
        uint16_t col = (uint16_t)((rd16(m, object + 6u) >> 3) - 2u); /* 0x0D6476-0x0D647C / 0x0D64D6-0x0D64DC */
        uint16_t row = (uint16_t)((rd16(m, object + 0xAu) >> 3) - 1u); /* 0x0D6480-0x0D6486 / 0x0D64E0-0x0D64E6 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | row; /* 0x0D6486 / 0x0D64E6 */
        if (tile_at(m, r, row, col, left ? 0x0D64F8u : 0x0D6498u) != 0u || /* 0x0D647E-0x0D64A2 / 0x0D64DE-0x0D6502 */
            !(rd8(m, object + 2u) & 2u)) { /* 0x0D64A4 / 0x0D6504 */
            wr8(m, object + 0x70u, 1u); /* 0x0D64AE / 0x0D650E */
            wr8(m, object + 0x6Eu, 10u); /* 0x0D64B4 / 0x0D6514 */
        }
    }
    r->a[7] += 4u; /* 0x0D646C-0x0D6520: RTS of the selected path */
}

int Bb_0D62A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    wr8(m, object + 2u, rd8(m, object + 2u) & ~0x18u); /* 0x0D62A2-0x0D62A8 */
    if (rd8(m, object + 0x6Du) != 0u) { /* 0x0D62AE-0x0D62B2 */
        push_long(m, r, 0x0D62E8u); /* 0x0D62E4 */
        clear_attack_latch(m, r);
        r->a[7] += 4u; /* 0x0D62E8 */
        return 0;
    }

    push_long(m, r, 0x0D62B8u); /* 0x0D62B4 */
    if (Bb_0D631E(m, r) < 0)
        return -1;
    push_long(m, r, 0x0D62BCu); /* 0x0D62B8 */
    if (check_attack(m, r) < 0)
        return -1;
    push_long(m, r, 0x0D62C0u); /* 0x0D62BC */
    if (Bb_0D62F2(m, r) < 0)
        return -1;
    r->d[0] = rd8(m, object + 0x6Fu); /* 0x0D62C0-0x0D62C2 */
    uint32_t state = rd32(m, 0x0D62EAu + 4u * r->d[0]); /* 0x0D62C6 */
    push_long(m, r, 0x0D62CCu);
    switch (state) {
    case 0x0D642Eu: update_turn_timer(m, r); break;
    case 0x0D6452u: check_floor(m, r); break;
    default: return -1;
    }
    push_long(m, r, 0x0D62D2u); /* 0x0D62CE */
    if (Bb_0D6300(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0x0D62A2u); /* 0x0D62D2 */
    push_long(m, r, 0x0D62DCu); /* 0x0D62D8 */
    check_wall_count(m, r);
    return queue_turn(m, r); /* 0x0D62DC */
}
