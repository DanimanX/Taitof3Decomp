/* ROM 0x0AB2D2: Draw 8-digit BCD score from (A2) at X=D0.w, Y=D1.w with leading-zero suppression. */
#include "pb_auto.h"

/* Draw one BCD digit sprite using lookup table at 0x0AA634 and callees 0x0A9326/0x002A70. */
static int draw_bcd_digit(const f3mem_t *m, f3regs_t *r, uint8_t nib, uint32_t ret1, uint32_t ret2)
{
    wr8(m, 0x0041F7CAu, 1u);                /* move.b #$1, $41f7ca.l */
    r->a[7] -= 8u;                          /* movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    int16_t d3w = (int16_t)(int8_t)nib;     /* ext.w d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)d3w);
    /* move.b (0xAA634,pc,d3.w), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + (uint32_t)(int32_t)d3w);
    r->d[1] &= 0xFFFFFF00u;                 /* move.b #$0, d1 */
    push_long(m, r, ret1);                  /* bsr.w $a9326 */
    if (Pb_0A9326(m, r) < 0) return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);        /* movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->a[7] -= 16u;                         /* movem.l d0-d2/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);

    push_word(m, r, 0u);                    /* move.w #$0, -(a7) */
    push_word(m, r, 0x0126u);               /* move.w #$126, -(a7) */
    push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu)); /* move.w d1, -(a7) */
    push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu)); /* move.w d0, -(a7) */
    push_word(m, r, 0u);                    /* move.w #$0, -(a7) */
    push_long(m, r, r->a[1]);               /* move.l a1, -(a7) */
    push_long(m, r, ret2);                  /* jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;                         /* lea.l $e(a7), a7 */

    r->d[0] = rd32(m, r->a[7] + 0u);        /* movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    return 0;
}

int Pb_0AB2D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint8_t nib;
    int draw;

    wr8(m, 0x0041F7CAu, 0u);                        /* 0x0AB2D2 clr.b $41f7ca.l */

    /* Digit 0: high nibble of 0(a2) */
    nib = rd8(m, a2 + 0u) >> 4;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | nib;        /* 0x0AB2D8..0x0AB2DA */
    if (nib != 0u) {                                /* 0x0AB2DC beq.b $ab322 */
        if (draw_bcd_digit(m, r, nib, 0x000AB2FAu, 0x000AB31Au) < 0) return -1; /* 0x0AB2DE..0x0AB31E */
    }
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 8u)); /* 0x0AB322 addi.w #$8, d0 */

    /* Digit 1: low nibble of 0(a2) */
    nib = rd8(m, a2 + 0u) & 0x0Fu;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | nib;        /* 0x0AB326..0x0AB328 */
    draw = (nib != 0u);                             /* 0x0AB32C bne.b $ab336 */
    if (!draw) draw = (rd8(m, 0x0041F7CAu) != 0u);  /* 0x0AB32E..0x0AB334 tst.b $41f7ca.l ; beq.b $ab37a */
    if (draw) {
        if (draw_bcd_digit(m, r, nib, 0x000AB352u, 0x000AB372u) < 0) return -1; /* 0x0AB336..0x0AB376 */
    }
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 8u)); /* 0x0AB37A addi.w #$8, d0 */

    /* Digit 2: high nibble of 1(a2) */
    nib = rd8(m, a2 + 1u) >> 4;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | nib;        /* 0x0AB37E..0x0AB382 */
    draw = (nib != 0u);                             /* 0x0AB384 bne.b $ab38e */
    if (!draw) draw = (rd8(m, 0x0041F7CAu) != 0u);  /* 0x0AB386..0x0AB38C tst.b $41f7ca.l ; beq.b $ab3d2 */
    if (draw) {
        if (draw_bcd_digit(m, r, nib, 0x000AB3AAu, 0x000AB3CAu) < 0) return -1; /* 0x0AB38E..0x0AB3CE */
    }
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 8u)); /* 0x0AB3D2 addi.w #$8, d0 */

    /* Digit 3: low nibble of 1(a2) */
    nib = rd8(m, a2 + 1u) & 0x0Fu;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | nib;        /* 0x0AB3D6..0x0AB3DA */
    draw = (nib != 0u);                             /* 0x0AB3DE bne.b $ab3e8 */
    if (!draw) draw = (rd8(m, 0x0041F7CAu) != 0u);  /* 0x0AB3E0..0x0AB3E6 tst.b $41f7ca.l ; beq.b $ab42c */
    if (draw) {
        if (draw_bcd_digit(m, r, nib, 0x000AB404u, 0x000AB424u) < 0) return -1; /* 0x0AB3E8..0x0AB428 */
    }
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 8u)); /* 0x0AB42C addi.w #$8, d0 */

    /* Digit 4: high nibble of 2(a2) */
    nib = rd8(m, a2 + 2u) >> 4;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | nib;        /* 0x0AB430..0x0AB434 */
    draw = (nib != 0u);                             /* 0x0AB436 bne.b $ab440 */
    if (!draw) draw = (rd8(m, 0x0041F7CAu) != 0u);  /* 0x0AB438..0x0AB43E tst.b $41f7ca.l ; beq.b $ab484 */
    if (draw) {
        if (draw_bcd_digit(m, r, nib, 0x000AB45Cu, 0x000AB47Cu) < 0) return -1; /* 0x0AB440..0x0AB480 */
    }
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 8u)); /* 0x0AB484 addi.w #$8, d0 */

    /* Digit 5: low nibble of 2(a2) */
    nib = rd8(m, a2 + 2u) & 0x0Fu;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | nib;        /* 0x0AB488..0x0AB48C */
    draw = (nib != 0u);                             /* 0x0AB490 bne.b $ab49a */
    if (!draw) draw = (rd8(m, 0x0041F7CAu) != 0u);  /* 0x0AB492..0x0AB498 tst.b $41f7ca.l ; beq.b $ab4de */
    if (draw) {
        if (draw_bcd_digit(m, r, nib, 0x000AB4B6u, 0x000AB4D6u) < 0) return -1; /* 0x0AB49A..0x0AB4DA */
    }
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 8u)); /* 0x0AB4DE addi.w #$8, d0 */

    /* Digit 6: high nibble of 3(a2) */
    nib = rd8(m, a2 + 3u) >> 4;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | nib;        /* 0x0AB4E2..0x0AB4E6 */
    draw = (nib != 0u);                             /* 0x0AB4E8 bne.b $ab4f2 */
    if (!draw) draw = (rd8(m, 0x0041F7CAu) != 0u);  /* 0x0AB4EA..0x0AB4F0 tst.b $41f7ca.l ; beq.b $ab536 */
    if (draw) {
        if (draw_bcd_digit(m, r, nib, 0x000AB50Eu, 0x000AB52Eu) < 0) return -1; /* 0x0AB4F2..0x0AB532 */
    }
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 8u)); /* 0x0AB536 addi.w #$8, d0 */

    /* Digit 7: low nibble of 3(a2) */
    nib = rd8(m, a2 + 3u) & 0x0Fu;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | nib;        /* 0x0AB53A..0x0AB53E */
    draw = (nib != 0u);                             /* 0x0AB542 bne.b $ab54c */
    if (!draw) draw = (rd8(m, 0x0041F7CAu) != 0u);  /* 0x0AB544..0x0AB54A tst.b $41f7ca.l ; beq.b $ab590 */
    if (draw) {
        if (draw_bcd_digit(m, r, nib, 0x000AB568u, 0x000AB588u) < 0) return -1; /* 0x0AB54C..0x0AB58C */
    }
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 8u)); /* 0x0AB590 addi.w #$8, d0 */

    r->a[7] += 4u;                                  /* 0x0AB594 rts */
    return 0;
}
