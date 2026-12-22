/* ROM 0x05E67C: decrement a countdown timer and handle expiry */
#include "kk_auto.h"

int Kk_05E67C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0];

    /* 0x05E67C: movem.l d1/a0, -(a7) */
    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, d1);
    wr32(m, r->a[7] + 4u, a0);

    /* 0x05E680: andi.w #$3, d0 */
    d0 &= 3u;
    /* 0x05E684: add.w d0, d0 */
    d0 = (d0 + d0) & 0xFFFFu;
    /* 0x05E686: add.w d0, d0 */
    d0 = (d0 + d0) & 0xFFFFu;
    /* 0x05E688: lea.l $5e6fe.l, a0 */
    a0 = 0x05E6FEu;
    /* 0x05E68E: movea.l (a0, d0.w), a0 */
    a0 = rd32(m, a0 + d0);

    /* 0x05E692: tst.l (a0) */
    {
        int32_t val = (int32_t)rd32(m, a0);
        /* 0x05E694: bmi.w $5e6de */
        if (val < 0) goto at_5e6de;
    }

    /* 0x05E698: move.b (a0), d1 */
    d1 = rd8(m, a0);
    /* 0x05E69A: cmp.b $1(a0), d1 */
    {
        uint8_t cmp_val = rd8(m, a0 + 1u);
        /* 0x05E69E: blt.w $5e6ee — signed: (int8)d1 < (int8)cmp_val */
        if ((int8_t)d1 < (int8_t)cmp_val) goto at_5e6ee;
    }

    /* 0x05E6A2: clr.b (a0) */
    wr8(m, a0, 0u);

    /* 0x05E6A4: move.b $2(a0), d0 */
    d0 = rd8(m, a0 + 2u);
    /* 0x05E6A8: andi.w #$ff, d0 */
    d0 &= 0xFFu;

    /* 0x05E6AC: subq.b #$1, $4(a0) */
    wr8(m, a0 + 4u, (uint8_t)(rd8(m, a0 + 4u) - 1u));
    /* 0x05E6B0: move.b $4(a0), d1 */
    d1 = rd8(m, a0 + 4u);
    /* 0x05E6B4: cmp.b $6(a0), d1 */
    {
        uint8_t cmp_val = rd8(m, a0 + 6u);
        /* 0x05E6B8: beq.w $5e6de */
        if (d1 == cmp_val) goto at_5e6de;
    }
    /* 0x05E6BC: dbra d0, $5e6ac */
    d0 = (d0 - 1u) & 0xFFFFu;
    if (d0 != 0xFFFFu) goto at_5e6ac;

    /* 0x05E6C0: move.b $3(a0), d0 */
    d0 = rd8(m, a0 + 3u);
    /* 0x05E6C4: andi.w #$ff, d0 */
    d0 &= 0xFFu;

    /* 0x05E6C8: subq.b #$1, $5(a0) */
    wr8(m, a0 + 5u, (uint8_t)(rd8(m, a0 + 5u) - 1u));
    /* 0x05E6CC: move.b $5(a0), d1 */
    d1 = rd8(m, a0 + 5u);
    /* 0x05E6D0: cmp.b $7(a0), d1 */
    {
        uint8_t cmp_val = rd8(m, a0 + 7u);
        /* 0x05E6D4: beq.w $5e6de */
        if (d1 == cmp_val) goto at_5e6de;
    }
    /* 0x05E6D8: dbra d0, $5e6c8 */
    d0 = (d0 - 1u) & 0xFFFFu;
    if (d0 != 0xFFFFu) goto at_5e6c8;

    /* 0x05E6DC: bra.b $5e6ee */
    goto at_5e6ee;

at_5e6de:
    /* 0x05E6DE: move.w $6(a0), d0 */
    d0 = rd16(m, a0 + 6u);
    /* 0x05E6E2: move.l #$ffffffff, (a0) */
    wr32(m, a0, 0xFFFFFFFFu);
    /* 0x05E6E8: movem.l (a7)+, d1/a0 */
    d1 = rd32(m, r->a[7] + 0u);
    a0 = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;
    /* 0x05E6EC: rts */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);                     /* only .b/.w operations: the high word stays */
    r->d[1] = d1;
    r->a[0] = a0;
    return 0;

at_5e6ee:
    /* 0x05E6EE: addq.b #$1, (a0) */
    wr8(m, a0, (uint8_t)(rd8(m, a0) + 1u));
    /* 0x05E6F0: move.w $4(a0), d0 */
    d0 = rd16(m, a0 + 4u);
    /* 0x05E6F4: movem.l (a7)+, d1/a0 */
    d1 = rd32(m, r->a[7] + 0u);
    a0 = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;
    /* 0x05E6F8: rts */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);                     /* only .b/.w operations: the high word stays */
    r->d[1] = d1;
    r->a[0] = a0;
    return 0;

at_5e6ac:
    /* 0x05E6AC: subq.b #$1, $4(a0) */
    wr8(m, a0 + 4u, (uint8_t)(rd8(m, a0 + 4u) - 1u));
    /* 0x05E6B0: move.b $4(a0), d1 */
    d1 = rd8(m, a0 + 4u);
    /* 0x05E6B4: cmp.b $6(a0), d1 */
    {
        uint8_t cmp_val = rd8(m, a0 + 6u);
        /* 0x05E6B8: beq.w $5e6de */
        if (d1 == cmp_val) goto at_5e6de;
    }
    /* 0x05E6BC: dbra d0, $5e6ac */
    d0 = (d0 - 1u) & 0xFFFFu;
    if (d0 != 0xFFFFu) goto at_5e6ac;
    goto at_5e6c0;

at_5e6c8:
    /* 0x05E6C8: subq.b #$1, $5(a0) */
    wr8(m, a0 + 5u, (uint8_t)(rd8(m, a0 + 5u) - 1u));
    /* 0x05E6CC: move.b $5(a0), d1 */
    d1 = rd8(m, a0 + 5u);
    /* 0x05E6D0: cmp.b $7(a0), d1 */
    {
        uint8_t cmp_val = rd8(m, a0 + 7u);
        /* 0x05E6D4: beq.w $5e6de */
        if (d1 == cmp_val) goto at_5e6de;
    }
    /* 0x05E6D8: dbra d0, $5e6c8 */
    d0 = (d0 - 1u) & 0xFFFFu;
    if (d0 != 0xFFFFu) goto at_5e6c8;
    goto at_5e6ee;

at_5e6c0:
    /* 0x05E6C0: move.b $3(a0), d0 */
    d0 = rd8(m, a0 + 3u);
    /* 0x05E6C4: andi.w #$ff, d0 */
    d0 &= 0xFFu;
    goto at_5e6c8;
}
