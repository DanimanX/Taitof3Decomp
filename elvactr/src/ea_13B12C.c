/* ROM 0x13B12C: draw the five-piece switch/lever sprite of the display object
 * at A4+0x1E/+0x22 (screen coords, camera-relative). Pieces 1 and 2 pick their
 * pattern pointer from the two ROM tables at 0x13B25C / 0x13B264 indexed by
 * (A4+0x30)&1; pieces 3, 4 and 5 use the fixed patterns 0x42756 / 0x4365A /
 * 0x42C16. Every piece is queued as an 0x12-byte record in the sprite ring at
 * A5+0x1D1C (growing down) while the A5+0x1CFE slot counter is non-zero.
 *
 *   13B12C  tst.w A5+0x34FE ; beq 13B136 ; rts        sprite pass suspended
 *   13B136  d0 = w[A4+0x1E] - w[A5+0x1BC4]            x relative to camera
 *   13B13A  d1 = w[A4+0x22] - w[A5+0x1BC6]            y relative to camera
 *   13B146  piece 1: d2 = d0-0x50, d3 = d1+0x10, head 0x90,
 *           pattern 0x13B25C[(A4+0x30)&1]
 *   13B184  piece 2: d2 = d0+0x88, d3 = d1-8,   head 0x90,
 *           pattern 0x13B264[(A4+0x30)&1]
 *   13B1C2  piece 3: d2 = d0,      d3 = d1,      head 0x90, pattern 0x42756
 *   13B1EE  piece 4: d2 = d0+0x50, d3 = d1+0x48, head 0x9A, pattern 0x4365A
 *   13B222  bsr 13B842 (the parts of the same object), then
 *           piece 5: d2 = d0+0x20, d3 = d1+0x30, head 0x90, pattern 0x42C16
 *   13B25A  rts
 *
 * One record, ascending from the new A0: pattern long, 0, 0, d2, d3, head, 0, 0
 * (the ROM writes it descending with -(A0), so the pattern lands lowest). */
#include "ea_auto.h"

/* Queue one record: A0 = w[A5+0x1D1C], eight pushes below it, then the counter
 * drops and the ring pointer follows. ROM 0x13B160/0x13B19E/0x13B1CC/0x13B200/
 * 0x13B238 have identical bodies, only the head word and the pattern differ. */
static void ea_rec(const f3mem_t *m, f3regs_t *r, uint16_t head, uint16_t d2,
                   uint16_t d3, uint32_t pat)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 + 0x1D1Cu);       /* 0x13B160 movea.l */

    a0 -= 2u; wr16(m, a0, 0x0000u);            /* 0x13B164 clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0x0000u);            /* 0x13B166 clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, head);               /* 0x13B168 move.w #$90/#$9a */
    a0 -= 2u; wr16(m, a0, d3);                 /* 0x13B16C move.w d3 */
    a0 -= 2u; wr16(m, a0, d2);                 /* 0x13B16E move.w d2 */
    a0 -= 2u; wr16(m, a0, 0x0000u);            /* 0x13B170 clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0x0000u);            /* 0x13B172 clr.w -(a0) */
    a0 -= 4u; wr32(m, a0, pat);                /* 0x13B174/1B1B2/1B1E0/1B214/1B24C */

    wr16(m, a5 + 0x1CFEu, (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u)); /* subq.w #1 */
    wr32(m, a5 + 0x1D1Cu, a0);                 /* 0x13B180 move.l a0,$1d1c */
    r->a[0] = a0;
}

int Ea_13B12C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t d0, d1, d2, d3, d4;

    /* 0x13B12C tst.w $34fe(a5) ; 0x13B130 beq.w $13b136 ; 0x13B134 rts */
    if (rd16(m, a5 + 0x34FEu) != 0u)
        goto done;

    /* 0x13B136 move.w $1e(a4),d0 ; 0x13B13A move.w $22(a4),d1 ;
     * 0x13B13E sub.w $1bc4(a5),d0 ; 0x13B142 sub.w $1bc6(a5),d1 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x001Eu));
    d1 = set_word(r->d[1], rd16(m, a4 + 0x0022u));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u)));
    r->d[0] = d0;
    r->d[1] = d1;

    /* --- piece 1: (-0x50,+0x10), 0x90, pattern from 0x13B25C[(A4+0x30)&1] --- */
    /* 0x13B146 move.w d0,d2 ; 0x13B148 move.w d1,d3 ;
     * 0x13B14A addi.w #$ffb0,d2 ; 0x13B14E addi.w #$10,d3 ;
     * 0x13B152 move.w $30(a4),d4 ; 0x13B156 andi.w #$1,d4 */
    d2 = set_word(r->d[2], (uint16_t)((uint16_t)d0 + 0xFFB0u));
    d3 = set_word(r->d[3], (uint16_t)((uint16_t)d1 + 0x0010u));
    d4 = set_word(r->d[4], (uint16_t)(rd16(m, a4 + 0x0030u) & 1u));
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    /* 0x13B15A tst.w $1cfe(a5) ; 0x13B15E beq.b $13b184
     * 0x13B174 move.l $e6(a16,d4.w*4),-(a0): the PC-relative base is the
     * extension word at 0x13B176, so the long sits at 0x13B25C + d4.w * 4 */
    if (rd16(m, a5 + 0x1CFEu) != 0u)
        ea_rec(m, r, 0x0090u, (uint16_t)d2, (uint16_t)d3,
               rd32(m, 0x13B25Cu + ((uint32_t)(int32_t)(int16_t)(uint16_t)d4 << 2)));

    /* --- piece 2: (+0x88,-8), 0x90, pattern from 0x13B264[(A4+0x30)&1] --- */
    /* 0x13B184 move.w d0,d2 ; 0x13B186 move.w d1,d3 ;
     * 0x13B188 addi.w #$88,d2 ; 0x13B18C addi.w #$fff8,d3 ;
     * 0x13B190 move.w $30(a4),d4 ; 0x13B194 andi.w #$1,d4
     * 0x13B1B2 move.l $b0(a16,d4.w*4),-(a0): 0x13B1B4 + 0xb0 = 0x13B264 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d0 + 0x0088u));
    d3 = set_word(d3, (uint16_t)((uint16_t)d1 + 0xFFF8u));
    d4 = set_word(r->d[4], (uint16_t)(rd16(m, a4 + 0x0030u) & 1u));
    r->d[2] = d2;
    r->d[3] = d3;
    if (rd16(m, a5 + 0x1CFEu) != 0u)
        ea_rec(m, r, 0x0090u, (uint16_t)d2, (uint16_t)d3,
               rd32(m, 0x13B264u + ((uint32_t)(int32_t)(int16_t)(uint16_t)d4 << 2)));

    /* --- piece 3: the object itself, pattern 0x42756 --- */
    /* 0x13B1C2 move.w d0,d2 ; 0x13B1C4 move.w d1,d3 ; 0x13B1C6 tst.w $1cfe(a5) */
    d2 = set_word(d2, (uint16_t)d0);
    d3 = set_word(d3, (uint16_t)d1);
    r->d[2] = d2;
    r->d[3] = d3;
    if (rd16(m, a5 + 0x1CFEu) != 0u)
        ea_rec(m, r, 0x0090u, (uint16_t)d2, (uint16_t)d3, 0x00042756u);

    /* --- piece 4: (+0x50,+0x48), 0x9A, pattern 0x4365A --- */
    /* 0x13B1EE move.w d0,d2 ; 0x13B1F0 move.w d1,d3 ;
     * 0x13B1F2 addi.w #$50,d2 ; 0x13B1F6 addi.w #$48,d3 ; 0x13B1FA tst.w */
    d2 = set_word(d2, (uint16_t)((uint16_t)d0 + 0x0050u));
    d3 = set_word(d3, (uint16_t)((uint16_t)d1 + 0x0048u));
    r->d[2] = d2;
    r->d[3] = d3;
    if (rd16(m, a5 + 0x1CFEu) != 0u)
        ea_rec(m, r, 0x009Au, (uint16_t)d2, (uint16_t)d3, 0x0004365Au);

    /* --- 0x13B222 bsr.w 0x13B842: the object's own part sprites, then
     * piece 5: (+0x20,+0x30), 0x90, pattern 0x42C16. 13B842 saves and restores
     * every register (movem), so d0/d1 survive the call unchanged. --- */
    /* 0x13B226 move.w d0,d2 ; 0x13B228 move.w d1,d3 ;
     * 0x13B22A addi.w #$20,d2 ; 0x13B22E addi.w #$30,d3 ; 0x13B232 tst.w */
    push_long(m, r, 0x13B226u);
    Ea_13B842(m, r);
    d2 = set_word(r->d[2], (uint16_t)((uint16_t)r->d[0] + 0x0020u));
    d3 = set_word(r->d[3], (uint16_t)((uint16_t)r->d[1] + 0x0030u));
    r->d[2] = d2;
    r->d[3] = d3;
    if (rd16(m, a5 + 0x1CFEu) != 0u)
        ea_rec(m, r, 0x0090u, (uint16_t)d2, (uint16_t)d3, 0x00042C16u);

done:
    r->a[7] += 4u;                                     /* 0x13B25A rts */
    return 0;
}
