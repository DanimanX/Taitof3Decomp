/* ROM 0x0CD960: contact probe of the object at A4. 0x0CD73A first refreshes
 * its four corners; then the object position (A4+0x0C/A4+0x10) is made
 * camera-relative (A5+0x1BC4/A5+0x1BC6, plus 0x20 on the Y axis) and, if it
 * lies inside the 0x140 x 0xE8 window, two 18-byte records are pushed on the
 * A5+0x1D14 and A5+0x1D04 stacks: one from the block descriptor pointer at
 * A4+0x44 (with the word at A4+0x4C), the other when the long at descriptor-4
 * is positive (with the ROM word table 0xCD954 entry selected by the stage
 * selector at A5-0x6104). */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* 0x0BD516: probe one tile. D0 = X-1, D1 = Y-1 in world coordinates relative
 * to the A5 grid origin (A5+0x998/0x99A), scaled by 4 resp. 2, bounds-checked
 * against A5+0x99C/0x99E. Out of range gives D0 = 0; inside, A0 walks the row
 * offset table at A5+0x994 and D0.b becomes 0xFF when the top bit of the tile
 * byte is set (the caller's "beq" tests the low word). */
static uint32_t h_BD516(const f3mem_t *m, f3regs_t *r, uint32_t a5)
{
    uint32_t a0, tmp;
    int16_t d0, d1;

    /* 0x0BD516 sub.w $998(a5),d0 ; asr.w #$2,d0 ; cmp.w $99c(a5),d0 */
    d0 = (int16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u));
    d0 = (int16_t)(d0 >> 2);
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {    /* 0x0BD520 bcc */
        r->d[0] = 0u;                               /* 0x0BD542 moveq #0,d0 */
        return 0u;
    }
    /* 0x0BD522 sub.w $99a(a5),d1 ; asr.w #$1,d1 ; cmp.w $99e(a5),d1 */
    d1 = (int16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au));
    d1 = (int16_t)(d1 >> 1);
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {    /* 0x0BD52C bcc */
        r->d[0] = 0u;
        return 0u;
    }
    /* 0x0BD52E ext.l d0 */
    tmp = (uint32_t)(int32_t)d0;
    /* 0x0BD530 movea.l $994(a5),a0 ; adda.w (a0,d1.w*2),a0 */
    a0 = rd32(m, a5 + 0x0994u);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (int32_t)d1 * 2);
    /* 0x0BD538 bftst (a0){0:1} ; sne.b d0 ; ext.w d0 */
    tmp = (tmp & 0xFFFF0000u)
          | (uint16_t)(((EA_MAP_BIT(m, a0, d0)) != 0u) ? 0xFFFFu : 0x0000u);
    r->d[0] = tmp;
    return tmp;
}

/* 0x0BD642: look up the collision entry for the tile at D0/D1 (same grid and
 * scaling as 0x0BD516). A0 = entry, D0.w = the entry's first word; when the
 * grid is out of range A0 = 0x0BD5AE and D0.w = 0x7FFF. D2 is preserved. */
static void h_BD642(const f3mem_t *m, f3regs_t *r, uint32_t a5)
{
    uint32_t a0;
    int16_t d0, d1, d2;

    d0 = (int16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u));
    d0 = (int16_t)(d0 >> 2);
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu))
        goto out_of_range;                          /* 0x0BD64E bcc */
    d1 = (int16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au));
    d2 = (int16_t)(d1 >> 1);
    d1 = d2;
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu))
        goto out_of_range;                          /* 0x0BD65C bcc */
    /* 0x0BD65E movea.l $988(a5),a0 ; move.w (a0,d0.w*2),d0 */
    a0 = rd32(m, a5 + 0x0988u);
    d0 = (int16_t)rd16(m, a0 + (int32_t)d0 * 2);
    /* 0x0BD666 neg.w d0 ; adda.w -$2(a0,d0.w*2),a0 */
    d0 = (int16_t)(0u - (uint16_t)d0);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (int32_t)d0 * 2 - 2);
    /* 0x0BD66C subq.w #$4,a0 ; 0x0BD66E addq.w #$4,a0 ; scan Y buckets */
    a0 -= 4u;
    do {
        a0 += 4u;
    } while ((int16_t)r->d[1] > (int16_t)rd16(m, a0));   /* 0x0BD670 bgt */
    /* 0x0BD674 move.w (a0)+,d0 ; adda.w (a0),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a0);
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    r->a[0] = a0;
    return;

out_of_range:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x7FFFu;   /* 0x0BD67C move.w #$7fff,d0 */
    r->a[0] = 0x0BD5AEu;                            /* 0x0BD680 movea.l #$bd5ae,a0 */
}

/* One corner probe of 0x0CD73A: D0 = word (A4+xo) + dx, D1 = word (A4+yo) +
 * dy. A hit tiles A4+fo with 0xFFFF; a miss clears it and a second probe of
 * the same tile that hits replaces A4+xo / A4+fo from the entry at A0. */
static void h_corner(const f3mem_t *m, f3regs_t *r, uint32_t a4,
                     uint32_t xo, uint32_t yo, uint32_t fo,
                     int16_t dx, int16_t dy, uint32_t lo0, uint32_t lo1)
{
    const uint32_t a5 = r->a[5];

    r->d[1] = set_word(r->d[1], rd16(m, a4 + yo));
    r->d[0] = set_word(r->d[0], rd16(m, a4 + xo));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + dx));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + dy));
    if ((uint16_t)h_BD516(m, r, a5) != 0u) {        /* beq not taken */
        wr16(m, a4 + fo, 0xFFFFu);
        return;
    }
    wr16(m, a4 + fo, 0u);
    r->d[1] = set_word(r->d[1], rd16(m, a4 + yo));
    r->d[0] = set_word(r->d[0], rd16(m, a4 + xo));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + dx));
    if ((uint16_t)h_BD516(m, r, a5) == 0u)
        return;
    r->d[1] = set_word(r->d[1], rd16(m, a4 + yo));
    r->d[0] = set_word(r->d[0], rd16(m, a4 + xo));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + dx));
    h_BD642(m, r, a5);
    wr16(m, a4 + xo, rd16(m, r->a[0] + lo0));
    wr16(m, a4 + fo, rd16(m, r->a[0] + lo1));
}

/* 0x0CD73A: refresh the four corner checks at A4+0x24..0x3E. Only runs when
 * A4+0x4A or A4+0x04 is set; A4+0x24 (the top-left) also gates its two rows. */
static void h_CD73A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    if (rd16(m, a4 + 0x4Au) == 0u) {                /* 0x0CD73A tst.w $4a(a4) */
        if (rd16(m, a4 + 0x04u) == 0u)              /* 0x0CD742 tst.w $4(a4) */
            goto L_CD890;
    }
    push_long(m, r, 0x0CD74Cu);                     /* 0x0CD74A bsr.b $cd6ea */
    (void)Ea_0CD6EA(m, r);
    if (rd32(m, a4 + 0x24u) != 0u)                  /* 0x0CD74C tst.l $24(a4) */
        h_corner(m, r, a4, 0x24u, 0x2Cu, 0x28u, -1, -1, 0u, 4u);

    /* 0x0CD7A0 */
    h_corner(m, r, a4, 0x34u, 0x3Cu, 0x38u, -1, -1, 0u, 4u);

    /* 0x0CD7EC tst.l $24(a4) */
    if (rd32(m, a4 + 0x24u) != 0u)
        h_corner(m, r, a4, 0x26u, 0x2Cu, 0x2Au, 1, -1, 2u, 6u);

    /* 0x0CD842 */
    h_corner(m, r, a4, 0x36u, 0x3Cu, 0x3Au, 1, -1, 2u, 6u);

L_CD890:
    r->a[7] += 4u;                                  /* 0x0CD890 rts */
}

int Ea_0CD960(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint32_t d2, d3;

    push_long(m, r, 0x0CD964u);                     /* 0x0CD960 bsr.w $cd73a */
    h_CD73A(m, r);

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Cu));   /* 0x0CD964 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x10u));   /* 0x0CD968 */
    r->d[0] = set_word(r->d[0],                         /* 0x0CD96C sub.w */
                       (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC4u)));
    r->d[1] = set_word(r->d[1],                         /* 0x0CD970 sub.w */
                       (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x1BC6u)));
    r->d[1] = set_word(r->d[1],                         /* 0x0CD974 addi.w #$20 */
                       (uint16_t)((uint16_t)r->d[1] + 0x0020u));
    if ((int16_t)r->d[0] >= 0x140)                  /* 0x0CD978 cmpi/bge */
        goto L_CDA10;
    if ((int16_t)r->d[1] >= 0x00E8)                 /* 0x0CD980 cmpi/bge */
        goto L_CDA10;

    /* 0x0CD988 movea.l ([$44,a4],$4),a1 = mem32[mem32[a4+0x44] + 4] */
    a1 = rd32(m, rd32(m, a4 + 0x0044u) + 4u);
    r->a[1] = a1;

    /* 0x0CD990..0x0CD99A: (word (a1+2) + 1) << 4 + d0, give up when <= 0 */
    d2 = (uint16_t)rd16(m, a1 + 2u);
    d2 = (uint16_t)(d2 + 1u);
    d2 = (uint16_t)(d2 << 4);
    d2 = (uint16_t)(d2 + (uint16_t)r->d[0]);
    r->d[2] = set_word(r->d[2], (uint16_t)d2);
    if ((int16_t)d2 <= 0)                           /* 0x0CD99A ble */
        goto L_CDA10;
    /* 0x0CD99C..0x0CD9A4: (word (a1) + 1) << 4 + d1, give up when <= 0 */
    d2 = (uint16_t)rd16(m, a1);
    d2 = (uint16_t)(d2 + 1u);
    d2 = (uint16_t)(d2 << 4);
    d2 = (uint16_t)(d2 + (uint16_t)r->d[1]);
    r->d[2] = set_word(r->d[2], (uint16_t)d2);
    if ((int16_t)d2 <= 0)                           /* 0x0CD9A4 ble */
        goto L_CDA10;

    /* 0x0CD9A6 tst.w $1cfa(a5) : queue the block descriptor request */
    if (rd16(m, a5 + 0x1CFAu) != 0u) {
        a0 = rd32(m, a5 + 0x1D14u);                 /* 0x0CD9AC */
        wr16(m, a0 - 2u, 0u);                       /* 0x0CD9B0 */
        a0 -= 2u;
        wr16(m, a0 - 2u, 0u);                       /* 0x0CD9B4 */
        a0 -= 2u;
        wr16(m, a0 - 2u, rd16(m, a4 + 0x4Cu));      /* 0x0CD9B8 */
        a0 -= 2u;
        wr16(m, a0 - 2u, (uint16_t)r->d[1]);        /* 0x0CD9BC */
        a0 -= 2u;
        wr16(m, a0 - 2u, (uint16_t)r->d[0]);        /* 0x0CD9BE */
        a0 -= 2u;
        wr16(m, a0 - 2u, 0u);                       /* 0x0CD9C0 */
        a0 -= 2u;
        wr16(m, a0 - 2u, 0u);                       /* 0x0CD9C4 */
        a0 -= 2u;
        wr32(m, a0 - 4u, a1);                       /* 0x0CD9C8 move.l a1,-(a0) */
        a0 -= 4u;
        wr16(m, a5 + 0x1CFAu,                       /* 0x0CD9CA subq.w #$1 */
             (uint16_t)(rd16(m, a5 + 0x1CFAu) - 1u));
        wr32(m, a5 + 0x1D14u, a0);                  /* 0x0CD9CE */
        r->a[0] = a0;
    }

    /* 0x0CD9D2 move.l ([$44,a4],$fffc),d2 = mem32[mem32[a4+0x44] - 4] */
    d2 = rd32(m, rd32(m, a4 + 0x0044u) - 4u);
    r->d[2] = d2;
    if ((int32_t)d2 <= 0)                           /* 0x0CD9DA ble */
        goto L_CDA10;

    /* 0x0CD9DC move.w -$6104(a5),d3 ; 0x0CD9E0 move.w (d16,pc,d3.w*2),d3
     * (base = the extension word 0xCD9E2, +0xFF72 = -0x8E -> table 0xCD954) */
    d3 = set_word(r->d[3], rd16(m, a5 - 0x6104u));
    d3 = set_word(d3, rd16(m, 0x0CD954u + (uint32_t)((int32_t)(int16_t)d3 * 2)));
    r->d[3] = d3;
    if (rd16(m, a5 + 0x1CF2u) == 0u)                /* 0x0CD9E6 tst/beq */
        goto L_CDA10;
    a0 = rd32(m, a5 + 0x1D04u);                     /* 0x0CD9EC */
    wr16(m, a0 - 2u, 0u);                           /* 0x0CD9F0 */
    a0 -= 2u;
    wr16(m, a0 - 2u, 0u);                           /* 0x0CD9F4 */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)d3);                 /* 0x0CD9F8 */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[1]);            /* 0x0CD9FA */
    a0 -= 2u;
    wr16(m, a0 - 2u, (uint16_t)r->d[0]);            /* 0x0CD9FC */
    a0 -= 2u;
    wr16(m, a0 - 2u, 0u);                           /* 0x0CD9FE */
    a0 -= 2u;
    wr16(m, a0 - 2u, 0u);                           /* 0x0CDA02 */
    a0 -= 2u;
    wr32(m, a0 - 4u, d2);                           /* 0x0CDA06 move.l d2,-(a0) */
    a0 -= 4u;
    wr16(m, a5 + 0x1CF2u,                           /* 0x0CDA08 subq.w #$1 */
         (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
    wr32(m, a5 + 0x1D04u, a0);                      /* 0x0CDA0C */
    r->a[0] = a0;

L_CDA10:
    r->a[7] += 4u;                                  /* 0x0CDA10 rts */
    return 0;
}
