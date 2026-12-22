/* ROM 0x050B26: horizontal scroll that follows both fighters, a task body */
#include "kk_auto.h"

int Kk_050B26(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00050B26u: goto L_050B26;
    case 0x00050B3Cu: goto L_050B3C;
    default: goto L_050B26;
    }

L_050B26:
    r->a[2] = a5 + 0x31CCu;                                            /* 0x050B26 lea.l $31cc(a5), a2 */
    r->a[3] = a5 + 0x33CCu;                                            /* 0x050B2A lea.l $33cc(a5), a3 */
    r->d[2] = rd32(m, a5 + 0x615Eu);                                   /* 0x050B2E move.l $615e(a5), d2 */
    goto L_050B3E;                                                     /* 0x050B32 bra.b $50b3e */
L_050B34:
    push_word(m, r, 0x0001u);                                          /* 0x050B34 move.w #$1, -(a7) */
    push_long(m, r, 0x00050B3Cu);                                      /* 0x050B38 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_050B3C:
    r->a[7] += 2u;                                                     /* 0x050B3C addq.l #$2, a7 */
L_050B3E:
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, r->a[2] + 0x1u);        /* 0x050B3E move.b $1(a2), d7 */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[7] | rd8(m, r->a[3] + 0x1u)); /* 0x050B42 or.b $1(a3), d7 */
    push_long(m, r, 0x00050B4Au);                                      /* 0x050B46 jsr $50b10(pc) */
    if (Kk_050B10(m, r) < 0) return -1;
    r->d[1] = rd32(m, a5 + 0x615Au);                                   /* 0x050B4A move.l $615a(a5), d1 */
    r->d[0] -= r->d[2];                                                /* 0x050B4E..0x050B50 sub.l d2, d0 ; bmi.b $50b70 */
    if ((int32_t)r->d[0] < 0) goto L_050B70;
    if ((r->d[7] & 0x1u) != 0u) goto L_050B8E;                         /* 0x050B52..0x050B56 btst.b #$0, d7 ; bne.b $50b8e */
    if (r->d[0] <= r->d[1]) goto L_050B5E;                             /* 0x050B58..0x050B5A cmp.l d1, d0 ; bls.b $50b5e */
    r->d[0] = r->d[1];                                                 /* 0x050B5C move.l d1, d0 */
L_050B5E:
    r->d[2] += r->d[0];                                                /* 0x050B5E add.l d0, d2 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x6158u));                /* 0x050B60 move.w $6158(a5), d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x050B64 swap d0 */
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x050B66 clr.w d0 */
    if ((int32_t)r->d[2] <= (int32_t)r->d[0]) goto L_050B8E;           /* 0x050B68..0x050B6A cmp.l d0, d2 ; ble.b $50b8e */
    r->d[2] = r->d[0];                                                 /* 0x050B6C move.l d0, d2 */
    goto L_050B8E;                                                     /* 0x050B6E bra.b $50b8e */
L_050B70:
    if ((r->d[7] & 0x2u) != 0u) goto L_050B8E;                         /* 0x050B70..0x050B74 btst.b #$1, d7 ; bne.b $50b8e */
    r->d[1] = (uint32_t)(0u - r->d[1]);                                /* 0x050B76 neg.l d1 */
    if ((int32_t)r->d[0] >= (int32_t)r->d[1]) goto L_050B7E;           /* 0x050B78..0x050B7A cmp.l d1, d0 ; bge.b $50b7e */
    r->d[0] = r->d[1];                                                 /* 0x050B7C move.l d1, d0 */
L_050B7E:
    r->d[2] += r->d[0];                                                /* 0x050B7E add.l d0, d2 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x6156u));                /* 0x050B80 move.w $6156(a5), d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x050B84 swap d0 */
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x050B86 clr.w d0 */
    if ((int32_t)r->d[2] >= (int32_t)r->d[0]) goto L_050B8E;           /* 0x050B88..0x050B8A cmp.l d0, d2 ; bge.b $50b8e */
    r->d[2] = r->d[0];                                                 /* 0x050B8C move.l d0, d2 */
L_050B8E:
    r->d[0] = r->d[2];                                                 /* 0x050B8E move.l d2, d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x050B90 swap d0 */
    wr16(m, a5 + 0x616Au, (uint16_t)r->d[0]);                          /* 0x050B92 move.w d0, $616a(a5) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x050B96 swap d0 */
    wr32(m, a5 + 0x615Eu, r->d[0]);                                    /* 0x050B98 move.l d0, $615e(a5) */
    r->d[0] = (uint32_t)(r->d[0] << 3);                                /* 0x050B9C asl.l #$3, d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x050B9E swap d0 */
    r->d[0] = (uint32_t)((uint32_t)(uint16_t)0x145Du * (uint32_t)(uint16_t)r->d[0]); /* 0x050BA0 mulu.w #$145d, d0 */
    r->d[0] += r->d[0];                                                /* 0x050BA4 add.l d0, d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x050BA6 swap d0 */
    wr16(m, a5 + 0x6172u, (uint16_t)r->d[0]);                          /* 0x050BA8 move.w d0, $6172(a5) */
    if (rd8(m, a5 + 0x6174u) != 0u) goto L_050BE2;                     /* 0x050BAC..0x050BB0 tst.b $6174(a5) ; bne.b $50be2 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x8u));              /* 0x050BB2 move.w $8(a2), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[3] + 0x8u));              /* 0x050BB6 move.w $8(a3), d1 */
    if ((int16_t)r->d[0] >= (int16_t)r->d[1]) goto L_050BC0;           /* 0x050BBA..0x050BBC cmp.w d1, d0 ; bge.b $50bc0 */
    { const uint32_t t = r->d[1]; r->d[1] = r->d[0]; r->d[0] = t; }    /* 0x050BBE exg.l d1, d0 */
L_050BC0:
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 3));    /* 0x050BC0..0x050BC2 asr.w #$3, d0 ; bpl.b $50bc8 */
    if ((int16_t)r->d[0] >= 0) goto L_050BC8;
    r->d[0] = 0u;                                                      /* 0x050BC4 moveq #$0, d0 */
    goto L_050BD0;                                                     /* 0x050BC6 bra.b $50bd0 */
L_050BC8:
    if ((int16_t)r->d[0] <= 11) goto L_050BD0;                         /* 0x050BC8..0x050BCC cmpi.w #$b, d0 ; ble.b $50bd0 */
    r->d[0] = 0xBu;                                                    /* 0x050BCE moveq #$b, d0 */
L_050BD0:
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x050BD0 swap d0 */
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x050BD2 clr.w d0 */
    wr32(m, a5 + 0x6162u, r->d[0]);                                    /* 0x050BD4 move.l d0, $6162(a5) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x050BD8 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0028u)); /* 0x050BDA subi.w #$28, d0 */
    wr16(m, a5 + 0x616Eu, (uint16_t)r->d[0]);                          /* 0x050BDE move.w d0, $616e(a5) */
L_050BE2:
    wr16(m, a5 + 0x6168u, 0u);                                         /* 0x050BE2 clr.w $6168(a5) */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x6166u));                /* 0x050BE6..0x050BEA move.w $6166(a5), d1 ; beq.w $50c1a */
    if ((uint16_t)r->d[1] == 0u) goto L_050C1A;
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_050C1A;            /* 0x050BEE..0x050BF4 btst.b #$0, $13a9(a5) ; bne.w $50c1a */
    if ((int16_t)r->d[1] <= 5) goto L_050C00;                          /* 0x050BF8..0x050BFC cmpi.w #$5, d1 ; ble.b $50c00 */
    r->d[1] = 5u;                                                      /* 0x050BFE moveq #$5, d1 */
L_050C00:
    if ((int16_t)r->d[1] >= -5) goto L_050C08;                         /* 0x050C00..0x050C04 cmpi.w #$fffb, d1 ; bge.b $50c08 */
    r->d[1] = 0xFFFFFFFBu;                                             /* 0x050C06 moveq #$fb, d1 */
L_050C08:
    wr16(m, a5 + 0x6168u, (uint16_t)r->d[1]);                          /* 0x050C08 move.w d1, $6168(a5) */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x6166u));                /* 0x050C0C..0x050C10 move.w $6166(a5), d1 ; bmi.b $50c14 */
    if ((int16_t)r->d[1] < 0) goto L_050C14;
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0001u)); /* 0x050C12 subq.w #$1, d1 */
L_050C14:
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));   /* 0x050C14 neg.w d1 */
    wr16(m, a5 + 0x6166u, (uint16_t)r->d[1]);                          /* 0x050C16 move.w d1, $6166(a5) */
L_050C1A:
    goto L_050B34;                                                     /* 0x050C1A bra.w $50b34 */
}
