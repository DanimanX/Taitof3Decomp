/* ROM 0x0C7A40: stage-transition dispatcher. 0x0C5778 clamps the selector word
 * at A5-0x6104 into the CMP2 bounds at 0xC5774 (0..9), then the long table at
 * 0xC7A4E is indexed with D0.w*4 and jumped to (memory indirect):
 *   entry 0 -> 0x0C7A8E  the normal stage scene build
 *   entry 1 -> 0x0C7B4A  stage variant: scroll band + one object record
 *   entry 2 -> 0x0C7BC0  stage variant: 3 blits, 0x0C9A24, one record
 *   entry 3 -> 0x0C7CB6  stage variant: 3 blits, 0x002F3A, one record
 *   entry 4 -> 0x0C7D88  stage variant: table-driven blits/clears, 0x0CB7BC
 *   entry 5 -> 0x0C7F2E  stage variant: scroll band, 0x1BF0/0x1BF2, one record
 *   entries 6..9 -> 0x0C7A4C, the bare rts
 * The handler rts returns straight to 0x0C7A40's caller, so the jump does not
 * push a return address. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* cmp2.w: C set when the value is outside the signed {lo,hi} pair. */
static int cmp2_w_out(int16_t v, int16_t lo, int16_t hi)
{
    return (lo <= hi) ? !(v >= lo && v <= hi) : !(v > hi || v < lo);
}

/* ROM 0x0C5778: clamp the selector A5-0x6104 into the signed bounds {0,9} at
 * 0xC5774/0xC5776 (outside: down to 0, up to 9). Only D0's low word changes. */
static void h_0C5778(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t v = (int16_t)rd16(m, a5 - 0x6104u);       /* 0x0C5778 move.w -$6104(a5) */
    int16_t lo = (int16_t)rd16(m, 0x000C5774u);
    int16_t hi = (int16_t)rd16(m, 0x000C5776u);

    /* 0x0C577C cmp2.w $c5774(pc),d0 ; 0x0C5782 bcc.b $c5794 */
    if (cmp2_w_out(v, lo, hi)) {
        /* 0x0C5784 cmp.w $c5774(pc),d0 ; 0x0C5788 bgt.b $c5790 */
        v = (v > (int16_t)rd16(m, 0x000C5774u))
                ? (int16_t)rd16(m, 0x000C5776u)        /* 0x0C5790 */
                : (int16_t)rd16(m, 0x000C5774u);       /* 0x0C578A */
    }
    r->d[0] = wset(r->d[0], (uint16_t)v);
    r->a[7] += 4u;                                    /* 0x0C5794 rts */
}

/* ROM 0x0C66BC: copy a ROM block {rows word, width word, data} into playfield
 * RAM. The block's first word is rows-1, the second is the row length; w_a's
 * 0x3FF field becomes the layer mask (bits 16-25) XORed into every long. The
 * destination cell is dst + ((row&0x1F)<<8) + ((col&0x3F)<<2). D0-D6/A0-A1 are
 * saved, so only memory changes. */
static void blit_C66BC(const f3mem_t *m, uint32_t src, uint32_t dst, uint16_t w_a,
                       uint16_t row0, uint16_t col0)
{
    const uint32_t mask = ((uint32_t)(w_a & 0x03FFu)) << 16; /* 0x0C66D0 andi.l */
    uint32_t a0 = src + 4u;
    uint16_t rows = (uint16_t)(rd16(m, src) - 1u);    /* 0x0C66D6/0x0C66E2 */
    uint16_t w = rd16(m, src + 2u);                   /* 0x0C66D8/0x0C66DA */
    uint32_t d2 = (((uint32_t)w << 16) | w) - 0x10001u; /* 0x0C66DC */

    for (;;) {
        uint32_t col = col0;                          /* 0x0C66E4 move.w $30(a7),d0 */
        uint16_t row = row0;
        for (;;) {
            /* 0x0C66EA/0x0C66EE bfins d1{19:5}, d0{24:6} */
            uint32_t off = ((uint32_t)(row & 0x1Fu) << 8)
                         | ((uint32_t)(col & 0x3Fu) << 2);
            wr32(m, dst + off, rd32(m, a0) ^ mask);    /* 0x0C66F2..0x0C66F6 */
            a0 += 4u;
            col = (uint16_t)(col + 1u);               /* 0x0C66FA */
            d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d2 - 1u);
            if ((uint16_t)d2 == 0xFFFFu)              /* 0x0C66FC dbra d2 */
                break;
        }
        d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d2 >> 16); /* 0x0C6700..04 */
        row0 = (uint16_t)(row0 + 1u);                 /* 0x0C6706 */
        rows = (uint16_t)(rows - 1u);
        if (rows == 0xFFFFu)                          /* 0x0C6708 dbra d3 */
            break;
    }
}

/* ROM 0x0C689C: same row/col walk as 0x0C66BC, but clr.l with no source/mask.
 * Stack words w1..w4 are rows-1, length-1, row, col. */
static void clear_C689C(const f3mem_t *m, f3regs_t *r, uint32_t dst, uint16_t w1,
                        uint16_t w2, uint16_t row0, uint16_t col0)
{
    uint16_t rows = (uint16_t)(w1 - 1u);              /* 0x0C68BA */
    uint16_t row = row0;                              /* 0x0C68A4 */
    uint16_t col = col0;                              /* 0x0C68BC move.w $20(a7),d0 */
    uint32_t d2 = (((uint32_t)w2 << 16) | w2) - 0x10001u; /* 0x0C68B0/0x0C68B4 */

    for (;;) {
        col = col0;                                   /* 0x0C68BC reload each row */
        for (;;) {
            uint32_t off = ((uint32_t)(row & 0x1Fu) << 8)  /* 0x0C68C2 bfins d1 */
                         | ((uint32_t)(col & 0x3Fu) << 2); /* 0x0C68C6 bfins d0 */
            wr32(m, dst + off, 0u);                   /* 0x0C68CA clr.l */
            col = (uint16_t)(col + 1u);               /* 0x0C68CE */
            d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d2 - 1u);
            if ((uint16_t)d2 == 0xFFFFu)              /* 0x0C68D0 dbra d2 */
                break;
        }
        d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d2 >> 16); /* 0x0C68D4..D8 */
        row = (uint16_t)(row + 1u);                   /* 0x0C68DA */
        rows = (uint16_t)(rows - 1u);
        if (rows == 0xFFFFu)                          /* 0x0C68DC dbra d3 */
            break;
    }
    /* a1 is the destination argument and movem only saves d0-d4/a0, so the
     * routine leaves a1 = dst (0x0C68A0 movea.l $1c(a7),a1). */
    r->a[1] = dst;
}

/* ROM 0x00380C: a0 = table[arg-1]+1 for arg in 1..count(0x8334), else 0.
 * D0 is saved and restored, so only A0 changes. */
static uint32_t sub_380C(const f3mem_t *m, uint16_t id)
{
    int16_t i = (int16_t)(uint16_t)(id - 1u);          /* 0x003818 subq.w #1,d0 */

    if ((uint16_t)i >= rd16(m, 0x00008334u))           /* 0x00381A/0x003820 bcc */
        return 0u;                                     /* 0x00382A */
    return rd32(m, 0x00007BC0u + (uint32_t)((int32_t)i * 4)) + 1u; /* 0x003822/26 */
}

/* ROM 0x0C76EA: claim the next free 4-byte slot in the A5+0x1B1C ring (16
 * probes from A5+0x1CAC, step 4, mask 0x3C). D0/D1/A1 are saved by the ROM.
 * On success the slot is published at A5+0x1ADC+4*counter and A0 points at it;
 * the failure path is moveq #0,d0. Returns 1 on success, 0 when full. */
static int sub_C76EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x1B1Cu;                        /* 0x0C76F0 */
    uint16_t d1 = rd16(m, a5 + 0x1CACu);               /* 0x0C76F4 */
    int probe;

    for (probe = 0; probe <= 0x0F; probe++) {          /* 0x0C76EE moveq #$f,d0 */
        d1 = (uint16_t)(d1 + 4u);                      /* 0x0C76F8 */
        d1 = (uint16_t)(d1 & 0x003Cu);                 /* 0x0C76FA */
        if (rd16(m, a0 + (uint32_t)(int16_t)d1) == 0u) /* 0x0C76FE tst.w */
            break;
    }
    if (probe > 0x0F) {                                /* 0x0C7704 dbra / 0x0C7708 */
        r->d[0] = 0u;                                  /* 0x0C770C moveq #$0,d0 */
        r->a[0] = a0;
        return 0;
    }
    wr16(m, a5 + 0x1CACu, d1);                         /* 0x0C7710 */
    a0 = a0 + (uint32_t)(int16_t)d1;                   /* 0x0C7714 */
    wr16(m, a5 + 0x1CAEu, (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u)); /* 0x0C7718 */
    {
        uint16_t n = rd16(m, a5 + 0x1CAEu);            /* 0x0C771C */
        wr32(m, a5 + 0x1ADCu + (uint32_t)((int16_t)n * 4), a0); /* 0x0C7724 */
    }
    r->a[0] = a0;
    return 1;
}

/* The 0x0C7B5C..0x0C7BBA spawn tail shared by handlers 1, 2, 4 and 5:
 * push id, 0x380C -> template, sign-extend its byte 1 into D7, call 0x342E,
 * claim a ring slot and stamp {type, id} into it. */
static void spawn_342E(const f3mem_t *m, f3regs_t *r, uint16_t id, uint16_t type)
{
    uint32_t a0, d7;

    push_word(m, r, id);
    a0 = sub_380C(m, id);                              /* 0x0C7B60 jsr $380c */
    r->a[0] = a0;
    r->a[7] += 2u;                                     /* addq.w #$2,a7 */
    d7 = (uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, a0 + 1u); /* move.b 1(a0),d7; ext.w */
    r->d[7] = wset(r->d[7], (uint16_t)d7);
    push_word(m, r, (uint16_t)d7);
    push_word(m, r, id);
    push_long(m, r, 0x000C7B7Au);                      /* jsr $342e */
    Ea_00342E(m, r);
    r->a[7] += 4u;                                     /* addq.l #$4,a7 */
    if (sub_C76EA(m, r)) {                             /* bsr $c76ea ; beq */
        wr16(m, r->a[0] + 2u, id);
        wr16(m, r->a[0], type);
    }
}

/* ROM 0x0C7B4A: scroll band, then (flag A5-0x7854 bit 0) one 0x1CE/0x1C1
 * record of type 0x8C. */
static void h_0C7B4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];

    push_long(m, r, 0x000C7B4Eu);                      /* 0x0C7B4A bsr.w $c7fb0 */
    Ea_0C7FB0(m, r);

    if ((rd8(m, a5 - 0x7854u) & 0x01u) == 0u) {        /* 0x0C7B4E/0x0C7B54 */
        r->a[7] = sp + 4u;                             /* 0x0C7BBE rts */
        return;
    }
    spawn_342E(m, r,
               (rd16(m, a5 + 0x1C38u) == 0u) ? 0x01CEu : 0x01C1u, 0x008Cu);
    r->a[7] = sp + 4u;                                 /* 0x0C7B8C/0x0C7BBE rts */
}

/* ROM 0x0C7BC0: 3 blits, scroll band, 0x0C9A24, then one 0x1D1/0x1C1 record of
 * type 0x21C. */
static void h_0C7BC0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];

    wr16(m, a5 + 0x1C00u, 0x0900u);                    /* 0x0C7BC0 */
    wr16(m, a5 + 0x1C4Au, 0x01E0u);                    /* 0x0C7BC6 */
    wr16(m, a5 + 0x1C4Eu, 0x0002u);                    /* 0x0C7BCC */
    wr16(m, a5 + 0x0A3Cu, 0xFE20u);                    /* 0x0C7BD2 */
    wr8(m, a5 + 0x1BF0u, 0xFFu);                       /* 0x0C7BD8 st.b */
    blit_C66BC(m, 0x000727E2u, 0x00610000u, 0x006Cu, 0x0003u, 0x0000u);
    blit_C66BC(m, 0x000727E2u, 0x00610000u, 0x006Cu, 0x0000u, 0x0000u);
    blit_C66BC(m, 0x0006F75Eu, 0x00612000u, 0x006Cu, 0x0002u, 0xFFF4u);
    push_long(m, r, 0x000C7C40u);                      /* 0x0C7C3C bsr.w $c7fb0 */
    Ea_0C7FB0(m, r);
    push_long(m, r, 0x000C7C44u);                      /* 0x0C7C40 bsr.w $c9a24 */
    Ea_0C9A24(m, r);

    if ((rd8(m, a5 - 0x7854u) & 0x01u) == 0u) {        /* 0x0C7C44/0x0C7C4A */
        r->a[7] = sp + 4u;                             /* 0x0C7CB4 rts */
        return;
    }
    spawn_342E(m, r,
               (rd16(m, a5 + 0x1C38u) == 0u) ? 0x01D1u : 0x01C1u, 0x021Cu);
    r->a[7] = sp + 4u;                                 /* 0x0C7C82/0x0C7CB4 rts */
}

/* ROM 0x0C7CB6: 3 blits, scroll band, then one 0x1D2/0x1C1 record passed to
 * 0x002F3A (no ring slot). */
static void h_0C7CB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint16_t id;

    blit_C66BC(m, 0x000768A2u, 0x00610000u, 0x007Au, 0xFFF0u, 0x0000u);
    blit_C66BC(m, 0x0007611Eu, 0x00612000u, 0x0090u, 0xFFF0u, 0x0000u);
    blit_C66BC(m, 0x00074982u, 0x00616000u, 0x0040u, 0xFFF0u, 0x0000u);
    push_long(m, r, 0x000C7D1Au);                      /* 0x0C7D16 bsr.w $c7fb0 */
    Ea_0C7FB0(m, r);
    wr8(m, a5 + 0x1BF0u, 0xFFu);                       /* 0x0C7D1A st.b */
    if ((rd8(m, a5 - 0x7854u) & 0x01u) == 0u) {        /* 0x0C7D1E/0x0C7D24 */
        r->a[7] = sp + 4u;                             /* 0x0C7D86 rts */
        return;
    }
    id = (rd16(m, a5 + 0x1C38u) == 0u) ? 0x01D2u : 0x01C1u;
    push_word(m, r, id);                               /* 0x0C7D2C/0x0C7D5A */
    {
        uint32_t a0 = sub_380C(m, id);                 /* 0x0C7D30 jsr $380c */
        uint32_t d7;
        r->a[0] = a0;
        r->a[7] += 2u;
        d7 = (uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, a0 + 1u);
        r->d[7] = wset(r->d[7], (uint16_t)d7);
        push_word(m, r, (uint16_t)d7);
        push_word(m, r, id);
        push_long(m, r, 0x000C7D4Au);                  /* 0x0C7D44 jsr $342e */
        Ea_00342E(m, r);
        r->a[7] += 4u;
    }
    push_word(m, r, id);                               /* 0x0C7D4C/0x0C7D7A */
    push_long(m, r, 0x000C7D56u);                      /* 0x0C7D50 jsr $2f3a */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                     /* addq.l #$2,a7 */
    r->a[7] = sp + 4u;                                 /* 0x0C7D58/0x0C7D86 rts */
}

/* ROM 0x0C7D88: 13 table-driven blits at 0x0C7E50, then 3 block clears, then
 * scroll band, 0x0CB7BC and one ring record of type 0x816; the flag path adds
 * a 0x1D4/0x1C1 record of type 0x23A. */
static void h_0C7D88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7], a4 = 0x000C7E50u;

    wr16(m, a5 + 0x1C00u, 0x08B0u);                    /* 0x0C7D88 */
    wr8(m, a5 + 0x1BF0u, 0xFFu);                       /* 0x0C7D8E st.b */
    /* 0x0C7D92 lea.l $c7e50(pc),a4 ; 0x0C7D96..0x0C7DAA: 14-byte records
     * {3 words, 2 longs} blitted until the next record's first word is 0. */
    for (;;) {
        uint16_t w1 = rd16(m, a4), w2 = rd16(m, a4 + 2u), w3 = rd16(m, a4 + 4u);
        uint32_t l1 = rd32(m, a4 + 6u), l2 = rd32(m, a4 + 10u);
        a4 += 14u;
        blit_C66BC(m, l2, l1, w1, w2, w3);
        if (rd16(m, a4) == 0u)                         /* 0x0C7DA8 tst.w */
            break;
    }
    a4 += 2u;                                          /* 0x0C7DAC */
    /* 0x0C7DB0..0x0C7DBA: 12-byte records {4 words, long} cleared through
     * 0x0C689C while the record's first word is non-negative. */
    while ((int16_t)rd16(m, a4) >= 0) {                /* 0x0C7DC2/0x0C7DC4 bpl */
        uint16_t w1 = rd16(m, a4), w2 = rd16(m, a4 + 2u);
        uint16_t w3 = rd16(m, a4 + 4u), w4 = rd16(m, a4 + 6u);
        uint32_t l = rd32(m, a4 + 8u);
        a4 += 12u;
        clear_C689C(m, r, l, w1, w2, w3, w4);
    }
    push_long(m, r, 0x000C7DC6u);                      /* 0x0C7DC6 bsr.w $c7fb0 */
    Ea_0C7FB0(m, r);
    push_long(m, r, 0x000C7DCAu);                      /* 0x0C7DCA bsr.w $cb7bc */
    Ea_0CB7BC(m, r);
    if (sub_C76EA(m, r)) {                             /* 0x0C7DCE bsr / beq */
        wr16(m, r->a[0] + 2u, 0x0071u);                /* 0x0C7DD4 */
        wr16(m, r->a[0], 0x0816u);                     /* 0x0C7DDA */
    }
    if ((rd8(m, a5 - 0x7854u) & 0x01u) == 0u) {        /* 0x0C7DDE/0x0C7DE4 */
        r->a[7] = sp + 4u;                             /* 0x0C7E4E rts */
        return;
    }
    spawn_342E(m, r,
               (rd16(m, a5 + 0x1C38u) == 0u) ? 0x01D4u : 0x01C1u, 0x023Au);
    r->a[7] = sp + 4u;                                 /* 0x0C7E1C/0x0C7E4E rts */
}

/* ROM 0x0C7F2E: scroll band, clear the A5+0x1C00 word, set A5+0x1BF0/0x1BF2,
 * then one 0x1D8/0x1C1 record of type 0x3C. */
static void h_0C7F2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];

    push_long(m, r, 0x000C7F32u);                      /* 0x0C7F2E bsr.w $c7fb0 */
    Ea_0C7FB0(m, r);
    wr16(m, a5 + 0x1C00u, 0u);                         /* 0x0C7F32 clr.w */
    wr8(m, a5 + 0x1BF2u, 0xFFu);                       /* 0x0C7F36 st.b */
    wr8(m, a5 + 0x1BF0u, 0xFFu);                       /* 0x0C7F3A st.b */
    if ((rd8(m, a5 - 0x7854u) & 0x01u) == 0u) {        /* 0x0C7F3E/0x0C7F44 */
        r->a[7] = sp + 4u;                             /* 0x0C7FAE rts */
        return;
    }
    spawn_342E(m, r,
               (rd16(m, a5 + 0x1C38u) == 0u) ? 0x01D8u : 0x01C1u, 0x003Cu);
    r->a[7] = sp + 4u;                                 /* 0x0C7F7C/0x0C7FAE rts */
}

int Ea_0C7A40(const f3mem_t *m, f3regs_t *r)
{
    int16_t idx;
    uint32_t target;

    push_long(m, r, 0x000C7A44u);                      /* 0x0C7A40 bsr.w $c5778 */
    h_0C5778(m, r);

    /* 0x0C7A44 jmp ([$c7a4e,pc,d0.w*4]): load the handler pointer from the
     * 16-long table at 0x0C7A4E (D0.w sign-extended, *4). */
    idx = (int16_t)(uint16_t)r->d[0];
    target = rd32(m, 0x000C7A4Eu + (uint32_t)((int32_t)idx * 4));

    if (target == 0x000C7A8Eu) {                       /* table[0] */
        Ea_0C7A8E(m, r);                               /* rts pops the caller's PC */
        return 0;
    }
    if (target == 0x000C7B4Au) { h_0C7B4A(m, r); return 0; }
    if (target == 0x000C7BC0u) { h_0C7BC0(m, r); return 0; }
    if (target == 0x000C7CB6u) { h_0C7CB6(m, r); return 0; }
    if (target == 0x000C7D88u) { h_0C7D88(m, r); return 0; }
    if (target == 0x000C7F2Eu) { h_0C7F2E(m, r); return 0; }

    /* 0x0C7A66..0x0C7A86 (indices 6..9) hold 0x0C7A4C, the bare rts. */
    r->a[7] += 4u;
    return 0;
}
