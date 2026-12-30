/* ROM 0x0B652C: initialize high-score name entry state, check/insert player score into ranking table, and draw ranking table. */
#include "pb_auto.h"

/* ROM 0x0AB2CA: draw score digits at (D0.w, D1.w) for entry A2 via Pb_0AB2D2 and Pb_0AB596. */
static int sub_0AB2CA(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x000AB2CEu);                       /* 0x0AB2CA bsr.w $ab2d2 */
    if ((rc = Pb_0AB2D2(m, r)) < 0) return rc;
    return Pb_0AB596(m, r);                             /* 0x0AB2CE bra.w $ab596 */
}

static int draw_spr_2a70(const f3mem_t *m, f3regs_t *r, uint32_t spr,
                         uint16_t pal, uint16_t x, uint16_t y, uint32_t ret_2a70)
{
    int rc;

    push_word(m, r, 0x0000u);
    push_word(m, r, pal);
    push_word(m, r, y);
    push_word(m, r, x);
    push_word(m, r, 0x0000u);
    push_long(m, r, spr);
    push_long(m, r, ret_2a70);
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;
    return 0;
}

/* ROM 0x08A80C: tile RLE block at A0 across (D3+1)x(D4+1) grid in tile RAM layer 0x612000 with strides D6 and palette D5. */
static int sub_08A80C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);     /* 0x08A80C move.w d1, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);        /* 0x08A80E swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);     /* 0x08A810 move.w d3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);        /* 0x08A812 swap d0 */

    for (;;) {
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]); /* 0x08A814 move.w d0, d1 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x08A816 swap d0 */
        r->d[3] = set_word(r->d[3], (uint16_t)r->d[0]); /* 0x08A818 move.w d0, d3 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x08A81A swap d0 */

        for (;;) {
            uint32_t save_sp = r->a[7] - 8u;
            uint16_t col, row;

            r->a[7] = save_sp;                          /* 0x08A81C movem.l d1-d2, -(a7) */
            wr32(m, save_sp + 0u, r->d[1]);
            wr32(m, save_sp + 4u, r->d[2]);

            push_word(m, r, 0u);                        /* 0x08A820 clr.w -(a7) */
            push_word(m, r, 0u);                        /* 0x08A822 clr.w -(a7) */
            push_word(m, r, 0u);                        /* 0x08A824 clr.w -(a7) */
            push_word(m, r, (uint16_t)r->d[5]);         /* 0x08A826 move.w d5, -(a7) */

            col = (uint16_t)((uint16_t)r->d[1] << 2);   /* 0x08A828 asl.w #$2, d1 */
            row = (uint16_t)((uint16_t)r->d[2] << 7);   /* 0x08A82A asl.w #$7, d2 */
            col = (uint16_t)(col + row);                /* 0x08A82C add.w d2, d1 */
            r->d[2] = set_word(r->d[2], row);
            r->d[1] = (uint32_t)(int32_t)(int16_t)col + 0x00612000u; /* 0x08A82E..0x08A830 ext.l d1 ; addi.l #$612000, d1 */

            push_long(m, r, r->d[1]);                   /* 0x08A836 move.l d1, -(a7) */
            push_long(m, r, r->a[0]);                   /* 0x08A838 move.l a0, -(a7) */
            push_long(m, r, 0x0008A840u);               /* 0x08A83A jsr $53a0.l */
            if ((rc = Pb_0053A0(m, r)) < 0) return rc;
            r->a[7] += 16u;                             /* 0x08A840 lea.l $10(a7), a7 */

            r->d[1] = rd32(m, save_sp + 0u);            /* 0x08A844 movem.l (a7)+, d1-d2 */
            r->d[2] = rd32(m, save_sp + 4u);
            r->a[7] += 8u;

            r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[6])); /* 0x08A848 add.w d6, d1 */
            if ((uint16_t)r->d[3] == 0u) {              /* 0x08A84A dbra d3, $8a81c */
                r->d[3] = set_word(r->d[3], 0xFFFFu);
                break;
            }
            r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));
        }

        r->d[6] = (r->d[6] << 16) | (r->d[6] >> 16);    /* 0x08A84E swap d6 */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + r->d[6])); /* 0x08A850 add.w d6, d2 */
        r->d[6] = (r->d[6] << 16) | (r->d[6] >> 16);    /* 0x08A852 swap d6 */
        if ((uint16_t)r->d[4] == 0u) {                  /* 0x08A854 dbra d4, $8a814 */
            r->d[4] = set_word(r->d[4], 0xFFFFu);
            break;
        }
        r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));
    }

    r->a[7] += 4u;                                      /* 0x08A858 rts */
    return 0;
}

/* ROM 0x08A73E: unpack strides from (A0) into D6 and dispatch tile block draw to layer D0.w. */
static int sub_08A73E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t a0 = r->a[0];
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t d6;
    int rc;

    wr32(m, a6_frame, r->a[6]);                         /* 0x08A73E link.w a6, #$fffe */
    r->a[6] = a6_frame;
    r->a[7] = a6_frame - 2u;

    d6 = (uint32_t)(uint8_t)rd8(m, a0 + 1u);            /* 0x08A742..0x08A744 moveq #$0, d6 ; move.b $1(a0), d6 */
    d6 = set_word(d6, (uint16_t)(d6 + 1u));             /* 0x08A748 addq.w #$1, d6 */
    d6 = (d6 << 16) | (d6 >> 16);                       /* 0x08A74A swap d6 */
    d6 = (d6 & 0xFFFFFF00u) | (uint32_t)(uint8_t)rd8(m, a0); /* 0x08A74C move.b (a0), d6 */
    d6 = set_word(d6, (uint16_t)(d6 + 1u));             /* 0x08A74E addq.w #$1, d6 */
    d6 = (d6 << 16) | (d6 >> 16);                       /* 0x08A750 swap d6 */
    r->d[6] = d6;

    push_long(m, r, 0x0008A758u);                       /* 0x08A752 jsr ([$8a760, pc, d0.w * 4]) */
    switch (d0w) {
    case 0u:
        /* 0x08A770 (no capture reaches it yet, not counted) */
        if ((rc = Pb_08A770(m, r)) < 0) return rc;
        break;
    case 1u:
        /* 0x08A7BE (no capture reaches it yet, not counted) */
        if ((rc = Pb_08A7BE(m, r)) < 0) return rc;
        break;
    case 2u:
        if ((rc = sub_08A80C(m, r)) < 0) return rc;
        break;
    default:
        return -1;
    }

    r->a[7] = a6_frame;                                 /* 0x08A75A unlk a6 */
    r->a[6] = rd32(m, a6_frame);
    r->a[7] = sp + 4u;                                  /* 0x08A75C rts */
    return 0;
}

/* ROM 0x0A74A6: load name-entry celebration palette and tile block, clear tile/sprite layers and score temp words. */
static int sub_0A74A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp;
    int rc;

    if (rd16(m, 0x0041F76Cu) == 1u) {                   /* 0x0A74A6..0x0A74AE cmpi.w #$1, $41f76c.l ; bne.w $a74f4 */
        push_word(m, r, 0x0040u);                       /* 0x0A74B2 move.w #$40, -(a7) */
        push_word(m, r, 0x0024u);                       /* 0x0A74B6 move.w #$24, -(a7) */
        push_long(m, r, 0x000824F4u);                   /* 0x0A74BA move.l #$824f4, -(a7) */
        push_long(m, r, 0x000A74C6u);                   /* 0x0A74C0 jsr $2e0e.l */
        if ((rc = Pb_002E0E(m, r)) < 0) return rc;
        r->a[7] += 8u;                                  /* 0x0A74C6 lea.l $8(a7), a7 */

        save_sp = r->a[7] - 32u;                        /* 0x0A74CA movem.l d0-d6/a0, -(a7) */
        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, r->d[0]);
        wr32(m, save_sp + 4u, r->d[1]);
        wr32(m, save_sp + 8u, r->d[2]);
        wr32(m, save_sp + 12u, r->d[3]);
        wr32(m, save_sp + 16u, r->d[4]);
        wr32(m, save_sp + 20u, r->d[5]);
        wr32(m, save_sp + 24u, r->d[6]);
        wr32(m, save_sp + 28u, r->a[0]);

        r->a[0] = 0x00027B2Cu;                          /* 0x0A74CE movea.l #$27b2c, a0 */
        r->d[0] = set_word(r->d[0], 2u);                /* 0x0A74D4 move.w #$2, d0 */
        r->d[1] &= 0xFFFF0000u;                         /* 0x0A74D8 clr.w d1 */
        r->d[2] &= 0xFFFF0000u;                         /* 0x0A74DA clr.w d2 */
        r->d[3] = set_word(r->d[3], 0x000Au);           /* 0x0A74DC move.w #$a, d3 */
        r->d[4] = set_word(r->d[4], 0x0007u);           /* 0x0A74E0 move.w #$7, d4 */
        r->d[5] = set_word(r->d[5], 0x0024u);           /* 0x0A74E4 move.w #$24, d5 */
        push_long(m, r, 0x000A74EEu);                   /* 0x0A74E8 jsr $8a73e.l */
        if ((rc = sub_08A73E(m, r)) < 0) return rc;

        r->d[0] = rd32(m, save_sp + 0u);                /* 0x0A74EE movem.l (a7)+, d0-d6/a0 */
        r->d[1] = rd32(m, save_sp + 4u);
        r->d[2] = rd32(m, save_sp + 8u);
        r->d[3] = rd32(m, save_sp + 12u);
        r->d[4] = rd32(m, save_sp + 16u);
        r->d[5] = rd32(m, save_sp + 20u);
        r->d[6] = rd32(m, save_sp + 24u);
        r->a[0] = rd32(m, save_sp + 28u);
        r->a[7] = save_sp + 32u;
    } else {
        /* 0x0A74F4 (no capture reaches it yet, not counted) */
        push_word(m, r, 0x0040u);                       /* 0x0A74F4 move.w #$40, -(a7) */
        push_word(m, r, 0x0024u);                       /* 0x0A74F8 move.w #$24, -(a7) */
        push_long(m, r, 0x00082334u);                   /* 0x0A74FC move.l #$82334, -(a7) */
        push_long(m, r, 0x000A7508u);                   /* 0x0A7502 jsr $2e0e.l */
        if ((rc = Pb_002E0E(m, r)) < 0) return rc;
        r->a[7] += 8u;                                  /* 0x0A7508 lea.l $8(a7), a7 */

        save_sp = r->a[7] - 32u;                        /* 0x0A750C movem.l d0-d6/a0, -(a7) */
        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, r->d[0]);
        wr32(m, save_sp + 4u, r->d[1]);
        wr32(m, save_sp + 8u, r->d[2]);
        wr32(m, save_sp + 12u, r->d[3]);
        wr32(m, save_sp + 16u, r->d[4]);
        wr32(m, save_sp + 20u, r->d[5]);
        wr32(m, save_sp + 24u, r->d[6]);
        wr32(m, save_sp + 28u, r->a[0]);

        r->a[0] = 0x00027AF6u;                          /* 0x0A7510 movea.l #$27af6, a0 */
        r->d[0] = set_word(r->d[0], 2u);                /* 0x0A7516 move.w #$2, d0 */
        r->d[1] &= 0xFFFF0000u;                         /* 0x0A751A clr.w d1 */
        r->d[2] &= 0xFFFF0000u;                         /* 0x0A751C clr.w d2 */
        r->d[3] = set_word(r->d[3], 0x000Au);           /* 0x0A751E move.w #$a, d3 */
        r->d[4] = set_word(r->d[4], 0x0007u);           /* 0x0A7522 move.w #$7, d4 */
        r->d[5] = set_word(r->d[5], 0x0024u);           /* 0x0A7526 move.w #$24, d5 */
        push_long(m, r, 0x000A7530u);                   /* 0x0A752A jsr $8a73e.l */
        if ((rc = sub_08A73E(m, r)) < 0) return rc;

        r->d[0] = rd32(m, save_sp + 0u);                /* 0x0A7530 movem.l (a7)+, d0-d6/a0 */
        r->d[1] = rd32(m, save_sp + 4u);
        r->d[2] = rd32(m, save_sp + 8u);
        r->d[3] = rd32(m, save_sp + 12u);
        r->d[4] = rd32(m, save_sp + 16u);
        r->d[5] = rd32(m, save_sp + 20u);
        r->d[6] = rd32(m, save_sp + 24u);
        r->a[0] = rd32(m, save_sp + 28u);
        r->a[7] = save_sp + 32u;
    }

    push_long(m, r, 0x000A753Au);                       /* 0x0A7534 jsr $580c.l */
    if ((rc = Pb_00580C(m, r)) < 0) return rc;
    push_long(m, r, 0x000A7540u);                       /* 0x0A753A jsr $585c.l */
    if ((rc = Pb_00585C(m, r)) < 0) return rc;
    push_long(m, r, 0x000A7546u);                       /* 0x0A7540 jsr $5886.l */
    if ((rc = Pb_005886(m, r)) < 0) return rc;
    push_long(m, r, 0x000A754Cu);                       /* 0x0A7546 jsr $58da.l */
    if ((rc = Pb_0058DA(m, r)) < 0) return rc;

    wr16(m, 0x00407990u, 0u);                           /* 0x0A754C clr.w $407990.l */
    wr16(m, 0x00407998u, 0u);                           /* 0x0A7552 clr.w $407998.l */
    wr16(m, 0x004079A0u, 0u);                           /* 0x0A7558 clr.w $4079a0.l */
    wr16(m, 0x004079A8u, 0u);                           /* 0x0A755E clr.w $4079a8.l */
    wr16(m, 0x004079B0u, 0u);                           /* 0x0A7564 clr.w $4079b0.l */
    wr16(m, 0x004079B8u, 0u);                           /* 0x0A756A clr.w $4079b8.l */
    wr16(m, 0x004079C0u, 0u);                           /* 0x0A7570 clr.w $4079c0.l */
    wr16(m, 0x004079C8u, 0u);                           /* 0x0A7576 clr.w $4079c8.l */
    r->a[7] += 4u;                                      /* 0x0A757C rts */
    return 0;
}

/* ROM 0x0B6C58: compare player's 4-byte BCD score at A0+0x78 against ranking table A1; insert entry and return 1-based rank (1..5) or 0. */
static int sub_0B6C58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = a1;                                   /* 0x0B6C58 movea.l a1, a2 */
    uint32_t a0 = (rd8(m, 0x0041F85Eu) == 1u) ? 0x00413410u : 0x00413510u; /* 0x0B6C5A..0x0B6C6A */
    uint16_t d0w = 0u;                                  /* 0x0B6C70 clr.w d0 */
    uint8_t d1b = (uint8_t)r->d[1];
    uint16_t d1w = (uint16_t)r->d[1];
    int found = 0;

    for (;;) {                                          /* 0x0B6C72..0x0B6CB2 */
        d1b = rd8(m, a0 + 0x78u);                       /* 0x0B6C72 move.b $78(a0), d1 */
        uint8_t cur = rd8(m, a1 + 0u);
        if (d1b > cur) { found = 1; break; }            /* 0x0B6C76..0x0B6C7C */
        if (d1b == cur) {
            d1b = rd8(m, a0 + 0x79u);                   /* 0x0B6C7E move.b $79(a0), d1 */
            cur = rd8(m, a1 + 1u);
            if (d1b > cur) { found = 1; break; }        /* 0x0B6C82..0x0B6C8A */
            if (d1b == cur) {
                d1b = rd8(m, a0 + 0x7Au);               /* 0x0B6C8C move.b $7a(a0), d1 */
                cur = rd8(m, a1 + 2u);
                if (d1b > cur) { found = 1; break; }    /* 0x0B6C90..0x0B6C98 */
                if (d1b == cur) {
                    d1b = rd8(m, a0 + 0x7Bu);           /* 0x0B6C9A move.b $7b(a0), d1 */
                    cur = rd8(m, a1 + 3u);
                    if (d1b >= cur) { found = 1; break; } /* 0x0B6C9E..0x0B6CA2 */
                }
            }
        }
        a1 += 0x10u;                                    /* 0x0B6CA4 adda.l #$10, a1 */
        d0w = (uint16_t)(d0w + 1u);                     /* 0x0B6CAA addi.w #$1, d0 */
        if (d0w >= 5u) {                                /* 0x0B6CAE..0x0B6CB2 cmpi.w #$5, d0 ; bcs.b $b6c72 */
            break;
        }
    }

    if (!found) {
        /* 0x0B6CB4 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0u);                /* 0x0B6CB4 clr.w d0 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2;
        r->a[7] += 4u;                                  /* 0x0B6CB6 rts */
        return 0;
    }

    d1w = (d1w & 0xFF00u) | d1b;
    if (d0w != 4u) {                                    /* 0x0B6CB8..0x0B6CBC cmpi.w #$4, d0 ; beq.b $b6cf8 */
        /* 0x0B6CBE (no capture reaches it yet, not counted) */
        uint32_t a3 = a2 + 0x40u;                       /* 0x0B6CC0..0x0B6CC8 */
        a2 += 0x30u;                                    /* 0x0B6CC2 adda.l #$30, a2 */
        d1w = d0w;                                      /* 0x0B6CBE move.w d0, d1 */
        do {                                            /* 0x0B6CCE..0x0B6CF6 */
            wr32(m, a3 + 0u, rd32(m, a2 + 0u));
            wr32(m, a3 + 4u, rd32(m, a2 + 4u));
            wr32(m, a3 + 8u, rd32(m, a2 + 8u));
            wr32(m, a3 + 12u, rd32(m, a2 + 12u));
            a2 -= 0x10u;                                /* 0x0B6CE2 suba.l #$10, a2 */
            a3 -= 0x10u;                                /* 0x0B6CE8 suba.l #$10, a3 */
            d1w = (uint16_t)(d1w + 1u);                 /* 0x0B6CEE addi.w #$1, d1 */
        } while (d1w < 5u);                             /* 0x0B6CF2..0x0B6CF6 cmpi.w #$5, d1 ; bcs.b $b6cce */
        r->a[3] = a3;
    }

    wr32(m, a1 + 0u, rd32(m, a0 + 0x78u));              /* 0x0B6CF8 move.l $78(a0), (a1) */
    if (rd16(m, 0x0041F76Cu) != 1u) {                   /* 0x0B6CFC..0x0B6D04 cmpi.w #$1, $41f76c.l ; beq.b $b6d1c */
        /* 0x0B6D06 (no capture reaches it yet, not counted) */
        d1w = (uint16_t)(rd16(m, 0x0041F776u) + 1u);    /* 0x0B6D06..0x0B6D0C */
        if (d1w >= 0x000Bu) {                           /* 0x0B6D10..0x0B6D14 */
            d1w = (d1w & 0xFF00u) | 0x000Bu;            /* 0x0B6D16 move.b #$b, d1 */
        }
    } else {
        d1w = (uint16_t)(rd16(m, 0x0041F776u) + 1u);    /* 0x0B6D1C..0x0B6D22 */
        if (d1w >= 0x001Fu) {                           /* 0x0B6D26..0x0B6D2A */
            d1w = (d1w & 0xFF00u) | 0x001Fu;            /* 0x0B6D2C move.b #$1f, d1 */
        }
    }

    wr8(m, a1 + 4u, (uint8_t)d1w);                      /* 0x0B6D30 move.b d1, $4(a1) */
    wr8(m, a1 + 5u, 0x41u);                             /* 0x0B6D34 move.b #$41, $5(a1) */
    wr8(m, a1 + 6u, 0x41u);                             /* 0x0B6D3A move.b #$41, $6(a1) */
    wr8(m, a1 + 7u, 0x41u);                             /* 0x0B6D40 move.b #$41, $7(a1) */
    wr8(m, a1 + 8u, rd8(m, a0 + 0x3Fu));                /* 0x0B6D46 move.b $3f(a0), $8(a1) */
    wr8(m, a1 + 9u, 0u);                                /* 0x0B6D4C clr.b $9(a1) */
    wr8(m, a1 + 10u, 0u);                               /* 0x0B6D50 clr.b $a(a1) */
    wr8(m, a1 + 11u, 0u);                               /* 0x0B6D54 clr.b $b(a1) */
    wr8(m, a1 + 12u, 0u);                               /* 0x0B6D58 clr.b $c(a1) */
    wr8(m, a1 + 13u, 0u);                               /* 0x0B6D5C clr.b $d(a1) */
    wr8(m, a1 + 14u, 0u);                               /* 0x0B6D60 clr.b $e(a1) */
    wr8(m, a1 + 15u, 0u);                               /* 0x0B6D64 clr.b $f(a1) */
    d0w = (uint16_t)(d0w + 1u);                         /* 0x0B6D68 addi.w #$1, d0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                                      /* 0x0B6D6C rts */
    return 0;
}

/* ROM 0x0B6658: draw ranking table headers, 5 rank entries, stages, characters, scores and initials. */
static int sub_0B6658(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t a2)
{
    uint16_t d0w = 0u;
    uint16_t d1w, d2w, d3w;
    uint32_t a1;
    int rc;

    do {                                                /* 0x0B665A..0x0B669C */
        uint32_t save_sp = r->a[7] - 8u;
        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, (r->d[0] & 0xFFFF0000u) | d0w);
        wr32(m, save_sp + 4u, a2);

        a1 = rd32(m, a2 + (uint32_t)d0w * 4u);
        d1w = rd16(m, a1 + 0u);
        d2w = (uint16_t)(rd16(m, a1 + 2u) + rd16(m, 0x0041F816u));
        uint8_t typ = rd8(m, a1 + 4u);
        a1 += 5u;

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | typ;
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2;
        if (typ == 0u) {
            push_long(m, r, 0x000B6688u);
            if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;
        } else if (typ == 1u) {
            push_long(m, r, 0x000B6690u);
            if ((rc = Pb_0A9D4E(m, r)) < 0) return rc;
        } else {
            push_long(m, r, 0x000B6680u);
            if ((rc = Pb_0A9DAA(m, r)) < 0) return rc;
        }

        d0w = (uint16_t)(rd32(m, save_sp + 0u) + 1u);
        a2 = rd32(m, save_sp + 4u);
        r->a[7] = save_sp + 8u;
    } while (d0w < 0x16u);

    a2 = 0x000B6C08u;                                   /* 0x0B669E */
    d0w = 4u;                                           /* 0x0B66A4 */
    r->d[0] = set_word(r->d[0], d0w);
    wr8(m, 0x0041F871u, 1u);                            /* 0x0B66A8 */

    do {                                                /* 0x0B66B0..0x0B6A5C */
        push_long(m, r, r->d[0]);
        uint8_t stg = rd8(m, a0 + 4u);
        uint16_t mode = rd16(m, 0x0041F76Cu);
        uint8_t all_thresh = (mode == 1u) ? 0x1Fu : 0x0Bu;

        if (stg >= all_thresh) {                        /* 0x0B66B8..0x0B66D2 */
            d1w = (uint16_t)(rd16(m, a2 + 0u) - 0x10u);
            d2w = (uint16_t)(rd16(m, a2 + 2u) + rd16(m, 0x0041F816u));
            if ((rc = draw_spr_2a70(m, r, 0x00015402u, 0x0130u, d1w, d2w, 0x000B6704u)) < 0) return rc;
            d1w = (uint16_t)(d1w + 0x10u);
            if ((rc = draw_spr_2a70(m, r, 0x00015470u, 0x0130u, d1w, d2w, 0x000B672Au)) < 0) return rc;
            d1w = (uint16_t)(d1w + 0x10u);
            if ((rc = draw_spr_2a70(m, r, 0x00015470u, 0x0130u, d1w, d2w, 0x000B6750u)) < 0) return rc;
            a1 = 0x00015470u;
        } else {                                        /* 0x0B67B8..0x0B6840 */
            d3w = 0u;
            while (stg >= 0x0Au) {
                stg = (uint8_t)(stg - 0x0Au);
                d3w = (uint16_t)(d3w + 1u);
            }
            d1w = rd16(m, a2 + 0u);
            d2w = (uint16_t)(rd16(m, a2 + 2u) + rd16(m, 0x0041F816u));
            if (d3w != 0u) {
                uint32_t sv = r->a[7] - 12u;
                r->a[7] = sv;
                wr32(m, sv + 0u, (r->d[0] & 0xFFFFFF00u) | stg);
                wr32(m, sv + 4u, set_word(r->d[1], d1w));
                wr32(m, sv + 8u, set_word(r->d[2], d2w));
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(d3w + 0x30u);
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;
                push_long(m, r, 0x000B67EEu);
                if ((rc = Pb_0A9326(m, r)) < 0) return rc;
                r->d[0] = rd32(m, sv + 0u);
                r->d[1] = rd32(m, sv + 4u);
                r->d[2] = rd32(m, sv + 8u);
                r->a[7] = sv + 12u;
                if ((rc = draw_spr_2a70(m, r, r->a[1], 0x0130u, d1w, d2w, 0x000B680Au)) < 0) return rc;
            }
            d1w = (uint16_t)(d1w + 0x10u);
            {
                uint32_t sv = r->a[7] - 12u;
                r->a[7] = sv;
                wr32(m, sv + 0u, (r->d[0] & 0xFFFFFF00u) | stg);
                wr32(m, sv + 4u, set_word(r->d[1], d1w));
                wr32(m, sv + 8u, set_word(r->d[2], d2w));
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(stg + 0x30u);
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;
                push_long(m, r, 0x000B6824u);
                if ((rc = Pb_0A9326(m, r)) < 0) return rc;
                r->d[0] = rd32(m, sv + 0u);
                r->d[1] = rd32(m, sv + 4u);
                r->d[2] = rd32(m, sv + 8u);
                r->a[7] = sv + 12u;
                if ((rc = draw_spr_2a70(m, r, r->a[1], 0x0130u, d1w, d2w, 0x000B6840u)) < 0) return rc;
            }
            a1 = r->a[1];
        }

        {                                               /* 0x0B6844..0x0B68B8 character portrait */
            uint16_t ch_idx = rd8(m, a0 + 8u);
            d2w = rd16(m, 0x000B6A82u + (uint32_t)ch_idx * 2u);
            a1 = rd32(m, 0x000B6A62u + (uint32_t)ch_idx * 4u);
            d0w = rd16(m, a2 + 4u);
            d1w = rd16(m, a2 + 6u);
            r->d[0] = (uint32_t)d0w;                    /* 0x0B684A moveq #$0, d0 .. 0x0B685E move.w $4(a2), d0 */
            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = set_word(r->d[2], d2w);
            uint32_t sv = r->a[7] - 12u;
            r->a[7] = sv;
            wr32(m, sv + 0u, r->d[0]);
            wr32(m, sv + 4u, r->d[1]);
            wr32(m, sv + 8u, r->d[2]);
            r->d[0] = set_word(r->d[0], (uint16_t)(d0w - 8u));
            r->d[1] = set_word(r->d[1], (uint16_t)(d1w - 8u + rd16(m, 0x0041F816u)));
            if ((rc = draw_spr_2a70(m, r, 0x0001F06Au, 0x0166u,
                          (uint16_t)r->d[0], (uint16_t)r->d[1],
                          0x000B6894u)) < 0) return rc;
            r->d[0] = rd32(m, sv + 0u);
            r->d[1] = rd32(m, sv + 4u);
            r->d[2] = rd32(m, sv + 8u);
            r->a[7] = sv + 12u;
            d0w = (uint16_t)r->d[0];
            d1w = (uint16_t)(r->d[1] + rd16(m, 0x0041F816u));
            d2w = (uint16_t)r->d[2];
            r->d[1] = set_word(r->d[1], d1w);
            if ((rc = draw_spr_2a70(m, r, a1, d2w, d0w, d1w, 0x000B68B8u)) < 0) return rc;
        }

        push_long(m, r, a2);                            /* 0x0B68BC..0x0B68D6 score */
        d0w = rd16(m, a2 + 8u);
        d1w = (uint16_t)(rd16(m, a2 + 10u) + rd16(m, 0x0041F816u));
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a0;
        push_long(m, r, 0x000B68D6u);
        if ((rc = sub_0AB2CA(m, r)) < 0) return rc;
        a2 = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->a[2] = a2;

        d1w = rd16(m, a2 + 0x0Cu);                      /* 0x0B68DA..0x0B6A44 initials */
        d2w = (uint16_t)(rd16(m, a2 + 0x0Eu) + rd16(m, 0x0041F816u));
        d3w = 0u;
        if (!(rd16(m, 0x0041F772u) == 0x0Bu && rd16(m, 0x0041F774u) == 1u &&
              rd8(m, 0x0041F871u) == rd8(m, 0x0041F870u))) {
            if (rd8(m, a0 + 5u) == 0x4Eu && rd8(m, a0 + 6u) == 0x41u &&
                rd8(m, a0 + 7u) == 0x4Bu) {
                d3w = 1u;
            }
        }
        for (uint32_t i = 0u; i < 3u; i++) {
            uint8_t ch = rd8(m, a0 + 5u + i);
            if (ch != 0u && ch != 0x20u) {
                uint32_t sv = r->a[7] - 16u;
                uint16_t pal = (d3w != 0u) ? 0x012Eu : 0x0130u;
                r->a[7] = sv;
                wr32(m, sv + 0u, (r->d[0] & 0xFFFFFF00u) | ch);
                wr32(m, sv + 4u, set_word(r->d[1], d1w));
                wr32(m, sv + 8u, set_word(r->d[2], d2w));
                wr32(m, sv + 12u, set_word(r->d[3], d3w));
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;
                r->d[2] = set_word(r->d[2], d2w);
                r->d[3] = set_word(r->d[3], d3w);
                push_long(m, r, 0x000B6942u + i * 0x60u);
                if ((rc = Pb_0A9326(m, r)) < 0) return rc;
                r->d[0] = rd32(m, sv + 0u);
                r->d[1] = rd32(m, sv + 4u);
                r->d[2] = rd32(m, sv + 8u);
                r->d[3] = rd32(m, sv + 12u);
                r->a[7] = sv + 16u;
                if ((rc = draw_spr_2a70(m, r, r->a[1], pal, d1w, d2w,
                              ((d3w != 0u) ? 0x000B6980u : 0x000B6962u) + i * 0x60u)) < 0) return rc;
            }
            if (i < 2u) {
                d1w = (uint16_t)(d1w + 0x10u);
            }
        }

        r->d[0] = rd32(m, r->a[7]);                     /* 0x0B6A44..0x0B6A5C */
        d0w = (uint16_t)(r->d[0] - 1u);
        r->d[0] = set_word(r->d[0], d0w);
        r->a[7] += 4u;
        wr8(m, 0x0041F871u, (uint8_t)(rd8(m, 0x0041F871u) + 1u));
        a0 += 0x10u;
        a2 += 0x10u;
    } while (d0w != 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[0] = a0;
    r->a[2] = a2;
    r->a[7] += 4u;                                      /* 0x0B6A60 rts */
    return 0;
}

/* partial 0x0B662E: draw 1P ranking table. */
static int sub_0B662E(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, 0x0041F76Cu, 1u);                           /* 0x0B662E move.w #$1, $41f76c.l */
    return sub_0B6658(m, r, 0x0041EFF0u, 0x000B6A92u);  /* 0x0B6636..0x0B6642 */
}

/* 0x0B6644 (no capture reaches it yet, not counted): draw VS CPU ranking table. */
static int sub_0B6644(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, 0x0041F76Cu, 3u);                           /* 0x0B6644 move.w #$3, $41f76c.l */
    return sub_0B6658(m, r, 0x0041F040u, 0x000B6AEAu);  /* 0x0B664C..0x0B6652 */
}

int Pb_0B652C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    wr16(m, 0x0041F816u, 0u);                           /* 0x0B652C clr.w $41f816.l */
    wr16(m, 0x0041F7F2u, 0x00B9u);                      /* 0x0B6532 move.w #$b9, $41f7f2.l */
    wr8(m, 0x0041F86Eu, 1u);                            /* 0x0B653A move.b #$1, $41f86e.l */
    wr8(m, 0x0041F870u, 0u);                            /* 0x0B6542 clr.b $41f870.l */
    wr8(m, 0x0041F86Fu, 0u);                            /* 0x0B6548 clr.b $41f86f.l */
    wr16(m, 0x0041F7FCu, 0u);                           /* 0x0B654E clr.w $41f7fc.l */

    r->a[1] = (rd16(m, 0x0041F76Cu) == 1u) ? 0x0041EFF0u : 0x0041F040u; /* 0x0B6554..0x0B6564 */
    push_long(m, r, 0x000B656Eu);                       /* 0x0B656A bsr.w $b6c58 */
    if ((rc = sub_0B6C58(m, r)) < 0) return rc;

    if ((uint16_t)r->d[0] == 0u) {                      /* 0x0B656E..0x0B6570 tst.w d0 ; beq.w $b6622 */
        /* 0x0B6622 (no capture reaches it yet, not counted) */
        wr16(m, 0x0041F7FCu, 0u);                       /* 0x0B6622 clr.w $41f7fc.l */
        r->d[0] = set_word(r->d[0], 1u);                /* 0x0B6628 move.w #$1, d0 */
        r->a[7] += 4u;                                  /* 0x0B662C rts */
        return 0;
    }

    wr8(m, 0x0041F870u, (uint8_t)r->d[0]);              /* 0x0B6574 move.b d0, $41f870.l */
    push_long(m, r, 0x000B6580u);                       /* 0x0B657A jsr $a74a6.l */
    if ((rc = sub_0A74A6(m, r)) < 0) return rc;
    wr16(m, 0x00407B92u, 1u);                           /* 0x0B6580 move.w #$1, $407b92.l */

    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0B6588..0x0B65E6 */

    r->d[0] &= 0xFFFF0000u;                             /* 0x0B65EE clr.w d0 */
    push_long(m, r, r->d[0]);                           /* 0x0B65F0 movem.l d0, -(a7) */
    if (rd16(m, 0x0041F76Cu) == 1u) {                   /* 0x0B65F4..0x0B65FC */
        push_long(m, r, 0x000B6608u);                   /* 0x0B6604 bsr.w $b662e */
        if ((rc = sub_0B662E(m, r)) < 0) return rc;
    } else {
        push_long(m, r, 0x000B6602u);                   /* 0x0B65FE bsr.w $b6644 */
        if ((rc = sub_0B6644(m, r)) < 0) return rc;
    }
    r->d[0] = rd32(m, r->a[7]);                         /* 0x0B6608 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0B660C rts */
    return 0;
}
