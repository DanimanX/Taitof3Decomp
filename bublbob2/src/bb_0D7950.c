/* ROM 0x0D7950: start the enemy's delay, then spawn effect 0x4D and reset its mode when the delay expires.
 * Stack fix: add 0x0D7958/0x0D7978/0x0D7996 movem.l d0 frames, 0x0174B2 movem d0-d2/a0, 0x042694 register setup, and 0x0C6CCA jump-table return push. */
#include "bb_auto.h"

/* ROM 0x0174B2: find and initialize the first vacant record in a strided array. */
static void alloc_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t remaining = rd16(m, sp + 8u);             /* 0x0174B2-0x0174C2 */
    int32_t stride = (int16_t)rd16(m, sp + 10u);
    uint32_t slot = rd32(m, sp + 12u);
    uint16_t index = 0;

    push_movem(m, r, 0x0107u);                        /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    do {
        if (!(rd8(m, slot) & 0x80u)) {                 /* 0x0174C4-0x0174C8 */
            wr32(m, slot, 0u);                        /* 0x0174CA-0x0174DA */
            wr8(m, slot + 0xFu, 0u);                  /* 0x0174E0 */
            wr32(m, sp + 4u, slot);                   /* 0x0174E6 */
            wr16(m, sp + 8u, index);                  /* 0x0174EA */
            break;
        }
        slot += (uint32_t)stride;                     /* 0x0174F0 */
        index++;                                     /* 0x0174F2 */
    } while (remaining-- != 0u);                      /* 0x0174F4 */
    r->a[7] = sp + 4u;                                /* 0x0174F8-0x0174FC */
}

/* ROM 0x0C6BE4: spawn the moving effect records for effect 0x4D. */
static int spawn_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t owner = rd32(m, sp + 18u);                /* 0x0C6BE8 */
    uint32_t descriptor = rd32(m, sp + 14u);
    int16_t stage = (int16_t)rd16(m, a5 + 0x6D3Cu);    /* 0x0C6BF0 */
    uint16_t index = (uint8_t)(rd8(m, 0x0C6CFEu + (uint32_t)(int32_t)stage) - 1u); /* 0x0C6BEE, 0x0C6BF4-0x0C6BFC */
    uint32_t old_a6 = r->a[6], old_a0 = r->a[0];
    uint32_t old_d0 = r->d[0], old_d1 = r->d[1], old_d2 = r->d[2];
    uint32_t old_d3 = r->d[3], old_d4 = r->d[4];

    push_movem(m, r, 0x411Fu);                        /* 0x0C6BE4 */
    r->a[0] = owner;                                  /* 0x0C6BE8 */
    r->d[2] = 0u;                                     /* 0x0C6BEC */
    r->d[3] = 0u;                                     /* 0x0C6BEE */
    r->d[0] = set_word(r->d[0], (uint16_t)stage);     /* 0x0C6BF0 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)index; /* 0x0C6BF4-0x0C6BFC */
    do {
        uint32_t velocity, slot;
        uint16_t speed_idx;

        push_long(m, r, a5 - 0x60B8u);               /* 0x0C6BFE */
        push_word(m, r, 0x40u);                      /* 0x0C6C02 */
        push_word(m, r, 0x2Bu);                      /* 0x0C6C06 */
        push_long(m, r, 0u);                         /* 0x0C6C0A */
        push_long(m, r, 0x0C6C16u);                  /* 0x0C6C10 */
        alloc_effect(m, r);
        slot = rd32(m, r->a[7]);                     /* 0x0C6C16 */
        r->a[7] += 12u;                               /* 0x0C6C18 */
        if (slot == 0u) {                             /* 0x0C6C1C-0x0C6C22 */
            wr8(m, owner + 2u, rd8(m, owner + 2u) | 0x20u); /* 0x0C6C24 */
            break;                                   /* 0x0C6C2A */
        }
        r->a[6] = slot;
        wr8(m, slot, 0x8Cu);                         /* 0x0C6C2E */
        wr8(m, slot + 1u, 0u);                       /* 0x0C6C32 */
        wr8(m, slot + 2u, 0u);                       /* 0x0C6C38 */
        wr16(m, slot + 4u, 0u);                      /* 0x0C6C3E */
        wr16(m, slot + 0x10u, 0x5050u);              /* 0x0C6C44 */
        wr16(m, slot + 0x12u, 0u);                   /* 0x0C6C4A */
        wr16(m, slot + 0x18u, 0x5D5Du);              /* 0x0C6C50 */
        wr16(m, slot + 0x16u, 0u);                   /* 0x0C6C56 */
        wr8(m, slot + 0xEu, 0u);                     /* 0x0C6C5C */
        wr32(m, slot + 0x38u, 0x0C330Cu);            /* 0x0C6C62 */
        wr16(m, slot + 0x3Eu, 0xFFFFu);              /* 0x0C6C6A */
        wr16(m, slot + 0x3Cu, 0u);                   /* 0x0C6C70 */
        wr32(m, slot + 0x30u, owner);                /* 0x0C6C76 */
        wr32(m, slot + 0x34u, descriptor);           /* 0x0C6C7A */
        wr8(m, slot + 0x14u, rd8(m, sp + 5u));       /* 0x0C6C80 */
        wr8(m, slot + 0x22u, 7u);                    /* 0x0C6C86 */
        push_long(m, r, slot);                      /* 0x0C6C8C */
        push_long(m, r, 0x0C6C94u);                  /* 0x0C6C8E */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                /* 0x0C6C94 */
        speed_idx = rd16(m, owner + 0x4Cu);          /* 0x0C6C98 */
        r->d[0] = set_word(r->d[0], speed_idx);
        velocity = rd32(m, 0x01BCE0u + (uint32_t)(int32_t)(int16_t)speed_idx * 4u);
        velocity += 0x8000u;                          /* 0x0C6C9C-0x0C6CA4 */
        if (velocity & 0x80000000u)                   /* 0x0C6CAA-0x0C6CAE */
            velocity = 0u - velocity;
        if (rd8(m, owner + 3u) & 1u)                  /* 0x0C6CB0-0x0C6CB8 */
            velocity = 0u - velocity;
        r->d[1] = velocity;
        wr32(m, slot + 6u, rd32(m, sp + 10u));        /* 0x0C6CBA */
        wr32(m, slot + 0xAu, rd32(m, sp + 6u));       /* 0x0C6CC0 */
        wr32(m, slot + 0x2Cu, velocity);              /* 0x0C6CC6 */
        push_long(m, r, 0x000C6CD0u);                 /* 0x0C6CCA jsr ([$c6cdc,pc,d3.w*4]) */
        switch (rd32(m, 0x0C6CDCu + 4u * index)) {     /* 0x0C6CCA-0x0C6CD0 */
        case 0x0C6CE8u: /* ROM 0x0C6CE8: keep the horizontal velocity. */
            wr32(m, slot + 0x28u, velocity);           /* 0x0C6CE8-0x0C6CEC */
            break;
        case 0x0C6CEEu: /* 0x0C6CEE (no capture reaches it yet, not counted) */
            wr32(m, slot + 0x28u, 0u - velocity);      /* 0x0C6CEE-0x0C6CF6 */
            break;
        case 0x0C6CF8u: /* 0x0C6CF8 (no capture reaches it yet, not counted) */
            wr32(m, slot + 0x28u, 0u);                /* 0x0C6CF8-0x0C6CFC */
            break;
        default:
            return -1;
        }
        r->a[7] += 4u;                                /* handler rts */
        r->d[3] = set_word(r->d[3], (uint16_t)(index - 1u));
    } while (index-- != 0u);                          /* 0x0C6CD2 */

    r->d[0] = old_d0; r->d[1] = old_d1; r->d[2] = old_d2;
    r->d[3] = old_d3; r->d[4] = old_d4; r->a[0] = old_a0; r->a[6] = old_a6;
    r->a[7] = sp + 4u;                                /* 0x0C6CD6-0x0C6CDA */
    return 0;
}

/* ROM 0x042694: marshal the effect arguments and dispatch effect 0x4D. */
static int dispatch_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t id = rd16(m, sp + 4u);
    uint32_t parent = rd32(m, sp + 6u);
    uint32_t descriptor = 0x0426DEu + (uint32_t)(int32_t)(int16_t)id * 8u; /* 0x04269C-0x0426A4 */
    uint32_t sv_d[5], sv_a[3], sv_a6 = r->a[6];

    if (rd16(m, sp + 18u) != 0u || rd32(m, descriptor + 4u) != 0x0C6BE4u)
        return -1;                                   /* 0x0426B6-0x0426C4, 0x0426D2 */
    for (unsigned i = 0; i < 5u; i++) sv_d[i] = r->d[i];
    for (unsigned i = 0; i < 3u; i++) sv_a[i] = r->a[i];
    push_movem(m, r, 0x471Fu);                        /* 0x042694 */
    r->a[6] = parent;                                 /* 0x042698 */
    r->d[0] = set_word(r->d[0], id);                  /* 0x04269C */
    r->a[0] = descriptor + 4u;                        /* 0x0426A0-0x0426A4 */
    r->a[1] = rd32(m, descriptor);
    r->d[1] = rd32(m, sp + 14u);                      /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                      /* 0x0426AA */
    r->a[2] = sp + 20u;                               /* 0x0426AE, 0x0426B6 */
    r->d[4] = set_word(r->d[4], 0x12u);               /* 0x0426B2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu);             /* 0x0426B6-0x0426BA */
    push_long(m, r, parent);                          /* 0x0426C8 */
    push_long(m, r, r->a[1]);                         /* 0x0426CA */
    push_long(m, r, r->d[1]);                         /* 0x0426CC */
    push_long(m, r, r->d[2]);                         /* 0x0426CE */
    push_word(m, r, id);                              /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                       /* 0x0426D2 */
    if (spawn_effect(m, r) < 0)
        return -1;
    r->a[7] += 0x12u;                                 /* 0x0426D6 */
    for (unsigned i = 0; i < 5u; i++) r->d[i] = sv_d[i];
    for (unsigned i = 0; i < 3u; i++) r->a[i] = sv_a[i];
    r->a[6] = sv_a6;
    r->a[7] = sp + 4u;                                /* 0x0426D8-0x0426DC */
    return 0;
}

int Bb_0D7950(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint32_t slot = r->a[5] + 0x2E8u + (((uint16_t)(obj - 0x404148u) >> 7) * 4u);
    uint8_t flags = rd8(m, obj + 0x6Eu);              /* 0x0D7950-0x0D796C */

    if (!(flags & 1u)) {                              /* 0x0D7950-0x0D7956 */
        push_long(m, r, r->d[0]);                     /* 0x0D7958 movem.l d0,-(a7) */
        r->a[7] += 4u;                                /* 0x0D796C movem.l (a7)+,d0 */
        if (rd8(m, slot) == 0u) {                     /* 0x0D7970 */
            wr8(m, obj + 0x6Eu, flags | 1u);          /* 0x0D7972 */
            push_long(m, r, r->d[0]);                 /* 0x0D7978 movem.l d0,-(a7) */
            wr32(m, slot, 0x0F041041u);               /* 0x0D7986 */
            r->a[7] += 4u;                            /* 0x0D7990 movem.l (a7)+,d0 */
            r->a[7] += 4u;                            /* 0x0D7994 bra.b 0x0D7A00 rts */
            return 0;
        }
    }
    push_long(m, r, r->d[0]);                         /* 0x0D7996 movem.l d0,-(a7) */
    r->a[7] += 4u;                                    /* 0x0D79AA movem.l (a7)+,d0 */
    if (rd8(m, slot) == 0u) {                         /* 0x0D79AE */
        wr8(m, obj + 0x6Eu, flags & ~1u);             /* 0x0D79B0 */
        wr8(m, obj + 2u, rd8(m, obj + 2u) & ~0x10u);  /* 0x0D79B6 */
        push_word(m, r, 0u);                         /* 0x0D79BC */
        push_long(m, r, rd32(m, obj + 6u));           /* 0x0D79C0 */
        push_long(m, r, rd32(m, obj + 0xAu));         /* 0x0D79C4 */
        push_long(m, r, obj);                        /* 0x0D79C8 */
        push_word(m, r, 0x4Du);                      /* 0x0D79CA */
        push_long(m, r, 0x0D79D4u);                  /* 0x0D79CE */
        if (dispatch_effect(m, r) < 0)
            return -1;
        r->a[7] += 16u;                               /* 0x0D79D4 */
        r->d[0] = (uint8_t)(rd8(m, obj + 0x60u) - 0x40u); /* 0x0D79D8-0x0D79DE */
        wr8(m, obj + 0x60u, (r->d[0] & 0x80u) ? 0u : 1u); /* 0x0D79E2-0x0D79EA */
        push_long(m, r, obj);                        /* 0x0D79F0 */
        push_word(m, r, 1u);                         /* 0x0D79F2 */
        push_long(m, r, 0x0D79FCu);                  /* 0x0D79F6 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                /* 0x0D79FC */
    }

    r->a[7] += 4u;                                    /* 0x0D7A00 */
    return 0;
}
