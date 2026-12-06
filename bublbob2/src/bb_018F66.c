/* ROM 0x018F66: player death/hit transition: decrement hurry/timer via
 * 0x0B2B20, latch frame/timers (A5+0x1B4 and 0x017868), update player-active
 * flags via 0x0C932A, set action 6 via 0x01B308, and branch on bit 1 of +2(A6)
 * to state 0x018FAC (returning) or 0x018FBE (fall).
 * Fixed: 0x0C932A's movem.l d0-d5/a0-a3 prologue/epilogue frame is written. */
#include "bb_auto.h"

/* ROM 0x0B2B20: if mode A5-0x326B == 2, decrement A5+0x6D3C clamped at A5+0x6D40 */
static int h_0B2B20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x326Bu) == 2u) {           /* 0x0B2B20 cmpi.b #2,-$326b(a5); 0x0B2B26 bne */
        int16_t d0 = (int16_t)(rd16(m, a5 + 0x6D3Cu) - 1u); /* 0x0B2B28 subq.w #1,$6d3c(a5) */
        wr16(m, a5 + 0x6D3Cu, (uint16_t)d0);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0; /* 0x0B2B2C move.w $6d3c(a5),d0 */
        if (d0 < (int16_t)rd16(m, a5 + 0x6D40u)) /* 0x0B2B30 cmp.w $6d40(a5),d0; 0x0B2B34 bge */
            wr16(m, a5 + 0x6D3Cu, rd16(m, a5 + 0x6D40u)); /* 0x0B2B36 move.w $6d40(a5),$6d3c(a5) */
    }
    r->a[7] += 4u;                              /* 0x0B2B3C rts */
    return 0;
}

/* ROM 0x017868: copy A5+0x1BA/0x1BE to A5+0x1B8/0x1BC */
static int h_017868(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x1B8u, rd16(m, a5 + 0x1BAu)); /* 0x017868 move.w $1ba(a5),$1b8(a5) */
    wr16(m, a5 + 0x1BCu, rd16(m, a5 + 0x1BEu)); /* 0x01786E move.w $1be(a5),$1bc(a5) */
    r->a[7] += 4u;                              /* 0x017874 rts */
    return 0;
}

/* ROM 0x0C932A: mark matching player A6 in A5+0x6ED0[0..3], clear inactive
 * slots (A5-0x3280[i] != 2), and set A5+0x6ED5 if bit 0 of A5+0x6EC5 is set */
static int h_0C932A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t sp = r->a[7] - 40u;                /* 0x0C932A movem.l d0-d5/a0-a3,-(a7) */
    uint32_t sv[10] = { r->d[0], r->d[1], r->d[2], r->d[3], r->d[4], r->d[5],
                        r->a[0], r->a[1], r->a[2], r->a[3] };
    int i, k;

    for (k = 0; k < 10; k++)
        wr32(m, sp + 4u * (uint32_t)k, sv[k]);

    for (i = 0; i < 4; i++) {                   /* 0x0C932E..0x0C934A */
        if (rd32(m, 0x000C9B78u + (uint32_t)i * 4u) == a6) { /* 0x0C9332..0x0C933A */
            wr8(m, a5 + 0x6ED0u + (uint32_t)i, 1u); /* 0x0C933E */
            break;
        }
    }
    for (i = 0; i < 4; i++) {                   /* 0x0C934E..0x0C9368 */
        if (rd8(m, a5 - 0x3280u + (uint32_t)i) != 2u) /* 0x0C935A cmpi.b #2,(a0,d1.w) */
            wr8(m, a5 + 0x6ED0u + (uint32_t)i, 0u); /* 0x0C9362 clr.b (a1,d1.w) */
    }
    if (rd8(m, a5 + 0x6EC5u) & 0x01u)           /* 0x0C936C btst #0,$6ec5(a5) */
        wr8(m, a5 + 0x6ED5u, 1u);               /* 0x0C9374 move.b #1,$6ed5(a5) */
    for (k = 0; k < 10; k++)                    /* 0x0C937A movem.l (a7)+,d0-d5/a0-a3 */
        wr32(m, sp + 4u * (uint32_t)k, sv[k]);
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2]; r->d[3] = sv[3];
    r->d[4] = sv[4]; r->d[5] = sv[5];
    r->a[0] = sv[6]; r->a[1] = sv[7]; r->a[2] = sv[8]; r->a[3] = sv[9];
    r->a[7] = sp + 40u + 4u;                    /* 0x0C937E rts */
    return 0;
}

int Bb_018F66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a4 = r->a[4];

    push_long(m, r, 0x00018F6Cu);               /* 0x018F66 jsr $b2b20.l */
    h_0B2B20(m, r);
    wr8(m, a5 + 0x6A66u, 0xFFu);                /* 0x018F6C st.b $6a66(a5) */
    wr16(m, a5 + 0x1B4u, rd16(m, a5 + 0x1B6u)); /* 0x018F70 move.w $1b6(a5),$1b4(a5) */
    push_long(m, r, 0x00018F7Au);               /* 0x018F76 bsr.w $17868 */
    h_017868(m, r);
    push_long(m, r, 0x00018F80u);               /* 0x018F7A jsr $c932a.l */
    h_0C932A(m, r);
    wr32(m, a4, 0x00018F86u);                   /* 0x018F80 move.l #$18f86,(a4) */
    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x80u);  /* 0x018F86 bset #7,$1(a6) */
    r->a[7] -= 6u;                              /* 0x018F8C pea (a6); 0x018F8E move.w #6,-(a7) */
    wr32(m, r->a[7] + 2u, a6);
    wr16(m, r->a[7], 6u);
    push_long(m, r, 0x00018F98u);               /* 0x018F92 jsr $1b308.l */
    Bb_01B308(m, r);
    r->a[7] += 6u;                              /* 0x018F98 adda.w #6,a7 */
    if ((rd8(m, a6 + 2u) & 0x02u) == 0u)        /* 0x018F9C btst #1,$2(a6); 0x018FA2 beq */
        return -1;                              /* 0x018FB8 (no capture reaches it yet, not counted) */
    wr32(m, a4, 0x00018FACu);                   /* 0x018FA4 move.l #$18fac,(a4) */
    r->a[7] += 4u;                              /* 0x018FAA rts */
    return 0;
}
