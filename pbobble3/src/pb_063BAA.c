/* ROM 0x063BAA: queue sprite entry for object A4 (or arm tick state 0x063B78 directly if A4+0xB2 != 0). */
#include "pb_auto.h"

int Pb_063BAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x00AEu, 0u);                      /* 0x063BAA clr.w $ae(a4) */
    if (rd16(m, a4 + 0x00B2u) == 0u) {              /* 0x063BAE..0x063BB2 tst.w $b2(a4) ; bne.w $63c90 */
        uint16_t d0w, d1w, d2w, d3w;
        uint16_t lo, hi;
        uint32_t a1, a2;

        if (rd16(m, a4 + 0x00ACu) == 0u) {          /* 0x063BB6..0x063BBA tst.w $ac(a4) ; bne.b $63bc2 */
            d0w = rd16(m, a4 + 0x0070u);            /* 0x063BBC..0x063BC0 move.w $70(a4), d0 ; bra.b $63bc6 */
        } else {
            d0w = rd16(m, a4 + 0x0072u);            /* 0x063BC2 move.w $72(a4), d0 */
        }
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a4 + 0x0098u, d0w);                 /* 0x063BC6 move.w d0, $98(a4) */
        d0w = (uint16_t)(d0w + rd16(m, a4 + 0x0076u)); /* 0x063BCA add.w $76(a4), d0 */
        wr16(m, a4 + 0x009Au, d0w);                 /* 0x063BCE move.w d0, $9a(a4) */
        d0w = rd16(m, a4 + 0x0074u);                /* 0x063BD2 move.w $74(a4), d0 */
        wr16(m, a4 + 0x009Eu, d0w);                 /* 0x063BD6 move.w d0, $9e(a4) */
        d0w = (uint16_t)(d0w - rd16(m, a4 + 0x0078u)); /* 0x063BDA sub.w $78(a4), d0 */
        wr16(m, a4 + 0x009Cu, d0w);                 /* 0x063BDE move.w d0, $9c(a4) */

        d0w = rd16(m, a4 + 0x0046u);                /* 0x063BE2 move.w $46(a4), d0 */
        d1w = rd16(m, a4 + 0x004Au);                /* 0x063BE6 move.w $4a(a4), d1 */
        d0w = (uint16_t)(d0w + rd16(m, a4 + 0x0052u)); /* 0x063BEA add.w $52(a4), d0 */
        d1w = (uint16_t)(d1w + rd16(m, a4 + 0x0054u)); /* 0x063BEE add.w $54(a4), d1 */
        d0w = (uint16_t)(d0w - rd16(m, a5 + 0x1CC8u)); /* 0x063BF2 sub.w $1cc8(a5), d0 */
        d1w = (uint16_t)(d1w - rd16(m, a5 + 0x1CCAu)); /* 0x063BF6 sub.w $1cca(a5), d1 */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);

        a1 = rd32(m, a4 + 0x0008u);                 /* 0x063BFA movea.l $8(a4), a1 */
        r->a[1] = a1;
        d3w = rd16(m, a1);                          /* 0x063BFE move.w (a1), d3 */
        d2w = rd16(m, a1 + 2u);                     /* 0x063C00 move.w $2(a1), d2 */
        d2w = (uint16_t)(d2w + 1u);                 /* 0x063C04 addq.w #$1, d2 */
        d3w = (uint16_t)(d3w + 1u);                 /* 0x063C06 addq.w #$1, d3 */
        d2w = (uint16_t)(d2w << 4);                 /* 0x063C08 lsl.w #$4, d2 */
        d3w = (uint16_t)(d3w << 4);                 /* 0x063C0A lsl.w #$4, d3 */
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);

        wr32(m, a5 - 0x60DEu, 0x00000140u);         /* 0x063C0C move.l #$140, -$60de(a5) */
        wr32(m, a5 - 0x60DAu, 0x000000E8u);         /* 0x063C14 move.l #$e8, -$60da(a5) */
        wr16(m, a5 - 0x60DEu, (uint16_t)(rd16(m, a5 - 0x60DEu) - d2w)); /* 0x063C1C sub.w d2, -$60de(a5) */
        wr16(m, a5 - 0x60DAu, (uint16_t)(rd16(m, a5 - 0x60DAu) - d3w)); /* 0x063C20 sub.w d3, -$60da(a5) */
        wr16(m, a5 - 0x60DCu, (uint16_t)(rd16(m, a5 - 0x60DCu) + d2w)); /* 0x063C24 add.w d2, -$60dc(a5) */
        wr16(m, a5 - 0x60D8u, (uint16_t)(rd16(m, a5 - 0x60D8u) + d3w)); /* 0x063C28 add.w d3, -$60d8(a5) */

        lo = rd16(m, a5 - 0x60DEu); hi = rd16(m, a5 - 0x60DCu);
        if ((uint16_t)(d0w - lo) <= (uint16_t)(hi - lo)) { /* 0x063C2C..0x063C32 cmp2.w -$60de(a5), d0 ; bcs.w $63c8a */
            lo = rd16(m, a5 - 0x60DAu); hi = rd16(m, a5 - 0x60D8u);
            if ((uint16_t)(d1w - lo) <= (uint16_t)(hi - lo)) { /* 0x063C36..0x063C3C cmp2.w -$60da(a5), d1 ; bcs.w $63c8a */
                d2w = (uint16_t)(d2w + 1u);         /* 0x063C40 addq.w #$1, d2 */
                d3w = (uint16_t)(d3w + 1u);         /* 0x063C42 addq.w #$1, d3 */
                d2w = (uint16_t)(d2w >> 1);         /* 0x063C44 lsr.w #$1, d2 */
                d0w = (uint16_t)(d0w - d2w);        /* 0x063C46 sub.w d2, d0 */
                d1w = (uint16_t)(d1w - d3w);        /* 0x063C48 sub.w d3, d1 */
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                r->d[3] = set_word(r->d[3], d3w);
                d2w = rd16(m, a4 + 0x004Eu);        /* 0x063C4A move.w $4e(a4), d2 */
                d2w &= 7u;                          /* 0x063C4E andi.w #$7, d2 */
                r->d[2] = set_word(r->d[2], d2w);
                a2 = a5 + 0x1DF6u;                  /* 0x063C52 lea.l $1df6(a5), a2 */
                a2 += (uint32_t)d2w * 2u;           /* 0x063C56 lea.l (a2, d2.w * 2), a2 */
                r->a[2] = a2;
                if (rd16(m, a2) != 0u) {            /* 0x063C5A..0x063C5C tst.w (a2) ; beq.b $63c8a */
                    uint32_t slot;
                    wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u)); /* 0x063C5E subq.w #$1, (a2) */
                    a2 = a5 + 0x1E06u;              /* 0x063C60 lea.l $1e06(a5), a2 */
                    a2 += (uint32_t)d2w * 4u;       /* 0x063C64 lea.l (a2, d2.w * 4), a2 */
                    r->d[2] = a2;                   /* 0x063C68 move.l a2, d2 */
                    slot = rd32(m, a2);             /* 0x063C6A movea.l (a2), a2 */
                    slot -= 2u; wr16(m, slot, rd16(m, a4 + 0x00CEu)); /* 0x063C6C move.w $ce(a4), -(a2) */
                    slot -= 2u; wr16(m, slot, rd16(m, a4 + 0x00ACu)); /* 0x063C70 move.w $ac(a4), -(a2) */
                    slot -= 2u; wr16(m, slot, rd16(m, a4 + 0x0096u)); /* 0x063C74 move.w $96(a4), -(a2) */
                    slot -= 2u; wr16(m, slot, d1w); /* 0x063C78 move.w d1, -(a2) */
                    slot -= 2u; wr16(m, slot, d0w); /* 0x063C7A move.w d0, -(a2) */
                    slot -= 2u; wr16(m, slot, rd16(m, a4 + 0x00D0u)); /* 0x063C7C move.w $d0(a4), -(a2) */
                    slot -= 2u; wr16(m, slot, rd16(m, a4 + 0x0084u)); /* 0x063C80 move.w $84(a4), -(a2) */
                    slot -= 4u; wr32(m, slot, a1);  /* 0x063C84 move.l a1, -(a2) */
                    r->a[2] = slot;
                    wr32(m, a2, slot);              /* 0x063C86 move.l a2, (d2.l) */
                }
            }
        }
        push_long(m, r, 0x00063C90u);
        return -1;                                  /* 0x063C8A jsr $4954.l: data / Line-A 0xA12A at 0x004966 (no capture reaches it yet, not counted) */
    }

    r->a[6] = 0x00063B78u;                          /* 0x063C90 bra.w $63b70 ; 0x063B70 lea.l $63b78(pc), a6 */
    wr32(m, a4, r->a[6]);                           /* 0x063B74 move.l a6, (a4) */
    r->a[7] += 4u;                                  /* 0x063B76 rts */
    return 0;
}
