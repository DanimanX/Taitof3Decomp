/* ROM 0x050B26: camera task tracking midpoint of P1/P2 (A2=A5+0x31CC, A3=A5+0x33CC), clamping scroll speed/bounds, computing parallax and Z/zoom offset, and applying screen shake; yields 1 frame via jsr $A86. */
#include "kk_auto.h"

int Kk_050B26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00050B26u: goto L_050B26;
    case 0x00050B3Cu: goto L_050B3C;
    default: return -1;
    }

L_050B26:
    r->a[2] = a5 + 0x31CCu;                                        /* 0x050B26 lea.l $31cc(a5), a2 */
    r->a[3] = a5 + 0x33CCu;                                        /* 0x050B2A lea.l $33cc(a5), a3 */
    r->d[2] = rd32(m, a5 + 0x615Eu);                               /* 0x050B2E move.l $615e(a5), d2 */
    goto L_050B3E;                                                 /* 0x050B32 bra.b $50b3e */

L_050B3C:
    r->a[7] += 2u;                                                 /* 0x050B3C addq.l #$2, a7 */

L_050B3E: {
    uint8_t d7b = rd8(m, r->a[2] + 1u);                            /* 0x050B3E move.b $1(a2), d7 */
    uint32_t d0, d1, d2;
    int32_t diff;
    uint16_t d0w, d1w;

    d7b = (uint8_t)(d7b | rd8(m, r->a[3] + 1u));                   /* 0x050B42 or.b $1(a3), d7 */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7b;

    push_long(m, r, 0x00050B4Au);                                  /* 0x050B46 jsr $50b10(pc) */
    if (Kk_050B10(m, r) < 0) {
        return -1;
    }

    d0 = r->d[0];
    d1 = rd32(m, a5 + 0x615Au);                                    /* 0x050B4A move.l $615a(a5), d1 */
    r->d[1] = d1;
    d2 = r->d[2];

    d0 = (uint32_t)(d0 - d2);                                      /* 0x050B4E sub.l d2, d0 */
    diff = (int32_t)d0;
    if (diff >= 0) {                                               /* 0x050B50 bmi.b $50b70 */
        if ((d7b & 0x01u) == 0u) {                                 /* 0x050B52..0x050B56 btst.b #$0, d7 ; bne.b $50b8e */
            if (d0 > d1) {                                         /* 0x050B58..0x050B5A cmp.l d1, d0 ; bls.b $50b5e */
                d0 = d1;                                           /* 0x050B5C move.l d1, d0 */
            }
            d2 = (uint32_t)(d2 + d0);                              /* 0x050B5E add.l d0, d2 */
            d0 = ((uint32_t)rd16(m, a5 + 0x6158u)) << 16;          /* 0x050B60..0x050B66 move.w $6158(a5), d0 ; swap d0 ; clr.w d0 */
            if ((int32_t)d2 > (int32_t)d0) {                       /* 0x050B68..0x050B6A cmp.l d0, d2 ; ble.b $50b8e */
                d2 = d0;                                           /* 0x050B6C move.l d0, d2 ; 0x050B6E bra.b $50b8e */
            }
        }
    } else {
        if ((d7b & 0x02u) == 0u) {                                 /* 0x050B70..0x050B74 btst.b #$1, d7 ; bne.b $50b8e */
            d1 = (uint32_t)(0u - d1);                              /* 0x050B76 neg.l d1 */
            if ((int32_t)d0 < (int32_t)d1) {                       /* 0x050B78..0x050B7A cmp.l d1, d0 ; bge.b $50b7e */
                d0 = d1;                                           /* 0x050B7C move.l d1, d0 */
            }
            d2 = (uint32_t)(d2 + d0);                              /* 0x050B7E add.l d0, d2 */
            d0 = ((uint32_t)rd16(m, a5 + 0x6156u)) << 16;          /* 0x050B80..0x050B86 move.w $6156(a5), d0 ; swap d0 ; clr.w d0 */
            if ((int32_t)d2 < (int32_t)d0) {                       /* 0x050B88..0x050B8A cmp.l d0, d2 ; bge.b $50b8e */
                d2 = d0;                                           /* 0x050B8C move.l d0, d2 */
            }
        }
    }

    r->d[1] = d1;
    r->d[2] = d2;

    d0 = (d2 >> 16) | (d2 << 16);                                  /* 0x050B8E..0x050B90 move.l d2, d0 ; swap d0 */
    wr16(m, a5 + 0x616Au, (uint16_t)d0);                           /* 0x050B92 move.w d0, $616a(a5) */
    d0 = (d0 >> 16) | (d0 << 16);                                  /* 0x050B96 swap d0 */
    wr32(m, a5 + 0x615Eu, d0);                                     /* 0x050B98 move.l d0, $615e(a5) */
    d0 = d0 << 3;                                                  /* 0x050B9C asl.l #$3, d0 */
    d0 = (d0 >> 16) | (d0 << 16);                                  /* 0x050B9E swap d0 */
    d0 = (uint32_t)(d0 & 0xFFFFu) * 0x145Du;                       /* 0x050BA0 mulu.w #$145d, d0 */
    d0 = d0 << 1;                                                  /* 0x050BA4 add.l d0, d0 */
    d0 = (d0 >> 16) | (d0 << 16);                                  /* 0x050BA6 swap d0 */
    wr16(m, a5 + 0x6172u, (uint16_t)d0);                           /* 0x050BA8 move.w d0, $6172(a5) */

    if (rd8(m, a5 + 0x6174u) == 0u) {                              /* 0x050BAC..0x050BB0 tst.b $6174(a5) ; bne.b $50be2 */
        d0w = rd16(m, r->a[2] + 8u);                               /* 0x050BB2 move.w $8(a2), d0 */
        d1w = rd16(m, r->a[3] + 8u);                               /* 0x050BB6 move.w $8(a3), d1 */
        d0 = set_word(d0, d0w);
        r->d[1] = set_word(r->d[1], d1w);
        if ((int16_t)d0w < (int16_t)d1w) {                         /* 0x050BBA..0x050BBC cmp.w d1, d0 ; bge.b $50bc0 */
            uint32_t tmp = r->d[1];                                /* 0x050BBE exg.l d1, d0 */
            r->d[1] = d0;
            d0 = tmp;
            d0w = (uint16_t)d0;
        }
        d0w = (uint16_t)((int16_t)d0w >> 3);                       /* 0x050BC0 asr.w #$3, d0 */
        if ((d0w & 0x8000u) != 0u) {                               /* 0x050BC2 bpl.b $50bc8 */
            d0 = 0u;                                               /* 0x050BC4 moveq #$0, d0 ; 0x050BC6 bra.b $50bd0 */
        } else if ((int16_t)d0w > 0x000B) {                        /* 0x050BC8..0x050BCC cmpi.w #$b, d0 ; ble.b $50bd0 */
            d0 = 0x0000000Bu;                                      /* 0x050BCE moveq #$b, d0 */
        } else {
            d0 = set_word(d0, d0w);
        }
        d0 = (d0 << 16);                                           /* 0x050BD0..0x050BD2 swap d0 ; clr.w d0 */
        wr32(m, a5 + 0x6162u, d0);                                 /* 0x050BD4 move.l d0, $6162(a5) */
        d0 = (d0 >> 16) | (d0 << 16);                              /* 0x050BD8 swap d0 */
        d0w = (uint16_t)((uint16_t)d0 - 0x0028u);                  /* 0x050BDA subi.w #$28, d0 */
        d0 = set_word(d0, d0w);
        wr16(m, a5 + 0x616Eu, d0w);                                /* 0x050BDE move.w d0, $616e(a5) */
    }
    r->d[0] = d0;

    wr16(m, a5 + 0x6168u, 0u);                                     /* 0x050BE2 clr.w $6168(a5) */
    d1w = rd16(m, a5 + 0x6166u);                                   /* 0x050BE6 move.w $6166(a5), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    if (d1w != 0u && (rd8(m, a5 + 0x13A9u) & 0x01u) == 0u) {       /* 0x050BEA..0x050BF4 beq.w $50c1a ; btst.b #$0, $13a9(a5) ; bne.w $50c1a */
        if ((int16_t)d1w > 5) {                                    /* 0x050BF8..0x050BFC cmpi.w #$5, d1 ; ble.b $50c00 */
            r->d[1] = 5u;                                          /* 0x050BFE moveq #$5, d1 */
            d1w = 5u;
        }
        if ((int16_t)d1w < -5) {                                   /* 0x050C00..0x050C04 cmpi.w #$fffb, d1 ; bge.b $50c08 */
            r->d[1] = 0xFFFFFFFBu;                                 /* 0x050C06 moveq #$fb, d1 */
            d1w = 0xFFFBu;
        }
        wr16(m, a5 + 0x6168u, d1w);                                /* 0x050C08 move.w d1, $6168(a5) */
        d1w = rd16(m, a5 + 0x6166u);                               /* 0x050C0C move.w $6166(a5), d1 */
        if ((d1w & 0x8000u) == 0u) {                               /* 0x050C10 bmi.b $50c14 */
            d1w = (uint16_t)(d1w - 1u);                            /* 0x050C12 subq.w #$1, d1 */
        }
        d1w = (uint16_t)(0u - d1w);                                /* 0x050C14 neg.w d1 */
        r->d[1] = set_word(r->d[1], d1w);
        wr16(m, a5 + 0x6166u, d1w);                                /* 0x050C16 move.w d1, $6166(a5) ; 0x050C1A bra.w $50b34 */
    }

    push_word(m, r, 0x0001u);                                      /* 0x050B34 move.w #$1, -(a7) */
    push_long(m, r, 0x00050B3Cu);                                  /* 0x050B38 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
}
