/* ROM 0x0C7A8E: stage-transition scene build. Sets the A5+0x1C00 word to
 * 0x1C0, copies two ROM blocks (0x061072: 4 rows of 20 tile records, 0x061166:
 * 28 rows of 20) into playfield RAM at 0x610000 through the 0x0C66BC blitter
 * (each long XORed with 0x500000 = the layer/priority bits), rebuilds the
 * 0x0C7FB0 scroll band, and, when the A5-0x7854 bit 0 flag is set, queues the
 * "next stage" object record 0x1CF (A5+0x1C38 clear) or 0x1C1 (set) into a
 * free A5+0x1B1C slot, writing type 0x21C into the slot. */
#include "ea_auto.h"

/* ROM 0x0C66BC: ROM-block blitter. src points at {rows word, width word, data};
 * rows+1 rows of width+1 longs are copied to dst + ((row & 0x1F) << 8) +
 * ((col & 0x3F) << 2), each XORed with the layer mask taken from the caller's
 * 0x50 stack word (0x03FF0000 of it, i.e. 0x00500000 here). D0-D6/A0-A1 are
 * saved, so only memory changes. */
static void blit_C66BC(const f3mem_t *m, uint32_t src, uint32_t dst,
                       uint16_t d1, uint16_t d0)
{
    const uint32_t mask = 0x00500000u;               /* 0x0C66CC $34(a7) & 0x03FF0000 */
    uint32_t a0 = src + 2u;                          /* 0x0C66D6 move.w (a0)+,d3 */
    uint16_t rows = (uint16_t)(rd16(m, src) - 1u);   /* 0x0C66E2 subq.w #$1,d3 */
    uint16_t w = rd16(m, src + 2u);                  /* 0x0C66D8/0x0C66DA */
    uint32_t d2 = (((uint32_t)w << 16) | w) - 0x10001u; /* 0x0C66DC subi.l */

    a0 = src + 4u;
    for (;;) {
        uint32_t col = d0;                           /* 0x0C66E4 move.w $30(a7),d0 */
        for (;;) {
            /* 0x0C66EA/0x0C66EE bfins: d1 -> bits 12..8, d0 -> bits 7..2 */
            uint32_t off = ((uint32_t)(d1 & 0x1Fu) << 8)
                         | ((uint32_t)(col & 0x3Fu) << 2);
            wr32(m, dst + off, rd32(m, a0) ^ mask);  /* 0x0C66F2..0x0C66F6 */
            a0 += 4u;
            col = (uint16_t)(col + 1u);              /* 0x0C66FA addq.w #$1,d0 */
            d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d2 - 1u);
            if ((uint16_t)d2 == 0xFFFFu)             /* 0x0C66FC dbra d2 */
                break;
        }
        /* 0x0C6700..0x0C6704 move.l d2,d0 ; swap d0 ; move.w d0,d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d2 >> 16);
        d1 = (uint16_t)(d1 + 1u);                    /* 0x0C6706 addq.w #$1,d1 */
        rows = (uint16_t)(rows - 1u);
        if (rows == 0xFFFFu)                         /* 0x0C6708 dbra d3 */
            break;
    }
}

/* ROM 0x00380C: a0 = table[arg-1] + 1 for arg in 1..count(0x8334), else 0.
 * D0 is saved and restored, so only A0 changes. */
static uint32_t sub_380C(const f3mem_t *m, uint16_t id)
{
    int16_t i = (int16_t)(uint16_t)(id - 1u);        /* 0x003818 subq.w #$1,d0 */

    if ((uint16_t)i >= rd16(m, 0x00008334u))         /* 0x00381A/0x003820 bcc */
        return 0u;                                   /* 0x00382A movea.l #$0,a0 */
    return rd32(m, 0x00007BC0u + (uint32_t)((int32_t)i * 4)) + 1u; /* 0x003822/0x003826 */
}

/* ROM 0x0C76EA: claim the next free 4-byte slot word in the A5+0x1B1C ring
 * (16 probes from A5+0x1CAC, step 4, mask 0x3C). D0/D1/A1 are saved. On success
 * A5+0x1CAC = probe, A5+0x1CAE += 1, a0 = the slot and the slot address is
 * stored at A5+0x1ADC+4*counter; the `move.l a0,(a1,d0.w*4)` that ends that
 * path also clears Z, which is what the caller's beq tests (the failure path
 * ends in `moveq #$0,d0`). Returns 1 on success (a0 set), 0 on failure. */
static int sub_C76EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x1B1Cu;                      /* 0x0C76F0 */
    uint16_t d1 = rd16(m, a5 + 0x1CACu);             /* 0x0C76F4 */
    int probe;

    for (probe = 0; probe <= 0x0F; probe++) {        /* 0x0C76EE moveq #$f,d0 */
        d1 = (uint16_t)(d1 + 4u);                    /* 0x0C76F8 addq.w #$4,d1 */
        d1 = (uint16_t)(d1 & 0x003Cu);               /* 0x0C76FA andi.w #$3c,d1 */
        if (rd16(m, a0 + (uint32_t)(int16_t)d1) == 0u) /* 0x0C76FE tst.w */
            break;
    }
    if (probe > 0x0F) {                              /* 0x0C7704 dbra / 0x0C7708 */
        r->d[0] = 0u;                                /* 0x0C770C moveq #$0,d0 */
        r->a[0] = a0;
        return 0;
    }
    wr16(m, a5 + 0x1CACu, d1);                       /* 0x0C7710 */
    a0 = a0 + (uint32_t)(int16_t)d1;                 /* 0x0C7714 lea (a0,d1.w),a0 */
    wr16(m, a5 + 0x1CAEu, (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u)); /* 0x0C7718 */
    {
        uint16_t n = rd16(m, a5 + 0x1CAEu);          /* 0x0C771C move.w $1cae(a5),d0 */
        wr32(m, a5 + 0x1ADCu + (uint32_t)((int16_t)n * 4), a0); /* 0x0C7724 */
    }
    r->a[0] = a0;
    return 1;
}

int Ea_0C7A8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1, d2, d3, d7;
    uint32_t a0;
    int found;

    /* 0x0C7A8E move.w #$1c0,$1c00(a5) */
    wr16(m, a5 + 0x1C00u, 0x01C0u);

    /* 0x0C7A94..0x0C7AB0: push 0x50, 0xFFFD, 0, dst 0x610000, src 0x061072,
     * bsr $c66bc, lea.l $e(a7),a7. The blitter saves D0-D6/A0-A1 and only the
     * 0x50 word survives into it ($34(a7) & 0x03FF0000), so the stack net is 0. */
    blit_C66BC(m, 0x00061072u, 0x00610000u, 0xFFFDu, 0u);
    /* 0x0C7AB4..0x0C7AD0: push 0x50, 0, 0, dst 0x610000, src 0x061166 */
    blit_C66BC(m, 0x00061166u, 0x00610000u, 0x0000u, 0u);

    /* 0x0C7AD4 bsr.w $c7fb0 (the scroll band, D0-D3/A0 change) */
    push_long(m, r, 0x0C7AD8u);
    Ea_0C7FB0(m, r);
    d0 = r->d[0];
    d1 = r->d[1];
    d2 = r->d[2];
    d3 = r->d[3];

    /* 0x0C7AD8 btst.b #$0,-$7854(a5) ; 0x0C7ADE beq.b $c7b48 */
    if ((rd8(m, a5 - 0x7854u) & 0x01u) == 0u) {
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        r->a[7] = sp + 4u;                           /* 0x0C7B48 rts */
        return 0;
    }

    /* 0x0C7AE0 tst.w $1c38(a5) ; 0x0C7AE4 bne.b $c7b18 */
    if (rd16(m, a5 + 0x1C38u) == 0u) {
        /* ---- 0x0C7AE6: record id 0x1CF ---- */
        push_word(m, r, 0x01CFu);                    /* 0x0C7AE6 */
        a0 = sub_380C(m, 0x01CFu);                   /* 0x0C7AEA jsr $380c */
        r->a[0] = a0;
        r->a[7] += 2u;                               /* 0x0C7AF0 addq.w #$2,a7 */
        d7 = (uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, a0 + 1u); /* 0x0C7AF2/0x0C7AF6 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;

        /* 0x0C7AF8..0x0C7B04: jsr $342e with (0x1CF, d7) */
        push_word(m, r, (uint16_t)d7);
        push_word(m, r, 0x01CFu);
        push_long(m, r, 0x0C7B04u);
        Ea_00342E(m, r);
        r->a[7] += 4u;                               /* 0x0C7B04 addq.l #$4,a7 */

        /* 0x0C7B06 bsr.w $c76ea ; 0x0C7B0A beq.b $c7b16 */
        push_long(m, r, 0x0C7B0Au);
        found = sub_C76EA(m, r);
        r->a[7] += 4u;                               /* the helper was not entered by rts */
        if (found) {
            wr16(m, r->a[0] + 2u, 0x01CFu);          /* 0x0C7B0C */
            wr16(m, r->a[0], 0x021Cu);               /* 0x0C7B12 */
        }
    } else {
        /* ---- 0x0C7B18: record id 0x1C1 ---- */
        push_word(m, r, 0x01C1u);                    /* 0x0C7B18 */
        a0 = sub_380C(m, 0x01C1u);                   /* 0x0C7B1C jsr $380c */
        r->a[0] = a0;
        r->a[7] += 2u;                               /* 0x0C7B22 */
        d7 = (uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, a0 + 1u); /* 0x0C7B24/0x0C7B28 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;

        /* 0x0C7B2A..0x0C7B36: jsr $342e with (0x1C1, d7) */
        push_word(m, r, (uint16_t)d7);
        push_word(m, r, 0x01C1u);
        push_long(m, r, 0x0C7B36u);
        Ea_00342E(m, r);
        r->a[7] += 4u;                               /* 0x0C7B36 addq.l #$4,a7 */

        /* 0x0C7B38 bsr.w $c76ea ; 0x0C7B3C beq.b $c7b48 */
        push_long(m, r, 0x0C7B3Cu);
        found = sub_C76EA(m, r);
        r->a[7] += 4u;
        if (found) {
            wr16(m, r->a[0] + 2u, 0x01C1u);          /* 0x0C7B3E */
            wr16(m, r->a[0], 0x021Cu);               /* 0x0C7B44 */
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[7] = sp + 4u;                               /* 0x0C7B16 / 0x0C7B48 rts */
    return 0;
}
