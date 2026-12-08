/* ROM 0x042F6E: draw the eight-step trail of a shot: for each of the eight
 * scroll-space point pairs at A4+0x80 it builds one 5-word sprite record at
 * A0 (attribute at (a0), x/y below it, a zero, then the tile word), clips
 * y/X to the 0xF0/0x150 window and finally bumps the A4+0x6E flip flag. */
#include "gl_auto.h"

int Gl_042F6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, a3;
    uint32_t d7;
    uint16_t d0w, d3, d4, d5, d6;
    int i;

    /* 0x042F6E cmpa.l ([$6204,a5,d0.l*2],$80),a0 ; 0x042F76 ble.w $43028 */
    if ((int32_t)r->a[0] <=
        (int32_t)rd32(m, a5 + 0x6204u + 0x80u + 2u * r->d[0])) {
        /* 0x043028 addq.w #$1,$6e(a4) ; 0x04302C andi.w #$1,$6e(a4) */
        wr16(m, a4 + 0x6Eu, (uint16_t)(rd16(m, a4 + 0x6Eu) + 1u));
        wr16(m, a4 + 0x6Eu, (uint16_t)(rd16(m, a4 + 0x6Eu) & 1u));
        r->a[7] += 4u;                          /* 0x043032 rts */
        return 0;
    }

    a3 = a4 + 0x80u;                            /* 0x042F7A lea.l $80(a4),a3 */
    r->a[3] = a3;
    d0w = 7u;                                   /* 0x042F7E move.w #$7,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a4 + 0x70u, 0x0008u);               /* 0x042F82 move.w #$8,$70(a4) */

    a0 = r->a[0];
    for (i = 0; i < 8; i++) {                   /* 0x042F88 / 0x043024 dbra d0 */
        /* 0x042F88 subq.w #$8,a0 */
        a0 -= 8u;
        r->a[0] = a0;

        /* 0x042F8A lea.l $4219a(pc),a2 (table of attribute words) */
        d7 = rd8(m, a4 + 0x38u);                /* 0x042F8E moveq #$0,d7 ; 0x042F90 */
        if (d0w == 0u)                          /* 0x042F94 tst.w d0 ; 0x042F96 bne */
            d7 = (d7 + 0x80u) & 0xFFu;          /* 0x042F98 addi.b #$80,d7 */
        d7 = ((d7 & 0xFFu) + 4u) & 0xFFu;       /* 0x042F9C addq.b #$4,d7 */
        d7 >>= 3;                               /* 0x042F9E lsr.w #$3,d7 */
        d7 = rd16(m, 0x04219Au + 2u * d7);      /* 0x042FA0 move.w (a2,d7.w*2),d7 */
        d7 = (d7 & 0xFF00u) | rd8(m, a4 + 0x43u); /* 0x042FA4 move.b $43(a4),d7 */
        d7 &= 0xFFFFFFFEu;                      /* 0x042FA8 andi.b #$fe,d7 */
        wr16(m, a0, (uint16_t)d7);              /* 0x042FAC move.w d7,(a0) */

        /* 0x042FAE move.l (a3),d6 ; 0x042FB0 move.l $4(a3),d7 */
        {
            int32_t p6 = (int32_t)rd32(m, a3);
            int32_t p7 = (int32_t)rd32(m, a3 + 4u);

            /* 0x042FB4 sub.l -$2968(a5),d6 ; 0x042FB8 / 0x042FBA asr.l #$8 */
            p6 = (p6 - (int32_t)rd32(m, a5 - 0x2968u)) >> 8;
            p7 = p7 >> 8;
            p6 -= 8;                            /* 0x042FBC subq.l #$8,d6 */
            p7 -= 8;                            /* 0x042FBE subq.l #$8,d7 */
            d3 = (uint16_t)p6;                  /* 0x042FC0 move.w d6,d3 */
            d4 = (uint16_t)p7;                  /* 0x042FC2 move.w d7,d4 */
            d6 = (uint16_t)(p6 & 0x00000FFFu);  /* 0x042FC4 andi.w #$fff,d6 */
            d7 = ((uint32_t)p7 & 0xFFFF0000u) | ((uint32_t)p7 & 0x0FFFu); /* 0x042FC8 */
        }
        a0 -= 2u; wr16(m, a0, d6);              /* 0x042FCC move.w d6,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d7);    /* 0x042FCE move.w d7,-(a0) */
        a0 -= 2u; wr16(m, a0, 0u);              /* 0x042FD0 clr.w -(a0) */

        /* 0x042FD2 lea.l $41ede(pc),a2 ; 0x042FD6..0x042FDE d5 = (($38(a4)+4)>>3) */
        d5 = rd8(m, a4 + 0x38u);
        d5 = (uint16_t)(((d5 + 4u) & 0xFFu) >> 3);
        /* 0x042FE0 tst.w $6e(a4) ; 0x042FE4 sne.b d6 ; 0x042FE6 andi.w #$24,d6 */
        d6 = (rd16(m, a4 + 0x6Eu) != 0u) ? 0x0024u : 0x0000u;
        /* 0x042FEA add.w (a2,d5.w*2),d6 */
        d6 = (uint16_t)(d6 + rd16(m, 0x041EDEu + 2u * d5));

        /* 0x042FEE lea.l $c7a62.l,a2 ; 0x042FF4..0x043004 select the tile row */
        {
            uint32_t base = 0x000C7A62u + (uint32_t)(int32_t)(int16_t)d6;
            uint16_t tile;

            if (d0w == 0u || d0w == 7u)         /* 0x042FF8 / 0x042FFE beq */
                tile = rd16(m, base + 0x004Au); /* 0x043006 */
            else
                tile = rd16(m, base + 0x0002u); /* 0x043000 */
            a0 -= 2u; wr16(m, a0, tile);        /* 0x043000 / 0x043006 move.w ...,-(a0) */
        }

        d3 = (uint16_t)(d3 + 0x0078u);          /* 0x04300A addi.w #$78,d3 */
        if (d3 > 0x00F0u) {                     /* 0x04300E cmpi.w #$f0,d3 ; 0x043012 bhi */
            wr16(m, a4 + 0x70u, (uint16_t)(rd16(m, a4 + 0x70u) - 1u)); /* 0x04301E */
        } else {
            d4 = (uint16_t)(d4 + 0x00A8u);      /* 0x043014 addi.w #$a8,d4 */
            if (d4 > 0x0150u)                   /* 0x043018 / 0x04301C bls */
                wr16(m, a4 + 0x70u, (uint16_t)(rd16(m, a4 + 0x70u) - 1u)); /* 0x04301E */
        }

        a3 += 8u;                               /* 0x043022 addq.w #$8,a3 */
        r->a[3] = a3;
        d0w = (uint16_t)(d0w - 1u);
    }
    r->a[0] = a0;                               /* sprite pointer after the loop */
    r->a[2] = 0x000C7A62u;                      /* 0x042FEE lea.l $c7a62.l,a2 */
    r->d[0] = set_word(r->d[0], d0w);           /* dbra leaves $FFFF */
    r->d[3] = set_word(r->d[3], d3);
    r->d[4] = set_word(r->d[4], d4);
    r->d[5] = d5;                               /* moveq #0 cleared the whole long */
    r->d[6] = d6;                               /* andi.w #$24 left the long zero */
    r->d[7] = d7;

    /* 0x043028 addq.w #$1,$6e(a4) ; 0x04302C andi.w #$1,$6e(a4) */
    wr16(m, a4 + 0x6Eu, (uint16_t)(rd16(m, a4 + 0x6Eu) + 1u));
    wr16(m, a4 + 0x6Eu, (uint16_t)(rd16(m, a4 + 0x6Eu) & 1u));

    r->a[7] += 4u;                              /* 0x043032 rts */
    return 0;
}
