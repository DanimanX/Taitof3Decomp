/* ROM 0x0C66C0: allocate two opposed projectiles whose speed and animation depend on the parent. */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free slot: the first of count+1 records (word SP+8,
 * stride word SP+0xA, base SP+0xC) with bit 7 of byte 0 clear gets bytes
 * 0-3 and 0xF cleared; its address goes to SP+4 and its index to SP+8.
 * d0-d2/a0 are saved and restored. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);         /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au); /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                          /* 0x0174C2 moveq #0,d2 */

    wr32(m, sp - 16u, r->d[0]);                /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {           /* 0x0174C4 btst #7,(a0) */
            wr8(m, a0, 0u);                    /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);              /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);    /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;  /* 0x0174F0 adda.w d1,a0 */
        d2 += 1u;                              /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);              /* 0x0174F4 dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                             /* 0x0174F8 movem.l (a7)+ ; 0x0174FC rts */
}

static uint32_t allocate_effect(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t args = r->a[7] - 12u;

    wr32(m, args + 8u, r->a[5] - 0x60B8u);
    wr16(m, args + 6u, 0x40u);
    wr16(m, args + 4u, 0x2Bu);
    wr32(m, args, 0u);
    r->a[7] = args;
    push_long(m, r, ret);
    h_0174B2(m, r);
    r->a[7] += 12u;
    return rd32(m, args);
}

static void animate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_long(m, r, ret);
    Bb_0431AE(m, r);
    r->a[7] += 4u;
}

int Bb_0C66C0(const f3mem_t *m, f3regs_t *r)
{

    uint32_t sp = r->a[7];
    push_movem(m, r, 0x411Fu); /* 0x0C66C0 */
    uint32_t parent = r->a[0] = rd32(m, sp + 0x12u); /* 0x0C66C4 */
    r->d[2] = 0u; /* 0x0C66C8 */
    r->d[3] = 1u; /* 0x0C66CA */
    do {
        uint32_t effect = r->a[6] = allocate_effect(m, r, 0x0C66E4u); /* 0x0C66CC–0x0C66E6 */
        if (!effect) { /* 0x0C66EA–0x0C66F8 */
            wr8(m, parent + 0x2u, rd8(m, parent + 0x2u) | 0x20u);
            break;
        }

        wr8(m, effect + 0x0u, 0x8Cu); /* 0x0C66FC */
        wr8(m, effect + 0x1u, 0u); /* 0x0C6700 */
        wr8(m, effect + 0x2u, 0u); /* 0x0C6706 */
        wr16(m, effect + 0x4u, 0u); /* 0x0C670C */
        wr16(m, effect + 0x10u, 0u); /* 0x0C6712 */
        wr16(m, effect + 0x12u, 0u); /* 0x0C6718 */
        wr16(m, effect + 0x18u, 0x6868u); /* 0x0C671E */
        wr16(m, effect + 0x16u, 0u); /* 0x0C6724 */
        wr8(m, effect + 0xEu, rd8(m, parent + 0x5Eu)); /* 0x0C672A */
        wr32(m, effect + 0x30u, parent); /* 0x0C6730 */
        wr32(m, effect + 0x34u, rd32(m, sp + 0xEu)); /* 0x0C6734 */
        wr8(m, effect + 0x14u, rd8(m, sp + 5u)); /* 0x0C673A */
        wr8(m, effect + 0x22u, 7u); /* 0x0C6740 */
        r->d[1] = 0x80000u; /* 0x0C6746 */
        int32_t speed_index = (int16_t)rd16(m, parent + 0x4Cu); /* 0x0C674C */
        uint32_t velocity = rd32(m, 0x01BCE0u + (uint32_t)(speed_index * 4)) + 0x18000u; /* 0x0C6750–0x0C6758 */
        r->d[0] = velocity;
        wr32(m, effect + 0x2Cu, velocity); /* 0x0C675E */
        wr32(m, effect + 0x6u, rd32(m, sp + 0xAu)); /* 0x0C6762 */
        wr16(m, effect + 0x6u, rd16(m, effect + 6u) + 12u); /* 0x0C6768 */
        wr32(m, effect + 0xAu, rd32(m, sp + 6u)); /* 0x0C676E */
        wr16(m, effect + 0xAu, rd16(m, effect + 0xAu) - 2u); /* 0x0C6774 */
        wr32(m, effect + 0x38u, 0x0C3464u); /* 0x0C6778 */
        if (rd8(m, parent + 0xEu) == 0x98u) /* 0x0C6780–0x0C6788 */
            wr32(m, effect + 0x38u, 0x0C34B8u);
        if ((uint16_t)r->d[3] == 0u) { /* 0x0C6790–0x0C6792 */
            wr32(m, effect + 0x2Cu, 0u - rd32(m, effect + 0x2Cu)); /* 0x0C6794 */
            wr16(m, effect + 6u, rd16(m, effect + 6u) - 0x18u); /* 0x0C6798 */
            wr32(m, effect + 0x38u, 0x0C344Cu); /* 0x0C679E */
            if (rd8(m, parent + 0xEu) == 0x98u) /* 0x0C67A6–0x0C67AE */
                wr32(m, effect + 0x38u, 0x0C34A0u);
        }
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C67B6 */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C67BC */
        animate(m, r, 0x0C67CAu); /* 0x0C67C2–0x0C67CA */
        r->d[3] = set_word(r->d[3], r->d[3] - 1u); /* 0x0C67CE */
    } while ((uint16_t)r->d[3] != 0xFFFFu);
    /* 0x0C67D2 restore saved registers and return. */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[6] = rd32(m, r->a[7] + 24u);
    r->a[7] = sp + 4u;
    return 0;
}
