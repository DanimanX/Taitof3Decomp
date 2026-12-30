/* ROM 0x08CDC4: look up background tilemap layout list from A0, apply
 * setup opcodes via 0x08CF74, draw RLE layers 0..3 (0x08CE4C..0x08CF2A),
 * and enable layers remaining in bitmask D3 via Pb_00585C..Pb_0058DA. */
#include "pb_auto.h"

/* ROM 0x08D03E: initialize scrolling column-strip state at A5+0x2F72..0x2F86. */
static int sub_08D03E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 + 0x2F72u, r->d[0]);                 /* 0x08D03E */
    wr32(m, a5 + 0x2F7Eu, r->d[1]);                 /* 0x08D042 */
    wr16(m, a5 + 0x2F86u, (uint16_t)r->d[2]);       /* 0x08D046 */
    wr32(m, a5 + 0x2F76u, 0u);                      /* 0x08D04A */
    wr32(m, a5 + 0x2F7Au, 0u);                      /* 0x08D04E */
    wr16(m, a5 + 0x2F82u, 0u);                      /* 0x08D052 */
    wr16(m, a5 + 0x2F84u, 0x0014u);                 /* 0x08D056 */
    r->a[7] += 4u;                                  /* 0x08D05C rts */
    return 0;
}

/* 0x08D182 (no capture reaches it yet, not counted) */
static int sub_08D182(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x2F96u, (uint16_t)r->d[0]);       /* 0x08D182 */
    wr16(m, a5 + 0x2F88u, (uint16_t)r->d[1]);       /* 0x08D186 */
    wr32(m, a5 + 0x2F8Au, r->d[2]);                 /* 0x08D18A */
    wr32(m, a5 + 0x2F92u, r->d[3]);                 /* 0x08D18E */
    wr32(m, a5 + 0x2F8Eu, 0u);                      /* 0x08D192 */
    r->a[7] += 4u;                                  /* 0x08D196 rts */
    return 0;
}

/* ROM 0x08CF9C: set two word variables via pointer pair table 0x08CFB8[idx]. */
static int sub_08CF9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint16_t idx;
    uint32_t ptr1, ptr2;

    r->a[7] = save_sp;                              /* 0x08CF9C movem.l a1-a2,-(a7) */
    wr32(m, save_sp + 0u, r->a[1]);
    wr32(m, save_sp + 4u, r->a[2]);

    idx = rd16(m, r->a[0]);                         /* 0x08CFA0 */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], idx);

    ptr2 = rd32(m, 0x08CFB8u + 4u + (uint32_t)((int32_t)(int16_t)idx * 8));
    ptr1 = rd32(m, 0x08CFB8u + (uint32_t)((int32_t)(int16_t)idx * 8));

    wr16(m, ptr1, rd16(m, r->a[0]));                /* 0x08CFAE */
    r->a[0] += 2u;
    wr16(m, ptr2, rd16(m, r->a[0]));                /* 0x08CFB0 */
    r->a[0] += 2u;

    r->a[1] = rd32(m, save_sp + 0u);                /* 0x08CFB2 */
    r->a[2] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;                              /* 0x08CFB6 rts */
    return 0;
}

/* ROM 0x08CFD8: configure scrolling column-strip animation via 0x08D03E and set A5+0x2F99. */
static int sub_08CFD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint16_t idx, d2_w;
    uint32_t d0, d1;

    r->a[7] = save_sp;                              /* 0x08CFD8 movem.l d0-d2,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);

    idx = rd16(m, r->a[0]);                         /* 0x08CFDC */
    r->a[0] += 2u;
    d1 = rd32(m, 0x08CFF8u + (uint32_t)((int32_t)(int16_t)idx * 4));
    d2_w = rd16(m, r->a[0]);                        /* 0x08CFE6 */
    r->a[0] += 2u;
    d0 = rd32(m, r->a[0]);                          /* 0x08CFE8 */
    r->a[0] += 4u;

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2_w);
    push_long(m, r, 0x08CFEEu);                     /* 0x08CFEA */
    sub_08D03E(m, r);
    wr8(m, a5 + 0x2F99u, 0xFFu);                    /* 0x08CFEE */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08CFF2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x08CFF6 rts */
    return 0;
}

/* 0x08D000 (no capture reaches it yet, not counted) */
static int sub_08D000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint16_t d0_w, d1_w;
    uint32_t d2, d3;

    r->a[7] = save_sp;                              /* 0x08D000 movem.l d0-d3,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);

    d0_w = rd16(m, r->a[0]);                        /* 0x08D004 */
    r->a[0] += 2u;
    d1_w = rd16(m, r->a[0]);                        /* 0x08D006 */
    r->a[0] += 2u;
    d2 = rd32(m, r->a[0]);                          /* 0x08D008 */
    r->a[0] += 4u;
    d3 = rd32(m, r->a[0]);                          /* 0x08D00A */
    r->a[0] += 4u;

    r->d[0] = set_word(r->d[0], d0_w);
    r->d[1] = set_word(r->d[1], d1_w);
    r->d[2] = d2;
    r->d[3] = d3;
    push_long(m, r, 0x08D010u);                     /* 0x08D00C */
    sub_08D182(m, r);
    wr8(m, a5 + 0x2F9Au, 0xFFu);                    /* 0x08D010 */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08D014 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[7] = sp + 4u;                              /* 0x08D018 rts */
    return 0;
}

/* ROM 0x08CF74: clear A5+0x2F99/0x2F9A and process negative setup opcodes. */
static int sub_08CF74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x2F99u, 0x00u);                    /* 0x08CF74 */
    wr8(m, a5 + 0x2F9Au, 0x00u);                    /* 0x08CF78 */

    while ((int16_t)rd16(m, r->a[0]) < 0) {         /* 0x08CF7C..0x08CF7E */
        uint16_t op;
        uint32_t target;

        r->a[0] += 2u;                              /* 0x08CF80 */
        op = rd16(m, r->a[0]);                      /* 0x08CF82 */
        r->a[0] += 2u;
        r->d[0] = set_word(r->d[0], op);

        target = rd32(m, 0x08CF90u + (uint32_t)((int32_t)(int16_t)op * 4));
        push_long(m, r, 0x08CF8Au);
        switch (target) {
        case 0x0008CF9Cu:
            sub_08CF9C(m, r);
            break;
        case 0x0008CFD8u:
            sub_08CFD8(m, r);
            break;
        case 0x0008D000u:
            sub_08D000(m, r);
            break;
        default:
            return -1;
        }
    }

    r->a[7] += 4u;                                  /* 0x08CF8E rts */
    return 0;
}

/* Shared helper for 0x08CE4C / 0x08CE96 / 0x08CEE0 / 0x08CF2A. */
static int sub_draw_layer(const f3mem_t *m, f3regs_t *r, uint32_t base, uint8_t bit, uint32_t ret_addr)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint16_t col = rd16(m, a0 + 6u);
    uint16_t row = rd16(m, a0 + 8u);
    uint16_t attr = (uint16_t)((rd16(m, a0 + 0xCu) | rd16(m, a0 + 0xAu)) ^ (uint16_t)r->d[4]);
    uint32_t d0 = set_word(r->d[0], col);
    uint32_t d1 = set_word(r->d[1], row);
    uint32_t d2 = set_word(r->d[2], attr);
    uint32_t dst;

    r->a[7] = sp - 8u;                              /* movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);

    push_word(m, r, rd16(m, a0 + 0x12u));
    push_word(m, r, rd16(m, a0 + 0x10u));
    push_word(m, r, rd16(m, a0 + 0x0Eu));
    push_word(m, r, attr);

    dst = base + (uint32_t)(int32_t)(int16_t)(((int16_t)col << 2) + ((int16_t)row << 7));
    push_long(m, r, dst);
    push_long(m, r, rd32(m, a0));

    r->d[0] = dst;
    r->d[1] = set_word(d1, (uint16_t)(row << 7));
    r->d[2] = d2;
    push_long(m, r, ret_addr);                      /* jsr $53a0.l */
    if (Pb_0053A0(m, r) < 0) {
        return -1;
    }

    r->a[7] += 16u;                                 /* lea.l $10(a7),a7 */
    r->d[0] = rd32(m, r->a[7] + 0u);                /* movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[3] &= ~(1u << bit);                        /* bclr.b #bit,d3 */
    r->a[7] = sp + 4u;                              /* rts */
    return 0;
}

int Pb_08CDC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t d0 = r->d[0], d1 = r->d[1], d3;
    uint32_t a0 = r->a[0];

    r->a[7] = save_sp;                              /* 0x08CDC4 movem.l d0-d4/a0,-(a7) */
    wr32(m, save_sp + 0u, d0);
    wr32(m, save_sp + 4u, d1);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, a0);

    push_long(m, r, r->d[3]);                       /* 0x08CDC8 movem.l d3,-(a7) */
    d3 = (rd8(m, a5 + 0x2FD0u) != 0u) ? 4u : 0u;    /* 0x08CDCC..0x08CDD4 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d3); /* 0x08CDD6 */
    d3 = rd16(m, a5 + 0x305Cu);                     /* 0x08CDDA */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d3 * 4)); /* 0x08CDDE */
    r->d[3] = rd32(m, r->a[7]);                     /* 0x08CDE2 movem.l (a7)+,d3 */
    r->a[7] += 4u;

    if (rd8(m, a5 + 0x2FE4u) != 0u) {               /* 0x08CDE6..0x08CDEA */
        d0 = 0xFFFFFFFFu;                           /* 0x08CDEC */
        d1 = 3u;                                    /* 0x08CDEE */
    }
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 4)); /* 0x08CDF0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x08CDF4 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, 0x08CDFCu);                     /* 0x08CDF8 bsr.w $8cf74 */
    if (sub_08CF74(m, r) < 0) {
        return -1;
    }

    while (rd32(m, r->a[0]) != 0u) {                /* 0x08CDFC..0x08CDFE tst.l (a0) ; beq.b $8ce12 */
        uint16_t layer = rd16(m, r->a[0] + 4u);     /* 0x08CE00 move.w $4(a0),d0 */
        uint32_t target = rd32(m, 0x08CE2Cu + (uint32_t)((int32_t)(int16_t)layer * 4)); /* 0x08CE04 */
        r->d[0] = set_word(r->d[0], layer);
        push_long(m, r, 0x08CE0Au);
        switch (target) {
        case 0x0008CE4Cu:
            if (sub_draw_layer(m, r, 0x00610000u, 0u, 0x08CE88u) < 0) {
                return -1;
            }
            break;
        case 0x0008CE96u:
            /* 0x08CE96 (no capture reaches it yet, not counted) */
            if (sub_draw_layer(m, r, 0x00611000u, 1u, 0x08CED2u) < 0) {
                return -1;
            }
            break;
        case 0x0008CEE0u:
            if (sub_draw_layer(m, r, 0x00612000u, 2u, 0x08CF1Cu) < 0) {
                return -1;
            }
            break;
        case 0x0008CF2Au:
            if (sub_draw_layer(m, r, 0x00613000u, 3u, 0x08CF66u) < 0) {
                return -1;
            }
            break;
        default:
            return -1;
        }
        r->a[0] += 0x14u;                           /* 0x08CE0C lea.l $14(a0),a0 */
    }

    r->a[0] = 0x0008CE3Cu;                          /* 0x08CE12 lea.l $8ce3c.l,a0 */
    r->d[0] = 3u;                                   /* 0x08CE18 moveq #$3,d0 */
    for (;;) {                                      /* 0x08CE1A..0x08CE22 */
        uint16_t bit = (uint16_t)r->d[0];
        if ((r->d[3] & (1u << (bit & 31u))) != 0u) { /* 0x08CE1A btst.l d0,d3 */
            uint32_t fn = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)bit * 4));
            push_long(m, r, 0x08CE22u);             /* 0x08CE1E jsr ([a0,d0.w*4]) */
            switch (fn) {
            case 0x0000585Cu:
                if (Pb_00585C(m, r) < 0) { return -1; }
                break;
            case 0x00005886u:
                if (Pb_005886(m, r) < 0) { return -1; }
                break;
            case 0x000058B0u:
                if (Pb_0058B0(m, r) < 0) { return -1; }
                break;
            case 0x000058DAu:
                if (Pb_0058DA(m, r) < 0) { return -1; }
                break;
            default:
                return -1;
            }
        }
        bit = (uint16_t)(bit - 1u);
        r->d[0] = set_word(r->d[0], bit);
        if (bit == 0xFFFFu) {                       /* 0x08CE22 dbra d0,$8ce1a */
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08CE26 movem.l (a7)+,d0-d4/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x08CE2A rts */
    return 0;
}
