/* ROM 0x03D9B4: draw the scrolling text line described by the 0x80-byte record
 * at A4+0x60 into the sprite list downward from A0. The per-slot counters at
 * A4+0x80 (one word each, D7+1 slots) pick the glyph; a slot that went negative
 * is redrawn with glyph 0, one past the clamp of 8 counts as a new character.
 * Glyph offset/size come from the byte pairs at 0x3D87C/0x3D87D, the character
 * of A3 is mapped to a tile code and the X position is D5 + A4+0x6A per glyph.
 * A0 <= A1 (pool limit from A5+0x6204) stops the walk. */
#include "gl_auto.h"

int Gl_03D9B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0], a1, a2, a3;
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t d2 = r->d[2], d5 = r->d[5];
    uint16_t d6 = 0u, d7, w;
    int space;

    /* 0x03D9B4 move.l a6,-(a7) */
    sp -= 4u;
    wr32(m, sp, r->a[6]);

    /* 0x03D9B6 movea.l $6204(a5),a1 ; 0x03D9BA lea.l $20(a1),a1 */
    a1 = rd32(m, a5 + 0x6204u) + 0x20u;
    /* 0x03D9BE movea.l $60(a4),a3 ; 0x03D9C2 lea.l $80(a4),a2 */
    a3 = rd32(m, a4 + 0x60u);
    a2 = a4 + 0x80u;
    /* 0x03D9C6 move.w $68(a4),d7 ; 0x03D9CA subq.w #$1,d7 */
    d7 = (uint16_t)(rd16(m, a4 + 0x68u) - 1u);
    /* 0x03D9CC move.w $66(a4),d5 ; 0x03D9D0 moveq #$0,d6 */
    d5 = (d5 & 0xFFFF0000u) | rd16(m, a4 + 0x66u);
    d6 = 0u;

    for (;;) {
        /* 0x03D9D2 cmpa.l a1,a0 ; 0x03D9D4 bls.w $3da62 */
        if (a0 <= a1)
            goto end;

        /* 0x03D9D8 addq.w #$1,(a2)+ */
        w = (uint16_t)(rd16(m, a2) + 1u);
        wr16(m, a2, w);
        a2 += 2u;
        /* 0x03D9DA move.w -$2(a2),d2 ; 0x03D9DE bpl.b $3d9e4 */
        d2 = (d2 & 0xFFFF0000u) | w;
        if (w & 0x8000u) {
            d2 = (d2 & 0xFFFF0000u) | 0u;           /* 0x03D9E0 moveq #$0,d2 */
        } else {
            /* 0x03D9E4 cmpi.w #$8,d2 ; 0x03D9E8 bls.b $3d9f4 */
            if ((uint16_t)d2 > 8u) {
                d2 = (d2 & 0xFFFF0000u) | 8u;       /* 0x03D9EA move.w #$8,d2 */
                wr16(m, a2 - 2u, (uint16_t)d2);     /* 0x03D9EE move.w d2,-$2(a2) */
                d6 = (uint16_t)(d6 + 1u);           /* 0x03D9F2 addq.w #$1,d6 */
            }
        }

        /* 0x03D9F4 move.b $fe87(a16,d2.w*2),d1 ; 0x03D9FA ext.w d1 */
        d1 = (d1 & 0xFFFF0000u)
             | (uint16_t)(int16_t)(int8_t)rd8(m, 0x0003D87Du + (uint32_t)(uint16_t)d2 * 2u);
        /* 0x03D9FC move.b $fe7e(a16,d2.w*2),d2 ; 0x03DA02 andi.w #$ff,d2 */
        d2 = (d2 & 0xFFFF0000u)
             | (uint16_t)rd8(m, 0x0003D87Cu + (uint32_t)(uint16_t)d2 * 2u);

        /* 0x03DA06 subq.l #$8,a0 ; 0x03DA08 move.w $46(a4),(a0) */
        a0 -= 8u;
        wr16(m, a0, rd16(m, a4 + 0x46u));
        /* 0x03DA0C move.w d5,d0 ; subq.w #$8,d0 ; andi.w #$fff,d0 ; move.w d0,-(a0) */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)d5;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 8u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x0FFFu);
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d0);
        /* 0x03DA16 moveq #$3,d0 ; add.w $26(a4),d0 ; add.w d1,d0
         * ; 0x03DA1E andi.w #$fff,d0 ; 0x03DA22 move.w d0,-(a0) */
        d0 = 3u;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x26u));
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x0FFFu);
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d0);
        /* 0x03DA24 move.w d2,-(a0) */
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d2);

        /* 0x03DA26 moveq #$0,d0 ; 0x03DA28 move.b (a3)+,d0 */
        d0 = (uint32_t)rd8(m, a3);
        a3 += 1u;
        space = 0;
        /* 0x03DA2A cmpi.b #$41,d0 ; 0x03DA2E bcs.b $3da3a */
        if ((uint8_t)d0 >= 0x41u) {
            /* 0x03DA30 subi.b #$41,d0 ; 0x03DA34 addi.w #$d9,d0 */
            d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 - 0x41u);
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x00D9u);
        } else if ((uint8_t)d0 == 0x20u) {
            d0 = 0u;                                /* 0x03DA4A moveq #$0,d0 */
            space = 1;
        } else {
            /* 0x03DA40 subi.b #$30,d0 ; 0x03DA44 addi.w #$cf,d0 */
            d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 - 0x30u);
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x00CFu);
        }
        /* 0x03DA4E tst.b $40(a4) ; 0x03DA52 bne.b $3da58 ; 0x03DA54 subi.w #$25,d0 */
        if (!space && rd8(m, a4 + 0x40u) == 0u)
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 0x25u);
        /* 0x03DA58 move.w d0,-(a0) */
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d0);

        /* 0x03DA5A add.w $6a(a4),d5 */
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 + rd16(m, a4 + 0x6Au));
        /* 0x03DA5E dbra d7,$3d9d2 */
        d7 = (uint16_t)(d7 - 1u);
        if (d7 == 0xFFFFu)
            break;
    }

end:
    /* 0x03DA62 addq.w #$1,$64(a4) ; 0x03DA66 movea.l (a7)+,a6 */
    wr16(m, a4 + 0x64u, (uint16_t)(rd16(m, a4 + 0x64u) + 1u));
    /* 0x03DA68 cmp.w $68(a4),d6 ; 0x03DA6C bne.b $3da70 ; 0x03DA6E clr.w (a4) */
    if (d6 == rd16(m, a4 + 0x68u))
        wr16(m, a4, 0u);

    /* 0x03DA70 rts */
    r->a[6] = rd32(m, sp);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[5] = d5;
    r->d[6] = (uint32_t)d6;                      /* moveq #0 set the whole long */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->a[7] = sp + 8u;
    return 0;
}
