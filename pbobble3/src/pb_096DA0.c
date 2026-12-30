/* ROM 0x096DA0: draw foreground/grid tile sprites from A5+0x3074 using stage table A5+0x305C via 0x0979A2. */
#include "pb_auto.h"

/* ROM 0x0973C4: look up tile attribute table pointer from 0x0987AC indexed by A5+0x305C into A0. */
static int sub_0973C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int16_t idx;

    /* 0x0973C4 movem.l d0, -(a7) */
    push_long(m, r, r->d[0]);

    /* 0x0973C8..0x0973D2 lea.l $987ac.l, a0 ; move.w $305c(a5), d0 ; movea.l (a0, d0.w * 4), a0 */
    idx = (int16_t)rd16(m, a5 + 0x305Cu);
    r->a[0] = rd32(m, (uint32_t)(0x000987AC + (int32_t)idx * 4));

    /* 0x0973D6..0x0973DA movem.l (a7)+, d0 ; rts */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x09743E: decode cell index D0 into (X, Y) offsets in (D0.w, D1.w) from table 0x097450. */
static int sub_09743E(const f3mem_t *m, f3regs_t *r)
{
    int16_t idx = (int16_t)r->d[0];
    uint16_t x = rd16(m, (uint32_t)(0x00097450 + (int32_t)idx * 4));
    uint16_t y = rd16(m, (uint32_t)(0x00097452 + (int32_t)idx * 4));

    /* 0x09743E..0x09744E */
    r->d[1] = set_word(r->d[1], y);
    r->d[0] = set_word(r->d[0], x);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0979A2: clip and queue a sprite descriptor via Pb_002A70. */
static int sub_0979A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint32_t a0;
    uint16_t d0, d1, d2, d3;

    /* 0x0979A2 link.w a6, #$0 */
    push_long(m, r, r->a[6]);
    a6 = r->a[7];
    r->a[6] = a6;

    /* 0x0979A6 movem.l d0-d5/a0, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    /* 0x0979AA..0x0979BE */
    a0 = rd32(m, a6 + 8u);
    d0 = (uint16_t)(rd16(m, a6 + 12u) + 0x00A0u);
    d1 = (uint16_t)(0x0098u - rd16(m, a6 + 14u));

    /* 0x0979BE..0x0979D8 */
    d2 = (uint16_t)(((uint16_t)rd8(m, a0 + 1u) + 1u) << 3);
    d3 = (uint16_t)(((uint16_t)rd8(m, a0) + 1u) << 4);
    d0 = (uint16_t)(d0 - d2 - rd16(m, a5 + 0x3064u));
    d1 = (uint16_t)(d1 - d3 + rd16(m, a5 + 0x3068u));

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = d2;
    r->d[3] = d3;

    /* 0x0979DC..0x0979F4 bounds check */
    if ((int16_t)d0 <= 0x0140 && (int16_t)d1 <= 0x00E8) {
        d2 = (uint16_t)(0u - (uint16_t)(d2 << 1));
        d3 = (uint16_t)(0u - d3);
        r->d[2] = d2;
        r->d[3] = d3;
        if ((int16_t)d0 > (int16_t)d2 && (int16_t)d1 > (int16_t)d3) {
            /* 0x0979F6..0x097A0E */
            push_word(m, r, rd16(m, a6 + 0x12u));
            push_word(m, r, rd16(m, a6 + 0x14u));
            push_word(m, r, d1);
            push_word(m, r, d0);
            push_word(m, r, rd16(m, a6 + 0x10u));
            push_long(m, r, a0);
            push_long(m, r, 0x00097A0Eu);
            Pb_002A70(m, r);
            r->a[7] += 14u;
        }
    }

    /* 0x097A12..0x097A18 movem.l (a7)+, d0-d5/a0 ; unlk a6 ; rts */
    r->d[0] = rd32(m, a6 - 28u);
    r->d[1] = rd32(m, a6 - 24u);
    r->d[2] = rd32(m, a6 - 20u);
    r->d[3] = rd32(m, a6 - 16u);
    r->d[4] = rd32(m, a6 - 12u);
    r->d[5] = rd32(m, a6 - 8u);
    r->a[0] = rd32(m, a6 - 4u);
    r->a[6] = rd32(m, a6);
    r->a[7] = a6 + 8u;
    return 0;
}

int Pb_096DA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint32_t d6 = 0u;
    uint16_t d7;

    /* 0x096DA0 bsr.w $973c4 */
    push_long(m, r, 0x00096DA4u);
    sub_0973C4(m, r);
    a0 = r->a[0];

    /* 0x096DA4..0x096DA8 */
    a1 = a5 + 0x3074u;
    r->a[1] = a1;
    r->d[6] = d6;

    for (;;) {
        /* 0x096DAA..0x096DAC move.w (a1)+, d7 ; bmi.b $96dde */
        d7 = rd16(m, a1);
        a1 += 2u;
        r->a[1] = a1;
        r->d[7] = set_word(r->d[7], d7);
        if ((int16_t)d7 < 0) {
            break;
        }

        /* 0x096DAE..0x096DB0 move.w d7, d0 ; bsr.w $9743e */
        r->d[0] = set_word(r->d[0], d7);
        push_long(m, r, 0x00096DB4u);
        sub_09743E(m, r);

        /* 0x096DB4 subi.w #$18, d1 */
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0018u));

        /* 0x096DB8 move.b (a0, d7.w), d6 */
        d6 = (d6 & 0xFFFFFF00u) | rd8(m, (uint32_t)((int32_t)a0 + (int32_t)(int16_t)d7));
        r->d[6] = d6;

        /* 0x096DBC..0x096DD8 push args and call 0x0979A2 */
        push_word(m, r, 0x01A2u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, rd32(m, (uint32_t)(0x00096DE0 + (int32_t)(int16_t)d6 * 4)));
        push_long(m, r, 0x00096DD8u);
        sub_0979A2(m, r);
        r->a[7] += 14u;
        a0 = r->a[0];
        a1 = r->a[1];
        d6 = r->d[6];
    }

    /* 0x096DDE rts */
    r->a[7] += 4u;
    return 0;
}
