/* ROM 0x091E58: convert 8-digit BCD score at (A3) to decimal string, draw "YOUR SCORE IS <score> PTS." and character portrait sprite. */
#include "pb_auto.h"

/* Helper 0931D4 (not counted): draw NUL-terminated string A0 at (D0.w, D1.w) pal D2.w using glyph sprite table 0x0930D4 via Pb_002A70. */
static int sub_0931D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 28u;
    uint32_t a0 = r->a[0];
    uint32_t a1 = 0x000930D4u;
    uint32_t d0 = r->d[0];
    uint32_t d3 = r->d[3] & 0xFFFF0000u;
    uint32_t d4 = r->d[4];

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, d0);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, d4);
    wr32(m, save_sp + 20u, a0);
    wr32(m, save_sp + 24u, r->a[1]);

    for (;;) {
        uint8_t ch = rd8(m, a0++);
        uint8_t idx8;
        uint16_t idx;

        d3 = (d3 & 0xFFFFFF00u) | ch;
        if (ch == 0u) {
            break;
        }
        idx8 = (uint8_t)(ch - 0x20u);
        idx = (uint16_t)((uint16_t)((d3 & 0xFF00u) | idx8) << 2);
        d3 = set_word(d3, idx);
        d4 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)idx);
        if (d4 != 0u) {
            push_word(m, r, 0u);
            push_word(m, r, (uint16_t)r->d[2]);
            push_word(m, r, (uint16_t)r->d[1]);
            push_word(m, r, (uint16_t)d0);
            push_word(m, r, 0u);
            push_long(m, r, d4);
            r->d[0] = d0;
            r->d[3] = d3;
            r->d[4] = d4;
            r->a[0] = a0;
            r->a[1] = a1;
            push_long(m, r, 0x00093206u);
            if (Pb_002A70(m, r) < 0) {
                return -1;
            }
            r->a[7] += 14u;
        }
        d0 = set_word(d0, (uint16_t)(d0 + 8u));
    }

    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[7] = sp + 4u;
    return 0;
}

static int draw_text_0931d4(const f3mem_t *m, f3regs_t *r, uint16_t x, uint16_t y,
                            uint16_t pal, uint32_t str_addr, uint32_t ret_pc)
{
    uint32_t save_sp = r->a[7] - 16u;
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);

    push_word(m, r, x);
    push_word(m, r, y);
    push_word(m, r, pal);
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[0] = str_addr;
    push_long(m, r, ret_pc);
    rc = sub_0931D4(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[7] = save_sp + 16u;
    return 0;
}

int Pb_091E58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = 0u;                                   /* 0x091E58 moveq #$0, d0 */
    uint32_t d2 = 0u;                                   /* 0x091E5A moveq #$0, d2 */
    uint32_t d3 = rd32(m, r->a[3]);                     /* 0x091E5C move.l (a3), d3 */
    uint32_t d1 = r->d[1];
    int rc;

    do {
        d1 = (d3 >> (28u - (uint16_t)d2)) & 0x0Fu;      /* 0x091E5E bfextu d3{d2:4}, d1 */
        d0 += d1;                                       /* 0x091E62 add.l d1, d0 */
        d0 *= 10u;                                      /* 0x091E64 mulu.l #$a, d0 */
        d2 = set_word(d2, (uint16_t)(d2 + 4u));         /* 0x091E6C addq.w #$4, d2 */
    } while ((int16_t)(uint16_t)d2 < 0x0020);           /* 0x091E6E..0x091E72 cmpi.w #$20, d2 ; blt.b $91e5e */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;

    push_word(m, r, 0x0009u);                           /* 0x091E74 move.w #$9, -(a7) */
    push_word(m, r, 0x0020u);                           /* 0x091E78 move.w #$20, -(a7) */
    push_long(m, r, 0x0040AF9Eu);                       /* 0x091E7C move.l #$40af9e, -(a7) */
    push_long(m, r, d0);                                /* 0x091E82 move.l d0, -(a7) */
    push_long(m, r, 0x00091E8Au);                       /* 0x091E84 jsr $57c6.l */
    if ((rc = Pb_0057C6(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 12u;                                     /* 0x091E8A lea.l $c(a7), a7 */

    if ((rc = draw_text_0931d4(m, r, 0x007Cu, 0x0038u, 0x01A8u, 0x0040AF9Eu, 0x00091EAEu)) < 0) { /* 0x091E8E..0x091EAE */
        return rc;
    }
    if ((rc = draw_text_0931d4(m, r, 0x00CCu, 0x0038u, 0x01A8u, 0x00091F2Cu, 0x00091ED2u)) < 0) { /* 0x091EB2..0x091ED2 */
        return rc;
    }
    if ((rc = draw_text_0931d4(m, r, 0x0050u, 0x0020u, 0x01A8u, 0x00091F1Eu, 0x00091EF6u)) < 0) { /* 0x091ED6..0x091EF6 */
        return rc;
    }

    d0 = set_word(r->d[0], (uint16_t)(r->d[5] & 1u));   /* 0x091EFA..0x091EFC move.w d5, d0 ; andi.w #$1, d0 */
    r->d[0] = d0;
    push_word(m, r, (uint16_t)d0);                      /* 0x091F00 move.w d0, -(a7) */
    push_word(m, r, 0x01AAu);                           /* 0x091F02 move.w #$1aa, -(a7) */
    push_word(m, r, rd16(m, r->a[1] + 2u));             /* 0x091F06 move.w $2(a1), -(a7) */
    push_word(m, r, rd16(m, r->a[1]));                  /* 0x091F0A move.w (a1), -(a7) */
    push_word(m, r, 0u);                                /* 0x091F0C move.w #$0, -(a7) */
    push_long(m, r, r->d[6]);                           /* 0x091F10 move.l d6, -(a7) */
    push_long(m, r, 0x00091F18u);                       /* 0x091F12 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 14u;                                     /* 0x091F18 lea.l $e(a7), a7 */
    r->a[7] += 4u;                                      /* 0x091F1C rts */
    return 0;
}
