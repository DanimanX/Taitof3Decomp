/* ROM 0x0B18CE: mark active non-empty, unvisited neighbors of bubble slot A1 with bit 6 of byte 1. */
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

int Pb_0B18CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0w;

    r->a[7] = sp - 24u;                                 /* 0x0B18CE movem.l d0-d1/a0-a3, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);
    wr32(m, r->a[7] + 20u, r->a[3]);

    d0w = 5u;                                           /* 0x0B18D2 move.w #$5, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    for (;;) {
        uint8_t d1b;
        push_long(m, r, 0x000B18DAu);                   /* 0x0B18D6 bsr.w $b1494 */
        sub_0B1494(m, r);
        d1b = (uint8_t)r->d[1];
        if ((rd8(m, r->a[2]) & 0x80u) != 0u             /* 0x0B18DA..0x0B18DE btst #7, (a2) ; beq $b18f8 */
            && d1b != 0u                                /* 0x0B18E0..0x0B18E2 tst.b d1 ; beq $b18f8 */
            && d1b != 0xFFu                             /* 0x0B18E4..0x0B18E8 cmpi.b #$ff, d1 ; beq $b18f8 */
            && (rd8(m, r->a[2] + 1u) & 0x80u) == 0u) {  /* 0x0B18EA..0x0B18F0 btst #7, $1(a2) ; bne $b18f8 */
            wr8(m, r->a[2] + 1u, (uint8_t)(rd8(m, r->a[2] + 1u) | 0x40u)); /* 0x0B18F2 bset #$6, $1(a2) */
        }
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0B18F8 dbra d0, $b18d6 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B18FC movem.l (a7)+, d0-d1/a0-a3 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[3] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                                  /* 0x0B1900 rts */
    return 0;
}
