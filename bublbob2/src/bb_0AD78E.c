/* ROM 0x0AD78E: raise the two display levels in sequence, then clear
 * the text plane, start the transition effect and transform the enemies.
 *
 * Fixed (stack check): the 0x042694 movem.l d0-d4/a0-a2/a6,-(a7) save frame
 * (36 bytes, D0 at SP-36 ... A6 at SP-4) is now written. */
#include "bb_auto.h"

/* ROM 0x01B416: clear the 0x2000-byte text plane at 0x616000. */
static void clear_text_plane(const f3mem_t *m, f3regs_t *r)
{
    for (uint32_t addr = 0x616000u; addr < 0x618000u; addr += 4u) /* 0x01B41A-0x01B42A */
        wr32(m, addr, 0u);
    r->a[7] += 4u;                                      /* 0x01B416, 0x01B42E saved D0/A0; 0x01B432 RTS */
}

/* ROM 0x0174FE: allocate a free record, scanning backwards from count-1. */
static void find_effect_slot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2], sv_a0 = r->a[0];
    uint32_t base = rd32(m, sp + 0xCu);                /* 0x017502 */
    uint16_t count = rd16(m, sp + 8u);                 /* 0x017506 */
    uint16_t stride = rd16(m, sp + 0xAu);              /* 0x01750A */
    uint32_t slot = base + (int16_t)(uint16_t)((uint32_t)stride * count - stride); /* 0x01750E-0x017514 */

    r->a[7] = sp - 16u;                                /* 0x0174FE movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_d2);
    wr32(m, r->a[7] + 12u, sv_a0);

    for (uint32_t remaining = (uint32_t)count + 1u; remaining != 0u; --remaining) {
        if ((rd8(m, slot) & 0x80u) == 0u) {            /* 0x017518-0x01751C */
            wr32(m, slot, 0u);                         /* 0x01751E-0x017530 */
            wr8(m, slot + 0xFu, 0u);                  /* 0x017534 */
            wr32(m, sp + 4u, slot);                    /* 0x01753A */
            break;
        }
        slot -= (int16_t)stride;                        /* 0x017540 */
    }                                                  /* 0x017542 DBRA */
    r->d[0] = sv_d0;                                    /* 0x017546 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->a[0] = sv_a0;
    r->a[7] = sp + 4u;                                  /* 0x01754A rts */
}

/* ROM 0x0B035C: allocate and initialize an effect from the pool. */
static uint32_t allocate_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t slot;

    push_long(m, r, r->a[5] - 0x60B8u);                /* 0x0B035C */
    push_word(m, r, 0x40u);                             /* 0x0B0360 */
    push_word(m, r, 0x2Bu);                             /* 0x0B0364 */
    push_long(m, r, 0u);                                /* 0x0B0368 */
    push_long(m, r, 0x0B0374u);                         /* 0x0B036E */
    find_effect_slot(m, r);
    slot = rd32(m, r->a[7]);                            /* 0x0B0374 */
    r->a[7] += 12u;                                     /* 0x0B0376 */
    if (slot != 0u) {                                   /* 0x0B037A-0x0B0388 */
        wr32(m, slot, 0u);
        wr8(m, slot, 0x8Cu);                           /* 0x0B038A */
        wr16(m, slot + 4u, 0u);                        /* 0x0B038E */
        wr32(m, slot + 6u, 0u);                        /* 0x0B0392 */
        wr32(m, slot + 0xAu, 0u);                      /* 0x0B0396 */
        wr8(m, slot + 0xEu, 0u);                       /* 0x0B039A */
        wr16(m, slot + 0x10u, 0u);                     /* 0x0B039E */
        wr16(m, slot + 0x12u, 0xFE00u);                /* 0x0B03A2 */
        wr8(m, slot + 0x26u, 0u);                      /* 0x0B03A8 */
    }
    r->sr = (uint16_t)((r->sr & ~1u) | (slot == 0u));    /* 0x0B0382 / 0x0B03AC */
    r->a[7] += 4u;                                      /* 0x0B0386 / 0x0B03B0 */
    return slot;
}

/* ROM 0x0B162C: configure the new transition effect. */
static void init_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t handler = rd32(m, sp + 0xEu);
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0], sv_a3 = r->a[3];
    uint32_t slot;

    r->a[7] = sp - 16u;                                 /* 0x0B162C movem.l d0-d1/a0/a3,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_a0);
    wr32(m, r->a[7] + 12u, sv_a3);
    r->a[0] = rd32(m, r->a[7] + 0x22u);                 /* 0x0B1630 movea.l $22(a7),a0 */
    push_long(m, r, 0x0B163Au);                         /* 0x0B1634 jsr 0x0B035C */
    slot = allocate_effect(m, r);
    if (slot != 0u) {                                   /* 0x0B163A */
        wr8(m, slot + 2u, (uint8_t)(rd8(m, slot + 2u) | 0x40u)); /* 0x0B163C */
        wr16(m, slot + 0x26u, 0u);                     /* 0x0B1642 */
        wr16(m, slot + 0x18u, 0u);                     /* 0x0B1646 */
        wr32(m, slot + 0x34u, handler);                /* 0x0B164C */
        wr8(m, slot + 0x14u, rd8(m, sp + 5u));         /* 0x0B1652 */
        wr8(m, slot + 0x22u, 0u);                     /* 0x0B1658 */
        wr8(m, slot, (uint8_t)(rd8(m, slot) & ~4u));    /* 0x0B165C */
        wr8(m, slot + 0x2Cu, 0x1Du);                  /* 0x0B1660 */
    }
    r->d[0] = sv_d0;                                   /* 0x0B1666 movem.l (a7)+,d0-d1/a0/a3 */
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[3] = sv_a3;
    r->a[7] = sp + 4u;                                  /* 0x0B166A rts */
}

/* ROM 0x042694: dispatch effect ID 0x0B with zero extra arguments. */
static int dispatch_transition(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], entry, frame;

    if (rd16(m, sp + 4u) != 0xBu || rd16(m, sp + 0x12u) != 0u)
        return -1;
    entry = 0x0426DEu + 0xBu * 8u;                     /* 0x04269C-0x0426A4 */
    r->a[7] -= 36u;                                     /* 0x042694 MOVEM d0-d4/a0-a2/a6 */
    frame = r->a[7];
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);
    wr32(m, r->a[7] + 28u, r->a[2]);
    wr32(m, r->a[7] + 32u, r->a[6]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7] + 0x28u); /* 0x04269C $28(a7) */
    r->d[1] = rd32(m, r->a[7] + 0x32u);                /* 0x0426A6 $32(a7) */
    r->d[2] = rd32(m, r->a[7] + 0x2Eu);                /* 0x0426AA $2e(a7) */
    r->a[0] = entry + 4u;                              /* 0x0426A0 lea ; 0x0426A4 movea.l (a0)+ */
    r->a[1] = rd32(m, entry);                          /* 0x0426A4 movea.l (a0)+,a1 */
    push_long(m, r, rd32(m, sp + 6u));                 /* 0x0426C8 */
    push_long(m, r, rd32(m, entry));                   /* 0x0426CA */
    push_long(m, r, rd32(m, sp + 0xEu));               /* 0x0426CC */
    push_long(m, r, rd32(m, sp + 0xAu));          /* 0x0426CE */
    push_word(m, r, 0xBu);                              /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                         /* 0x0426D2 */
    init_effect(m, r);
    r->d[0] = rd32(m, frame + 0u);                     /* 0x0426DC movem.l (a7)+,d0-d4/a0-a2/a6 */
    r->d[1] = rd32(m, frame + 4u);
    r->d[2] = rd32(m, frame + 8u);
    r->d[3] = rd32(m, frame + 12u);
    r->d[4] = rd32(m, frame + 16u);
    r->a[0] = rd32(m, frame + 20u);
    r->a[1] = rd32(m, frame + 24u);
    r->a[2] = rd32(m, frame + 28u);
    r->a[6] = rd32(m, frame + 32u);
    r->a[7] = sp + 4u;                                  /* 0x0426DC rts */
    return 0;
}

int Bb_0AD78E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], levels = r->a[5] + 0x6D68u;

    if (rd8(m, levels) < 0xFAu) {                     /* 0x0AD78E-0x0AD794 */
        wr8(m, levels, (uint8_t)(rd8(m, levels) + 10u)); /* 0x0AD796 */
    } else {
        unsigned level = rd8(m, levels + 1u) + 0x10u;

        wr8(m, levels + 1u, (uint8_t)level);            /* 0x0AD79E */
        if (level > 0xFFu) {                           /* 0x0AD7A4 */
            push_long(m, r, 0x0AD7ACu);                 /* 0x0AD7A6 */
            clear_text_plane(m, r);
            wr32(m, 0x443F84u, 0x00FFFFFFu);            /* 0x0AD7AC */
            push_word(m, r, 0u);                        /* 0x0AD7B6 */
            push_long(m, r, 0u);                        /* 0x0AD7BA */
            push_long(m, r, 0u);                        /* 0x0AD7C0 */
            push_long(m, r, a4);                        /* 0x0AD7C6 */
            push_word(m, r, 0xBu);                      /* 0x0AD7C8 */
            push_long(m, r, 0x0AD7D2u);                 /* 0x0AD7CC */
            if (dispatch_transition(m, r) < 0)
                return -1;
            r->a[7] += 16u;                            /* 0x0AD7D2 lea $10(a7),a7 */
            push_word(m, r, 0x4Cu);                     /* 0x0AD7D6 */
            push_long(m, r, 0x0AD7E0u);                 /* 0x0AD7DA */
            if (Bb_01B984(m, r) < 0)
                return -1;
            r->a[7] += 2u;                             /* 0x0AD7E0 */
            wr32(m, a4, 0u);                            /* 0x0AD7E4 */
        }
    }
    r->a[7] += 4u;                                      /* 0x0AD79C / 0x0AD7E6 */
    return 0;
}
