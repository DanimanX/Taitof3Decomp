/* ROM 0x0A1C40: handle versus round-end / attack flags (0x41F836..0x41F840), reindex player bubble grids, clear tilemap layers, and assign round result animations. */
#include "pb_auto.h"

/* ROM 0x08C84A: clear dirty bit 6 of A5+0x2EDC and clear tilemap layers 0 and 1 via Pb_08BDB8. */
static int sub_08C84A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0 = a5 + 0x2EDCu;
    uint16_t d0w = 0x0006u;
    int rc;

    r->a[7] = save_sp;                              /* 0x08C84A movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    /* 0x08C84E..0x08C862 clear bit 6 of (A5+0x2EDC) */
    wr8(m, a0 + (d0w >> 3), (uint8_t)(rd8(m, a0 + (d0w >> 3)) & ~(1u << (d0w & 7u))));

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C864 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp;

    push_word(m, r, 0x00E7u);                       /* 0x08C868 */
    push_word(m, r, 0x0000u);                       /* 0x08C86C */
    push_word(m, r, 0x0000u);                       /* 0x08C870 */
    push_long(m, r, 0x0008C87Au);                   /* 0x08C874 jsr $8bdb8.l */
    if ((rc = Pb_08BDB8(m, r)) < 0) return rc;
    r->a[7] += 6u;                                  /* 0x08C87A lea.l $6(a7), a7 */

    push_word(m, r, 0x00E7u);                       /* 0x08C87E */
    push_word(m, r, 0x0000u);                       /* 0x08C882 */
    push_word(m, r, 0x0001u);                       /* 0x08C886 */
    push_long(m, r, 0x0008C890u);                   /* 0x08C88A jsr $8bdb8.l */
    if ((rc = Pb_08BDB8(m, r)) < 0) return rc;
    r->a[7] += 6u;                                  /* 0x08C890 lea.l $6(a7), a7 */

    r->a[7] += 4u;                                  /* 0x08C894 rts */
    return 0;
}

/* ROM 0x0B048C: scan entries backwards from A4 + (0x41F788)*16, numbering active (bit 7 set) entries at +3 and updating 0x41F7B8/0x41F7BA. */
static int sub_0B048C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[4];                          /* 0x0B0492 movea.l a4, a2 */
    uint16_t d0w = rd16(m, 0x0041F788u);            /* 0x0B0494 move.w $41f788.l, d0 */
    uint16_t d1w = (uint16_t)(d0w << 4);            /* 0x0B049A..0x0B049C move.w d0, d1 ; lsl.w #$4, d1 */

    wr16(m, 0x0041F7B8u, 0u);                       /* 0x0B048C clr.w $41f7b8.l */
    a2 = (uint32_t)((int32_t)a2 + (int32_t)(int16_t)d1w); /* 0x0B049E adda.w d1, a2 */

    do {                                            /* 0x0B04A0..0x0B04BE */
        if ((rd8(m, a2) & 0x80u) != 0u) {           /* 0x0B04A0..0x0B04A4 btst.b #$7, (a2) ; beq.b $b04b8 */
            uint16_t cnt = rd16(m, 0x0041F7B8u);    /* 0x0B04A6 move.w $41f7b8.l, d1 */
            d1w = cnt;
            wr8(m, a2 + 3u, (uint8_t)cnt);          /* 0x0B04AC move.b d1, $3(a2) */
            wr16(m, 0x0041F7B8u, (uint16_t)(cnt + 1u)); /* 0x0B04B0 addi.w #$1, $41f7b8.l */
        }
        a2 -= 0x10u;                                /* 0x0B04B8 suba.l #$10, a2 */
    } while (d0w-- != 0u);                          /* 0x0B04BE dbra d0, $b04a0 */

    wr16(m, 0x0041F7BAu, 0u);                       /* 0x0B04C2 clr.w $41f7ba.l */
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x0B04C8 rts */
    return 0;
}

/* ROM 0x0A1D48: assign sequential slot indices to active entries in 0x413610 via 0x0B048C and sync 0x413410+0x34/0x36. */
static int sub_0A1D48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = 0x00413610u;                      /* 0x0A1D48 lea.l $413610.l, a4 */
    uint32_t a0 = 0x00413410u;                      /* 0x0A1D4E lea.l $413410.l, a0 */

    r->a[4] = a4;
    r->a[0] = a0;
    wr16(m, 0x0041F7B8u, rd16(m, a0 + 0x34u));      /* 0x0A1D62 move.w $34(a0), $41f7b8.l */
    wr16(m, 0x0041F7BAu, rd16(m, a0 + 0x36u));      /* 0x0A1D6A move.w $36(a0), $41f7ba.l */

    push_long(m, r, 0x000A1D78u);                   /* 0x0A1D72 jsr $b048c.l */
    if (sub_0B048C(m, r) < 0) {
        return -1;
    }

    wr16(m, a0 + 0x36u, rd16(m, 0x0041F7BAu));      /* 0x0A1D78 move.w $41f7ba.l, $36(a0) */
    wr16(m, a0 + 0x34u, rd16(m, 0x0041F7B8u));      /* 0x0A1D80 move.w $41f7b8.l, $34(a0) */
    r->a[7] += 4u;                                  /* 0x0A1D88 rts */
    return 0;
}

int Pb_0A1C40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 8u;
    int proceed = 1;
    int rc;

    r->a[7] = save_sp;                              /* 0x0A1C40 movem.l a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);

    if ((rd8(m, 0x0041F840u) & 0x02u) != 0u &&      /* 0x0A1C44..0x0A1C56 */
        (rd8(m, 0x0041F83Fu) & 0x02u) != 0u) {
        wr8(m, 0x0041F83Fu, (uint8_t)(rd8(m, 0x0041F83Fu) & ~0x02u)); /* 0x0A1C58 */
        wr8(m, 0x0041F840u, (uint8_t)(rd8(m, 0x0041F840u) & ~0x02u)); /* 0x0A1C60 */
    }

    if ((rd8(m, 0x0041F83Au) & 0x40u) != 0u) {      /* 0x0A1C68..0x0A1C70 */
        wr8(m, 0x0041F836u, (uint8_t)(rd8(m, 0x0041F836u) | 0x01u)); /* 0x0A1C72 */
    } else if ((rd8(m, 0x0041F839u) & 0x40u) != 0u) { /* 0x0A1C7C..0x0A1C84 */
        wr8(m, 0x0041F837u, (uint8_t)(rd8(m, 0x0041F837u) | 0x01u)); /* 0x0A1C86 */
    } else if ((rd8(m, 0x0041F836u) & 0x01u) != 0u) { /* 0x0A1C90..0x0A1C98 */
        wr8(m, 0x0041F837u, (uint8_t)(rd8(m, 0x0041F837u) & ~0x01u)); /* 0x0A1CA8 */
    } else if ((rd8(m, 0x0041F837u) & 0x01u) == 0u) { /* 0x0A1C9A..0x0A1CA4 */
        proceed = 0;
    }

    if (proceed) {
        push_long(m, r, 0x000A1CB4u);               /* 0x0A1CB0 bsr.w $a1d48 */
        if ((rc = sub_0A1D48(m, r)) < 0) return rc;

        push_long(m, r, 0x000A1CB8u);               /* 0x0A1CB4 bsr.w $a1d56 */
        if ((rc = Pb_0A1D56(m, r)) < 0) return rc;

        wr8(m, 0x0040AFE6u, 1u);                    /* 0x0A1CB8 move.b #$1, $40afe6.l */
        wr16(m, 0x0041F772u, 6u);                   /* 0x0A1CC0 move.w #$6, $41f772.l */

        push_long(m, r, 0x000A1CCEu);               /* 0x0A1CC8 jsr $8c84a.l */
        if ((rc = sub_08C84A(m, r)) < 0) return rc;

        push_long(m, r, 0x000A1CD4u);               /* 0x0A1CCE jsr $8c896.l */
        if ((rc = Pb_08C896(m, r)) < 0) return rc;

        push_long(m, r, r->a[0]);                   /* 0x0A1CD4 movem.l a0, -(a7) */
        wr16(m, 0x00413410u + 0x38u, 0u);           /* 0x0A1CD8..0x0A1CDE clr.w $38(a0) */
        wr16(m, 0x00413510u + 0x38u, 0u);           /* 0x0A1CE2..0x0A1CE8 clr.w $38(a0) */
        r->a[0] = rd32(m, r->a[7]);                 /* 0x0A1CEC movem.l (a7)+, a0 */
        r->a[7] += 4u;

        if ((rd8(m, 0x0041F836u) & 0x01u) != 0u) {  /* 0x0A1CF0..0x0A1CF8 */
            wr8(m, 0x00413410u + 0x56u, 9u);        /* 0x0A1D1E..0x0A1D24 */
            wr8(m, 0x00413510u + 0x56u, 8u);        /* 0x0A1D2A..0x0A1D30 */
        } else if ((rd8(m, 0x0041F837u) & 0x01u) != 0u) { /* 0x0A1CFA..0x0A1D02 */
            wr8(m, 0x00413410u + 0x56u, 8u);        /* 0x0A1D04..0x0A1D0A */
            wr8(m, 0x00413510u + 0x56u, 9u);        /* 0x0A1D10..0x0A1D16 */
        }
    }

    r->a[0] = rd32(m, save_sp + 0u);                /* 0x0A1D36 movem.l (a7)+, a0-a1 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[7] = save_sp + 8u + 4u;                    /* 0x0A1D3A rts */
    return 0;
}
