/* ROM 0x0D9D76: consume a pending jump and start enemy mode 2 with
 * horizontal direction selected by the enemy's facing byte.
 * Fixed: the inlined 0x01C16C and 0x01C1A6 movem.l saves on the stack. */
#include "bb_auto.h"

/* ROM 0x01C1A6: set jump velocity, enter mode 2 and initialize jump fields. */
static int start_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = rd32(m, sp + 10u);           /* 0x01C1A6-0x01C1AA: save d0/a6; load object */
    uint32_t saved_a6 = r->a[6];
    uint32_t saved_d0 = r->d[0];

    r->a[6] = a6;
    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x20u); /* 0x01C1AE */
    wr32(m, a6 + 0x40u, rd32(m, sp + 4u));     /* 0x01C1B4 */
    wr32(m, sp - 4u, saved_a6);                /* 0x01C1A6 movem.l {D0,A6},-(a7) */
    wr32(m, sp - 8u, saved_d0);
    r->a[7] = sp - 12u;
    wr32(m, r->a[7], a6);                      /* 0x01C1BA pea (a6) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 2u);                      /* 0x01C1BC */
    push_long(m, r, 0x0001C1C4u);              /* 0x01C1C0 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x01C1C4 */
    wr16(m, a6 + 0x48u, rd16(m, a6 + 0x0Au));  /* 0x01C1C8 */
    uint8_t direction = (uint8_t)rd16(m, sp + 8u); /* 0x01C1CE */
    wr8(m, a6 + 0x52u, direction);             /* 0x01C1D2 */
    wr8(m, a6 + 0x53u, direction);             /* 0x01C1D6 */
    wr16(m, a6 + 0x56u, 0u);                   /* 0x01C1DA */
    r->d[0] = saved_d0;                         /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                         /* 0x01C1E4 */
    return 0;
}

/* ROM 0x01C16C: select jump velocity by enemy type and re-enter mode 2. */
static int jump_by_type(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t saved_a6 = r->a[6], saved_d0 = r->d[0], saved_d1 = r->d[1];
    uint32_t a6 = rd32(m, sp + 6u);            /* 0x01C16C-0x01C170 */
    uint16_t direction = rd16(m, sp + 4u);     /* 0x01C174 */
    int32_t type = (int16_t)rd16(m, a6 + 0x4Cu); /* 0x01C178 */

    r->a[6] = a6;
    r->d[0] = (saved_d0 & 0xFFFF0000u) | direction;
    r->d[1] = rd32(m, 0x0001BDACu + (uint32_t)type * 4u); /* 0x01C17C */
    wr32(m, sp - 4u, saved_a6);                /* 0x01C16C movem.l {D0,D1,A6},-(a7) */
    wr32(m, sp - 8u, saved_d1);
    wr32(m, sp - 12u, saved_d0);
    r->a[7] = sp - 16u;
    wr32(m, r->a[7], a6);                      /* 0x01C184 pea (a6) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], direction);               /* 0x01C186 */
    push_long(m, r, r->d[1]);                  /* 0x01C188 */
    push_long(m, r, 0x0001C18Eu);              /* 0x01C18A */
    if (start_jump(m, r) < 0)
        return -1;
    r->a[7] += 10u;                            /* 0x01C18E */
    push_long(m, r, a6);                       /* 0x01C192 */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 2u);                      /* 0x01C194 */
    push_long(m, r, 0x0001C19Cu);              /* 0x01C198 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x01C19C */
    r->d[0] = saved_d0;                         /* 0x01C1A0 */
    r->d[1] = saved_d1;
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                         /* 0x01C1A4 */
    return 0;
}

int Bb_0D9D76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Cu) != 0u) {           /* 0x0D9D76-0x0D9D7A */
        push_long(m, r, a6);                   /* 0x0D9D7C */
        uint16_t direction = rd8(m, a6 + 0x66u) == 0u ? 1u : 0xFFFFu; /* 0x0D9D7E-0x0D9D8A */
        r->a[7] -= 2u;
        wr16(m, r->a[7], direction);
        push_long(m, r, 0x000D9D94u);          /* 0x0D9D8E */
        if (jump_by_type(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x0D9D94 */
        wr8(m, a6 + 0x6Cu, 0u);               /* 0x0D9D98 */
    }
    r->a[7] += 4u;                             /* 0x0D9D9C */
    return 0;
}
