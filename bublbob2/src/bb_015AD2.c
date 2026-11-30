/* ROM 0x015AD2: playfield collision of the object at A6 against the tile
 * map at A5-0xB22 (0x24 bytes per row), hitbox at A4: vertical check
 * 0x015B56 then horizontal check 0x015BE4. */
#include "bb_auto.h"

#define MAP (-0x0B22)   /* $f4de(a5): tile map, 0x24 bytes per row */

static int16_t asr3(uint16_t w) { return (int16_t)((int16_t)w >> 3); }
static int nflag16(uint16_t a, uint16_t b) { return ((uint16_t)(a - b) & 0x8000u) != 0; }

/* movem.l <n regs>,-(a7): store the list low register first. */
static void save_regs(const f3mem_t *m, f3regs_t *r, const uint32_t *v, int n)
{
    int i;

    r->a[7] -= 4u * (uint32_t)n;
    for (i = 0; i < n; i++)
        wr32(m, r->a[7] + 4u * (uint32_t)i, v[i]);
}

/* ROM 0x015B56: vertical move: if the object's new Y row (A6+0xA, +3) differs
 * from the old one (A6+0x1E, +2) and lies in rows 4..0x1B, scan the columns
 * covered by A4's X extent (clamped to 2..0x25) and on the first free tile
 * snap A6+0xA to that row and set flags bit1(A6+2), bit0(A6+1).
 * d4-d7/a0 are saved/restored. */
static void h_015B56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a4 = r->a[4], a5 = r->a[5];
    uint32_t sv[5] = { r->d[4], r->d[5], r->d[6], r->d[7], r->a[0] };
    uint16_t d4, d5, d6, d7;
    uint32_t a0;

    save_regs(m, r, sv, 5);                     /* 0x015B56 movem.l d4-d7/a0,-(a7) */
    d7 = (uint16_t)asr3((uint16_t)(rd16(m, a6 + 0x0Au) + 3u + rd16(m, a4 + 6u))); /* 0x015B5A-0x015B64 */
    d6 = (uint16_t)asr3((uint16_t)(rd16(m, a6 + 0x1Eu) + 2u + rd16(m, a4 + 6u))); /* 0x015B66-0x015B70 */
    if (d6 == d7)                               /* 0x015B72 beq */
        goto out;
    if (!nflag16(d7, 0x1Cu))                    /* 0x015B76 bpl */
        goto out;
    if (nflag16(d7, 4u))                        /* 0x015B7C bmi */
        goto out;
    d4 = (uint16_t)asr3((uint16_t)(rd16(m, a4) + rd16(m, a6 + 6u))); /* 0x015B82-0x015B88 */
    if (nflag16(d4, 2u))                        /* 0x015B8A bpl */
        d4 = 2u;                                /* 0x015B90 */
    d5 = (uint16_t)asr3((uint16_t)(rd16(m, a4 + 2u) + rd16(m, a6 + 6u))); /* 0x015B94-0x015B9C */
    if (!nflag16(d5, 0x26u))                    /* 0x015B9E bmi */
        d5 = 0x25u;                             /* 0x015BA4 */
    d5 = (uint16_t)(d5 - d4);                   /* 0x015BA8 sub.w d4,d5 */
    if (d5 & 0x8000u)                           /* 0x015BAA bmi */
        goto out;
    d6 = (uint16_t)((uint32_t)d7 * 0x24u);      /* 0x015BAC mulu.w #$24 (low word used) */
    d6 = (uint16_t)(d6 + d4);                   /* 0x015BB2 add.w d4,d6 */
    a0 = a5 + (uint32_t)MAP + (uint32_t)(int32_t)(int16_t)d6; /* 0x015BB4 */
    for (;;) {
        uint8_t t = rd8(m, a0);                 /* 0x015BBC tst.b (a0)+ */
        a0 += 1u;
        if (t == 0u)
            break;                              /* 0x015BBE beq 0x015BC6 */
        d5 = (uint16_t)(d5 - 1u);               /* 0x015BC0 dbra d5 */
        if (d5 == 0xFFFFu)
            goto out;                           /* 0x015BC4 bra out */
    }
    d7 = (uint16_t)((uint16_t)(d7 << 3) - 3u - rd16(m, a4 + 6u)); /* 0x015BC6-0x015BCA */
    wr16(m, a6 + 0x0Au, d7);                    /* 0x015BCE */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x02u)); /* 0x015BD2 bset #1,2(a6) */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x01u)); /* 0x015BD8 bset #0,1(a6) */
out:
    r->a[7] += 20u;                             /* 0x015BDE movem.l (a7)+ restores */
    r->a[7] += 4u;                              /* 0x015BE2 rts */
}

/* ROM 0x015BE4: horizontal move: X (long at A6+6, 16.16) against the old X
 * (A6+0x1A); the leading edge (A4+0 moving left, A4+2 moving right) gives
 * the column. Column >= 0x26 -> clamp to the right wall (0x130), < 2 -> left
 * wall (8); otherwise a solid tile at the hitbox's mid row stops the object
 * at that column's edge. Sets bit1(A6+1) and bit2 (right) / bit3 (left).
 * d4-d7 are saved/restored. */
static void h_015BE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a4 = r->a[4], a5 = r->a[5];
    uint32_t sv[4] = { r->d[4], r->d[5], r->d[6], r->d[7] };
    uint32_t x, ox;
    uint16_t d5, d6, d7;
    int neg;

    save_regs(m, r, sv, 4);                     /* 0x015BE4 movem.l d4-d7,-(a7) */
    x = rd32(m, a6 + 6u);                       /* 0x015BE8 */
    ox = rd32(m, a6 + 0x1Au);
    if (x == ox)                                /* 0x015BEC cmp.l ; beq */
        goto out;
    neg = ((x - ox) & 0x80000000u) != 0;        /* 0x015BF4 smi d6 ; ext.w */
    d7 = (uint16_t)(x >> 16);                   /* 0x015BF8 swap d7 */
    d7 = (uint16_t)(d7 + rd16(m, a4 + (neg ? 0u : 2u))); /* 0x015BFA add.w 2(a4,d6.w*2) */
    d7 = (uint16_t)asr3(d7);                    /* 0x015BFE asr.w #3 */
    if (!nflag16(d7, 0x26u)) {                  /* 0x015C00 bpl 0x015C40 */
        d7 = 0x0130u;                           /* 0x015C40 */
        goto right;
    }
    if (nflag16(d7, 2u)) {                      /* 0x015C06 bmi 0x015C5C */
        d7 = 8u;                                /* 0x015C5C */
        goto left;
    }
    d5 = (uint16_t)asr3((uint16_t)(rd16(m, a4 + 6u) + rd16(m, a6 + 0x0Au))); /* 0x015C0C-0x015C14 */
    if (nflag16(d5, 3u))                        /* 0x015C16 bmi out */
        goto out;
    if (!nflag16(d5, 0x1Cu))                    /* 0x015C1C bpl out */
        goto out;
    d6 = (uint16_t)((uint32_t)d5 * 0x24u);      /* 0x015C22 mulu.w #$24 */
    d6 = (uint16_t)(d6 + d7);                   /* 0x015C28 add.w d7,d6 */
    if (rd8(m, a5 + (uint32_t)MAP + (uint32_t)(int32_t)(int16_t)d6) != 0u) /* 0x015C2A tst.b ; bne */
        goto out;
    d7 = (uint16_t)(d7 << 3);                   /* 0x015C32 asl.w #3 */
    if ((rd32(m, a6 + 6u) - rd32(m, a6 + 0x1Au)) & 0x80000000u) /* 0x015C34-0x015C3C bmi */
        goto left;
right:
    d7 = (uint16_t)(d7 - 1u - rd16(m, a4 + 2u)); /* 0x015C44 subq ; 0x015C46 sub.w 2(a4) */
    wr16(m, a6 + 6u, d7);                       /* 0x015C4A */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x04u)); /* 0x015C4E bset #2 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x02u)); /* 0x015C54 bset #1 */
    goto out;
left:
    d7 = (uint16_t)(d7 + 8u - rd16(m, a4));     /* 0x015C60 addq #8 ; 0x015C62 sub.w (a4) */
    wr16(m, a6 + 6u, d7);                       /* 0x015C64 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x08u)); /* 0x015C68 bset #3 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x02u)); /* 0x015C6E bset #1 */
out:
    r->a[7] += 16u;                             /* 0x015C74 movem.l (a7)+ restores */
    r->a[7] += 4u;                              /* 0x015C78 rts */
}

int Bb_015AD2(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00015AD6u);               /* 0x015AD2 bsr.w 0x015B56 */
    h_015B56(m, r);
    push_long(m, r, 0x00015ADAu);               /* 0x015AD6 bsr.w 0x015BE4 */
    h_015BE4(m, r);
    r->a[7] += 4u;                              /* 0x015ADA rts */
    return 0;
}
