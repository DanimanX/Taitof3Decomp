/* ROM 0x09E5D2: spawn 10 objects via 0x08A49C/0x09E69C from ROM descriptor tables 0x09E624..0x09E69B. */
#include "pb_auto.h"

/* Local helper for 0x000F1E (not counted here): advance LCG RNG seed at A5-0x250A and swap words in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u;
    wr32(m, addr, d0);
    r->d[0] = (d0 >> 16) | (d0 << 16);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x09E69C: initialize spawned object fields from D0-D4/D6, advance RNG, mask $20(A4), and set handler 9e6c8. */
static int sub_09E69C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x1Cu, r->d[0]);                   /* 0x09E69C move.l d0, $1c(a4) */
    wr16(m, a4 + 0x22u, (uint16_t)r->d[1]);         /* 0x09E6A0 move.w d1, $22(a4) */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[2]);         /* 0x09E6A4 move.w d2, $24(a4) */
    wr16(m, a4 + 0x08u, (uint16_t)r->d[3]);         /* 0x09E6A8 move.w d3, $8(a4) */
    wr16(m, a4 + 0x0Cu, (uint16_t)r->d[4]);         /* 0x09E6AC move.w d4, $c(a4) */
    wr16(m, a4 + 0x28u, (uint16_t)r->d[6]);         /* 0x09E6B0 move.w d6, $28(a4) */
    push_long(m, r, 0x0009E6BAu);                   /* 0x09E6B4 jsr $f1e.l */
    sub_000F1E(m, r);
    wr16(m, a4 + 0x20u, (uint16_t)(rd16(m, a4 + 0x20u) & 1u)); /* 0x09E6BA andi.w #$1, $20(a4) */
    wr32(m, r->a[6], 0x0009E6C8u);                  /* 0x09E6C0 move.l #$9e6c8, (a6) */
    r->a[7] += 4u;                                  /* 0x09E6C6 rts */
    return 0;
}

/* Local helper for Pb_08A49C supporting 0x09E69C (not counted here). */
static int sub_08A49C_09E69C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);
    uint16_t slot;

    if (fn != 0x0009E69Cu) {
        return Pb_08A49C(m, r);
    }

    wr32(m, a5 + 0x2410u, fn);
    push_word(m, r, rd16(m, a5 + 0x2414u));

    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;
    r->a[4] = a5 + 0x0C10u;
    wr16(m, a5 + 0x2414u, 0u);

    while ((int16_t)rd16(m, a5 + 0x2414u) < 0x0080) {
        if (rd32(m, r->a[6]) == 0u) {
            wr32(m, r->a[6], fn);
            push_long(m, r, 0x0008A4C4u);
            if (sub_09E69C(m, r) < 0) {
                return -1;
            }
            break;
        }
        r->a[6] += 4u;
        r->a[4] += 0x30u;
        slot = (uint16_t)(rd16(m, a5 + 0x2414u) + 1u);
        wr16(m, a5 + 0x2414u, slot);
    }

    r->a[4] = rd32(m, r->a[7] + 0u);
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

int Pb_09E5D2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w;

    r->a[7] -= 16u;                                 /* 0x09E5D2 movem.l a0-a3, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);

    r->a[0] = 0x0009E624u;                          /* 0x09E5D6 lea.l $9e624.l, a0 */
    r->a[1] = 0x0009E64Cu;                          /* 0x09E5DC lea.l $9e64c.l, a1 */
    r->a[2] = 0x0009E660u;                          /* 0x09E5E2 lea.l $9e660.l, a2 */
    r->a[3] = 0x0009E674u;                          /* 0x09E5E8 lea.l $9e674.l, a3 */
    r->d[6] = set_word(r->d[6], 0x0013u);           /* 0x09E5EE move.w #$13, d6 */
    d7w = 0x0009u;                                  /* 0x09E5F2 move.w #$9, d7 */

    for (;;) {
        r->d[0] = rd32(m, r->a[0]);                 /* 0x09E5F6 move.l (a0)+, d0 */
        r->a[0] += 4u;
        r->d[1] = set_word(r->d[1], rd16(m, r->a[1])); /* 0x09E5F8 move.w (a1)+, d1 */
        r->a[1] += 2u;
        r->d[2] = set_word(r->d[2], rd16(m, r->a[2])); /* 0x09E5FA move.w (a2)+, d2 */
        r->a[2] += 2u;
        r->d[3] = set_word(r->d[3], rd16(m, r->a[3])); /* 0x09E5FC move.w (a3)+, d3 */
        r->a[3] += 2u;
        r->d[4] = set_word(r->d[4], rd16(m, r->a[3])); /* 0x09E5FE move.w (a3)+, d4 */
        r->a[3] += 2u;

        r->a[7] -= 16u;                             /* 0x09E600 movem.l a0-a3, -(a7) */
        wr32(m, r->a[7] + 0u, r->a[0]);
        wr32(m, r->a[7] + 4u, r->a[1]);
        wr32(m, r->a[7] + 8u, r->a[2]);
        wr32(m, r->a[7] + 12u, r->a[3]);

        push_long(m, r, 0x0009E69Cu);               /* 0x09E604 move.l #$9e69c, -(a7) */
        push_long(m, r, 0x0009E610u);               /* 0x09E60A jsr $8a49c.l */
        if (sub_08A49C_09E69C(m, r) < 0) {
            return -1;
        }
        r->a[7] += 4u;                              /* 0x09E610 addq.w #$4, a7 */

        r->a[0] = rd32(m, r->a[7] + 0u);            /* 0x09E612 movem.l (a7)+, a0-a3 */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[2] = rd32(m, r->a[7] + 8u);
        r->a[3] = rd32(m, r->a[7] + 12u);
        r->a[7] += 16u;

        r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 0x0014u)); /* 0x09E616 addi.w #$14, d6 */
        if (d7w == 0u) {                            /* 0x09E61A dbra d7, $9e5f6 */
            d7w = 0xFFFFu;
            r->d[7] = set_word(r->d[7], d7w);
            break;
        }
        d7w--;
        r->d[7] = set_word(r->d[7], d7w);
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x09E61E movem.l (a7)+, a0-a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                  /* 0x09E622 rts */
    return 0;
}
