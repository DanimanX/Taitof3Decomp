/* ROM 0x0DA9EA: handle a pending jump at the end of the update. */
#include "bb_auto.h"

/* ROM 0x01C1A6: install the airborne speed and reset the jump controls. */
static int step_01C1A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], obj = rd32(m, sp + 10u);
    uint32_t saved_d0 = r->d[0], saved_a6 = r->a[6];

    push_movem(m, r, 0x4001u);                        /* 0x01C1A6 */
    r->a[6] = obj;                                    /* 0x01C1AA */
    wr8(m, obj + 1u, rd8(m, obj + 1u) | 0x20u);      /* 0x01C1AE */
    wr32(m, obj + 0x40u, rd32(m, sp + 4u));           /* 0x01C1B4 */
    push_long(m, r, obj);                             /* 0x01C1BA */
    push_word(m, r, 2u);                              /* 0x01C1BC */
    push_long(m, r, 0x01C1C4u);                       /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                    /* 0x01C1C4 */
    wr16(m, obj + 0x48u, rd16(m, obj + 0xAu));        /* 0x01C1C8 */
    uint16_t dir = rd16(m, sp + 8u);                  /* 0x01C1CE */
    wr8(m, obj + 0x52u, dir);                        /* 0x01C1D2 */
    wr8(m, obj + 0x53u, dir);                        /* 0x01C1D6 */
    wr16(m, obj + 0x56u, 0u);                        /* 0x01C1DA */
    r->d[0] = saved_d0; r->a[6] = saved_a6;          /* 0x01C1E0 */
    r->a[7] = sp + 4u;                                /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: launch an enemy with the alternate jump speed table. */
static int step_01C16C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], obj = rd32(m, sp + 6u);
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1], saved_a6 = r->a[6];

    push_movem(m, r, 0x4003u);                        /* 0x01C16C */
    r->a[6] = obj;                                    /* 0x01C170 */
    uint16_t dir = rd16(m, sp + 4u);                  /* 0x01C174 */
    r->d[0] = set_word(r->d[0], dir);
    int16_t speed_class = (int16_t)rd16(m, obj + 0x4Cu); /* 0x01C178 */
    r->d[1] = rd32(m, 0x01BDACu + (uint32_t)(int32_t)speed_class * 4u); /* 0x01C17C */
    push_long(m, r, obj);                             /* 0x01C184 */
    push_word(m, r, dir);                             /* 0x01C186 */
    push_long(m, r, r->d[1]);                         /* 0x01C188 */
    push_long(m, r, 0x01C18Eu);                       /* 0x01C18A */
    if (step_01C1A6(m, r) < 0)
        return -1;
    r->a[7] += 10u;                                   /* 0x01C18E */
    push_long(m, r, obj);                             /* 0x01C192 */
    push_word(m, r, 2u);                              /* 0x01C194 */
    push_long(m, r, 0x01C19Cu);                       /* 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                    /* 0x01C19C */
    r->d[0] = saved_d0; r->d[1] = saved_d1; r->a[6] = saved_a6; /* 0x01C1A0 */
    r->a[7] = sp + 4u;                                /* 0x01C1A4 */
    return 0;
}

/* ROM 0x0DAC80: consume the pending jump request with the selected horizontal controls. */
static int step_0DAC80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint8_t flags = rd8(m, obj + 0x6Du);

    if (flags & 2u) {                                /* 0x0DAC80-0x0DAC86 */
        push_long(m, r, obj);                        /* 0x0DAC88 */
        uint16_t dir = 0u;                           /* 0x0DACA4 */
        if (!(flags & 4u))                            /* 0x0DAC8A-0x0DAC90 */
            dir = rd8(m, obj + 0x66u) ? 0xFFFFu : 1u; /* 0x0DAC92-0x0DACA2 */
        push_word(m, r, dir);
        push_long(m, r, 0x0DACAEu);                  /* 0x0DACA8 */
        if (step_01C16C(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                /* 0x0DACAE */
        wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) & ~2u); /* 0x0DACB2 */
        wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) & ~4u); /* 0x0DACB8 */
    }
    r->a[7] += 4u;                                    /* 0x0DACBE */
    return 0;
}

int Bb_0DA9EA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0DA9EEu);                       /* 0x0DA9EA */
    if (step_0DAC80(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                    /* 0x0DA9EE */
    return 0;
}
