/* ROM 0x0CC3B4: draw the 8-cell status/target marker strip for the object
 * whose screen is scrolled to A5+0x1BC4 (camera X) / A5+0x1BC6 (camera Y).
 *
 *   0CC3B4  bail out when the strip is latched (byte A5+0x1C60) or the camera
 *           X word A5+0x1BC4 is <= 0xE0
 *   0CC3C6  A4 = the 8 (x,y) screen pairs at 0x0CC4C4, A3 = the 4-cell
 *           geometry pointers at 0x0CC4A4
 *   0CC3CE  when the byte A5+0x1C4B is set, tick the animation counter
 *           A5+0x1C64; on 0 reload it with 3, bump A5+0x1C62 and, once the
 *           slide word A5+0x1C66 passes 0x500, latch A5+0x1C60
 *   0CC3F4  D6 = min(A5+0x1C62, 3); when it is 3 the slide accelerates
 *           (A5+0x1C6A += 0x2000, seeded 0x20000) and feeds A5+0x1C66
 *   0CC41E  pick the cell geometry record A3 + D6*8: the indirect long points
 *           at a {width, height} word pair (each +1 then <<4)
 *   0CC436  for the 8 strip cells: offset by the camera and the slide, cull
 *           against the 0x140/0xE8 screen box, and when A5+0x1CFE still has
 *           room push a 0x12-byte sprite record down from A5+0x1D1C:
 *             +0x00 = the geometry long, +0x04/+0x06 = 0,
 *             +0x08 = x, +0x0A = y, +0x0C = 0xBC, +0x0E = flip, +0x10 = 0
 *   0CC49E  dbra D7 (the parity flips the +4/+6 offsets and the sprite flip) */
#include "ea_auto.h"

int Ea_0CC3B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3 = 0x000CC4A4u;                       /* 0x0CC3CA lea.l $cc4a4(pc) */
    uint32_t a4 = 0x000CC4C4u;                       /* 0x0CC3C6 lea.l $cc4c4(pc) */
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0];
    uint16_t w;

    /* 0x0CC3B4 tst.b $1c60(a5) ; 0x0CC3B8 bne.w $cc4a2 */
    if (rd8(m, a5 + 0x1C60u) != 0u)
        goto done;
    /* 0x0CC3BC cmpi.w #$e0,$1bc4(a5) ; 0x0CC3C2 ble.w $cc4a2 */
    if ((int16_t)rd16(m, a5 + 0x1BC4u) <= 0x00E0)
        goto done;

    r->a[3] = a3;
    r->a[4] = a4;

    /* 0x0CC3CE tst.b $1c4b(a5) ; 0x0CC3D2 beq.b $cc3f4 */
    if (rd8(m, a5 + 0x1C4Bu) != 0u) {
        w = (uint16_t)(rd16(m, a5 + 0x1C64u) - 1u);  /* 0x0CC3D4 subq.w #1 */
        wr16(m, a5 + 0x1C64u, w);
        if ((int16_t)w >= 0)                         /* 0x0CC3D8 bpl.b */
            goto l3f4;
        wr16(m, a5 + 0x1C64u, 3u);                   /* 0x0CC3DA move.w #$3 */
        wr16(m, a5 + 0x1C62u,
             (uint16_t)(rd16(m, a5 + 0x1C62u) + 1u)); /* 0x0CC3E0 addq.w #1 */
        /* 0x0CC3E4 cmpi.w #$500,$1c66(a5) ; 0x0CC3EA ble.w $cc3f4 */
        if ((int16_t)rd16(m, a5 + 0x1C66u) > 0x0500) {
            wr8(m, a5 + 0x1C60u, 0xFFu);             /* 0x0CC3EE st.b */
            goto done;                               /* 0x0CC3F2 rts */
        }
    }

l3f4:
    d6 = set_word(d6, rd16(m, a5 + 0x1C62u));        /* 0x0CC3F4 */
    if ((uint16_t)d6 < 3u)                           /* 0x0CC3F8 bcs.b */
        goto l41e;
    d6 = set_word(d6, 3u);                           /* 0x0CC3FE moveq #$3 */

    if (rd32(m, a5 + 0x1C6Au) == 0u)                 /* 0x0CC400 bne.b */
        wr32(m, a5 + 0x1C6Au, 0x00020000u);          /* 0x0CC406 */
    wr32(m, a5 + 0x1C6Au,
         rd32(m, a5 + 0x1C6Au) + 0x00002000u);       /* 0x0CC40E addi.l */
    d0 = rd32(m, a5 + 0x1C6Au);                      /* 0x0CC416 move.l */
    r->d[0] = d0;
    wr32(m, a5 + 0x1C66u, rd32(m, a5 + 0x1C66u) + d0); /* 0x0CC41A add.l */

l41e:
    d6 = set_word(d6, (uint16_t)((uint16_t)d6 << 3)); /* 0x0CC41E lsl.w #3 */
    a3 += (uint32_t)(int32_t)(int16_t)(uint16_t)d6;   /* 0x0CC420 adda.w d6,a3 */
    r->a[3] = a3;
    {
        /* 0x0CC422/0x0CC428: memory-indirect word reads through the record. */
        uint32_t p = rd32(m, a3);

        d2 = set_word(d2, rd16(m, p + 2u));
        d3 = set_word(d3, rd16(m, p));
    }
    d2 = set_word(d2, (uint16_t)(((uint16_t)d2 + 1u) << 4)); /* 0x0CC42C/0x0CC430 */
    d3 = set_word(d3, (uint16_t)(((uint16_t)d3 + 1u) << 4)); /* 0x0CC42E/0x0CC432 */
    d7 = 7u;                                         /* 0x0CC434 moveq #$7,d7 */

    for (;;) {
        /* 0x0CC436 move.w (a4)+,d0 ; 0x0CC438 move.w (a4)+,d1 */
        d0 = set_word(d0, rd16(m, a4));
        a4 += 2u;
        d1 = set_word(d1, rd16(m, a4));
        a4 += 2u;
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a5 + 0x1C66u))); /* 0x0CC43A */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u))); /* 0x0CC43E */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u))); /* 0x0CC442 */
        if ((d7 & 1u) != 0u)                          /* 0x0CC446 btst.b #$0,d7 */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a3 + 4u))); /* 0x0CC44C */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a3 + 6u))); /* 0x0CC450 */

        if ((int16_t)(uint16_t)d0 >= 0x0140)          /* 0x0CC454 cmpi.w #$140 */
            goto next;
        if ((int16_t)(uint16_t)d1 >= 0x00E8)          /* 0x0CC45A cmpi.w #$e8 */
            goto next;
        d4 = set_word(d4, (uint16_t)((uint16_t)d0 + (uint16_t)d2)); /* 0x0CC460 */
        if ((int16_t)(uint16_t)d4 <= 0)               /* 0x0CC464 tst.w */
            goto next;
        d4 = set_word(d4, (uint16_t)((uint16_t)d1 + (uint16_t)d3)); /* 0x0CC468 */
        if ((int16_t)(uint16_t)d4 <= 0)               /* 0x0CC46C tst.w */
            goto next;
        d4 = set_word(d4, (uint16_t)(((uint16_t)d7 & 1u) ^ 1u)); /* 0x0CC470..0x0CC476 */
        if (rd16(m, a5 + 0x1CFEu) == 0u)              /* 0x0CC47A beq.b */
            goto next;

        /* 0x0CC480..0x0CC49A: build the sprite record, growing downwards. */
        a0 = rd32(m, a5 + 0x1D1Cu);
        a0 -= 2u; wr16(m, a0, 0u);                    /* clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d4);          /* move.w d4,-(a0) */
        a0 -= 2u; wr16(m, a0, 0x00BCu);               /* move.w #$bc,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);          /* move.w d1,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d0);          /* move.w d0,-(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                    /* clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                    /* clr.w -(a0) */
        a0 -= 4u; wr32(m, a0, rd32(m, a3));           /* move.l (a3),-(a0) */
        wr16(m, a5 + 0x1CFEu,
             (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u)); /* 0x0CC496 subq.w #1 */
        wr32(m, a5 + 0x1D1Cu, a0);                    /* 0x0CC49A move.l a0,$1d1c */

    next:
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u)); /* 0x0CC49E dbra d7 */
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }
    r->a[4] = a4;                                    /* A4 past the eight (x, y) pairs */

done:
    r->a[0] = a0;                                    /* A0 = the list cursor left by the loop */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[7] += 4u;                                   /* 0x0CC4A2 rts */
    return 0;
}
