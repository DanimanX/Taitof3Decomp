/* ROM 0x0DA67E: consume the pending jump bit and launch in the facing direction. */
#include "bb_auto.h"

/* ROM 0x01C1A6: start the jump, save launch height and set movement direction. */
static int h_01C1A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], old_d0 = r->d[0], old_a6 = r->a[6];
    push_movem(m, r, 0x4001u);                  /* 0x01C1A6 */
    uint32_t obj = rd32(m, sp + 10u);           /* 0x01C1AA */
    r->a[6] = obj;
    wr8(m, obj + 1u, rd8(m, obj + 1u) | 0x20u); /* 0x01C1AE */
    wr32(m, obj + 0x40u, rd32(m, sp + 4u));     /* 0x01C1B4 */
    push_long(m, r, obj);                       /* 0x01C1BA */
    push_word(m, r, 2u);                        /* 0x01C1BC */
    push_long(m, r, 0x0001C1C4u);              /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                              /* 0x01C1C4 */
    wr16(m, obj + 0x48u, rd16(m, obj + 0xAu));  /* 0x01C1C8 */
    uint16_t direction = rd16(m, sp + 8u);      /* 0x01C1CE */
    wr8(m, obj + 0x52u, (uint8_t)direction);    /* 0x01C1D2 */
    wr8(m, obj + 0x53u, (uint8_t)direction);    /* 0x01C1D6 */
    wr16(m, obj + 0x56u, 0u);                   /* 0x01C1DA */
    r->d[0] = old_d0;                           /* 0x01C1E0 */
    r->a[6] = old_a6;
    r->a[7] = sp + 4u;                          /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: launch the enemy with its speed-class jump velocity. */
static int h_01C16C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], old_d0 = r->d[0], old_d1 = r->d[1], old_a6 = r->a[6];
    push_movem(m, r, 0x4003u);                  /* 0x01C16C */
    uint32_t obj = rd32(m, sp + 6u);            /* 0x01C170 */
    uint16_t direction = rd16(m, sp + 4u);      /* 0x01C174 */
    int16_t speed = (int16_t)rd16(m, obj + 0x4Cu); /* 0x01C178 */
    r->a[6] = obj;
    r->d[0] = set_word(r->d[0], direction);
    r->d[1] = rd32(m, 0x0001BDACu + (uint32_t)((int32_t)speed * 4)); /* 0x01C17C */
    push_long(m, r, obj);                       /* 0x01C184 */
    push_word(m, r, direction);                 /* 0x01C186 */
    push_long(m, r, r->d[1]);                   /* 0x01C188 */
    push_long(m, r, 0x0001C18Eu);              /* 0x01C18A */
    if (h_01C1A6(m, r) < 0)
        return -1;
    r->a[7] += 10u;                             /* 0x01C18E */
    push_long(m, r, obj);                       /* 0x01C192 */
    push_word(m, r, 2u);                        /* 0x01C194 */
    push_long(m, r, 0x0001C19Cu);              /* 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                              /* 0x01C19C */
    r->d[0] = old_d0;                           /* 0x01C1A0 */
    r->d[1] = old_d1;
    r->a[6] = old_a6;
    r->a[7] = sp + 4u;                          /* 0x01C1A4 */
    return 0;
}

int Bb_0DA67E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    if (rd8(m, obj + 0x6Du) & 4u) {            /* 0x0DA67E-0x0DA684 */
        push_long(m, r, obj);                   /* 0x0DA686 */
        uint16_t direction = rd8(m, obj + 0x68u) ? 0xFFFFu : 1u; /* 0x0DA688-0x0DA694 */
        push_word(m, r, direction);
        push_long(m, r, 0x000DA69Eu);          /* 0x0DA698 */
        if (h_01C16C(m, r) < 0)
            return -1;
        r->a[7] += 6u;                          /* 0x0DA69E */
        wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) & ~4u); /* 0x0DA6A2 */
    }
    r->a[7] += 4u;                             /* 0x0DA6A8 */
    return 0;
}
