/* ROM 0x0B1902: when rainbow trigger byte A0+0x8E is nonzero, scan grid A4 for rainbow bubbles (type 0x24) adjacent to a popping color bubble and convert them to that color. */
#include "pb_auto.h"

/* ROM 0x0B4CBE: compute bubble slot pointer A1 in grid A4 at (D1.b, D2.b). */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    int16_t col = (int16_t)(int8_t)r->d[1];             /* 0x0B4CC2 */
    int16_t row = (int16_t)(int8_t)r->d[2];             /* 0x0B4CC4 */
    uint16_t w = rd8(m, 0x0041F828u);                   /* 0x0B4CC6..0x0B4CC8 */
    uint16_t idx;

    push_long(m, r, r->d[5]);                           /* 0x0B4CBE movem.l d5, -(a7) */
    idx = (uint16_t)((uint16_t)((uint16_t)row * w) + (uint16_t)col); /* 0x0B4CCE..0x0B4CD0 */
    idx = (uint16_t)(idx << 4);                         /* 0x0B4CD2 lsl.w #4, d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)col);
    r->d[2] = set_word(r->d[2], idx);
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)idx; /* 0x0B4CD4..0x0B4CD6 */
    r->d[5] = rd32(m, r->a[7]);                         /* 0x0B4CD8 movem.l (a7)+, d5 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0B4CDC rts */
    return 0;
}

/* ROM 0x0B1494: look up neighbor cell A2 in direction D0.w around A1, returning type byte in D1.b (0xFF if OOB). */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t tbl;
    int16_t dir;
    int8_t col, row;

    push_long(m, r, r->a[1]);                           /* 0x0B1494 movem.l d0/d2/a1, -(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[0]);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {          /* 0x0B1498..0x0B14A0 */
        tbl = ((rd8(m, a1 + 5u) & 0x01u) != 0u) ? 0x000B1500u : 0x000B150Cu;
    } else {
        tbl = ((rd8(m, a1 + 5u) & 0x01u) == 0u) ? 0x000B1500u : 0x000B150Cu;
    }
    r->a[2] = tbl;

    dir = (int16_t)(int8_t)r->d[0];                     /* 0x0B14C2 ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)dir);
    col = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2)) + (int8_t)rd8(m, a1 + 4u)); /* 0x0B14C4, 0x0B14CC */
    row = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2 + 1)) + (int8_t)rd8(m, a1 + 5u)); /* 0x0B14C8, 0x0B14D0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)col;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)row;

    if ((uint8_t)row < 0x0Fu && row >= 0 && col >= 0 && (uint8_t)col < rd8(m, 0x0041F828u)) { /* 0x0B14D4..0x0B14E8 */
        push_long(m, r, 0x000B14EEu);                   /* 0x0B14EA bsr.w $b4cbe */
        sub_0B4CBE(m, r);
        r->a[2] = r->a[1];                              /* 0x0B14EE movea.l a1, a2 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2] + 2u); /* 0x0B14F0 move.b $2(a2), d1 */
    } else {
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;      /* 0x0B14F6 move.b #$ff, d1 */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B14FA movem.l (a7)+, d0/d2/a1 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                      /* 0x0B14FE rts */
    return 0;
}

int Pb_0B1902(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a1;
    uint16_t d0w;

    if (rd8(m, r->a[0] + 0x8Eu) == 0u) {                /* 0x0B1902..0x0B1906 tst.b $8e(a0) ; beq $b196e */
        r->a[7] = sp + 4u;                              /* 0x0B196E rts */
        return 0;
    }

    r->a[7] = sp - 32u;                                 /* 0x0B190A movem.l d0-d2/a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);
    wr32(m, r->a[7] + 24u, r->a[3]);
    wr32(m, r->a[7] + 28u, r->a[4]);

    a1 = r->a[4];                                       /* 0x0B190E movea.l a4, a1 */
    d0w = rd16(m, 0x0041F788u);                         /* 0x0B1910 move.w $41f788.l, d0 */
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0w);

    for (;;) {
        r->a[7] -= 8u;                                  /* 0x0B1916 movem.l d0/a1, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, a1);

        if ((rd8(m, a1) & 0x80u) != 0u && rd8(m, a1 + 2u) == 0x24u) { /* 0x0B191A..0x0B1926 */
            uint16_t dir = 5u;                          /* 0x0B1928 move.w #$5, d0 */
            r->d[0] = set_word(r->d[0], dir);
            for (;;) {
                uint8_t ntype;
                push_long(m, r, 0x000B1930u);           /* 0x0B192C bsr.w $b1494 */
                sub_0B1494(m, r);
                ntype = rd8(m, r->a[2] + 2u);           /* 0x0B1930..0x0B193E */
                if (ntype != 0u && ntype < 9u) {
                    uint8_t d1b = (uint8_t)(rd8(m, r->a[2]) & 0xA0u); /* 0x0B1940..0x0B1946 */
                    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                    if (d1b == 0xA0u) {                 /* 0x0B194A beq $b1952 */
                        wr8(m, a1 + 2u, ntype);         /* 0x0B1952 move.b $2(a2), $2(a1) */
                        wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x02u)); /* 0x0B1958 bset #1, (a1) */
                        break;
                    }
                }
                dir = (uint16_t)(dir - 1u);             /* 0x0B194C dbra d0, $b192c */
                r->d[0] = set_word(r->d[0], dir);
                if (dir == 0xFFFFu) {
                    break;
                }
            }
        }

        r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B195C movem.l (a7)+, d0/a1 */
        a1 = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        a1 += 0x10u;                                    /* 0x0B1960 adda.l #$10, a1 */
        r->a[1] = a1;
        d0w = (uint16_t)((uint16_t)r->d[0] - 1u);       /* 0x0B1966 dbra d0, $b1916 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B196A movem.l (a7)+, d0-d2/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[3] = rd32(m, r->a[7] + 24u);
    r->a[4] = rd32(m, r->a[7] + 28u);
    r->a[7] = sp + 4u;                                  /* 0x0B196E rts */
    return 0;
}
