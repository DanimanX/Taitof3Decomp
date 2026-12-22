/* ROM 0x04FA7E: scroll of the stage and drawing of the tile columns that come in, a task body */
#include "kk_auto.h"

/* ROM 0x0481EE: clear the tile columns of the stage map */
static int sKk_0481EE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->d[0] = r->d[4];                                                 /* 0x0481EE move.l d4, d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x0481F0 swap d0 */
    if (rd16(m, a5 - 0x7EFAu) == 0u) goto L_04821A;                    /* 0x0481F2..0x0481F6 tst.w -$7efa(a5) ; beq.b $4821a */
    r->d[3] = set_word(r->d[3], (uint16_t)(0u - (uint16_t)r->d[3]));   /* 0x0481F8 neg.w d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x00E0u)); /* 0x0481FA addi.w #$e0, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x0481FE add.w d3, d3 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[4];              /* 0x048200 move.b d4, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] - 0x80u); /* 0x048202 subi.b #$80, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 8));   /* 0x048206 asl.w #$8, d1 */
    r->d[3] = (uint32_t)((int32_t)(int16_t)r->d[1] * (int32_t)(int16_t)r->d[3]); /* 0x048208 muls.w d1, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, 0x000481DEu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u))); /* 0x04820A sub.w $481de(pc, d0.w), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(0u - (uint16_t)r->d[2]));   /* 0x04820E neg.w d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]);                    /* 0x048210 move.w d4, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0u;                            /* 0x048212 clr.b d0 */
    r->d[2] = (uint32_t)((uint32_t)(uint16_t)((uint16_t)r->d[0]) * (uint32_t)(uint16_t)r->d[2]); /* 0x048214 mulu.w d0, d2 */
    r->d[2] = (uint32_t)(0u - r->d[2]);                                /* 0x048216 neg.l d2 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x048218 rts  */
    return 0;
L_04821A:
    r->d[3] = set_word(r->d[3], (uint16_t)(0u - (uint16_t)r->d[3]));   /* 0x04821A neg.w d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - 0x0001u)); /* 0x04821C subq.w #$1, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x04821E add.w d3, d3 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[4];              /* 0x048220 move.b d4, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] - 0x80u); /* 0x048222 subi.b #$80, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 8));   /* 0x048226 asl.w #$8, d1 */
    r->d[3] = (uint32_t)((int32_t)(int16_t)r->d[1] * (int32_t)(int16_t)r->d[3]); /* 0x048228 muls.w d1, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, 0x000481E6u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u))); /* 0x04822A add.w $481e6(pc, d0.w), d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]);                    /* 0x04822E move.w d4, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0u;                            /* 0x048230 clr.b d0 */
    r->d[2] = (uint32_t)((uint32_t)(uint16_t)((uint16_t)r->d[0]) * (uint32_t)(uint16_t)r->d[2]); /* 0x048232 mulu.w d0, d2 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x048234 rts  */
    return 0;
}


int Kk_04FA7E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0004FA7Eu: goto L_04FA7E;
    case 0x0004FAEEu: goto L_04FAEE;
    case 0x0004FAD6u: goto L_04FAD6;
    case 0x0004FAF2u: goto L_04FAF2;
    case 0x0004FB08u: goto L_04FB08;
    case 0x0004FB1Cu: goto L_04FB1C;
    default: goto L_04FA7E;
    }

L_04FA7E:
    r->d[2] = set_word(r->d[2], 0x00A0u);                              /* 0x04FA7E move.w #$a0, d2 */
    r->d[3] = 0u;                                                      /* 0x04FA82 moveq #$0, d3 */
    r->d[4] = 0u;                                                      /* 0x04FA84 moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], rd16(m, a5 + 0x5EA6u));                /* 0x04FA86 move.w $5ea6(a5), d4 */
    push_long(m, r, 0x0004FA90u);                                      /* 0x04FA8A jsr $481ee.l */
    if (sKk_0481EE(m, r) < 0) return -1;
    r->a[1] = r->d[2];                                                 /* 0x04FA90 movea.l d2, a1 */
    r->d[7] = set_word(r->d[7], rd16(m, a5 + 0x5EA4u));                /* 0x04FA92 move.w $5ea4(a5), d7 */
    r->a[4] = rd32(m, 0x0004F80Cu + (uint32_t)(int32_t)(int16_t)r->d[7] * 4u); /* 0x04FA96 movea.l $fd74(a16, d7.w * 4), a4 */
    r->d[7] = set_word(r->d[7], rd16(m, 0x0004F72Cu + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u)); /* 0x04FA9C move.w $fc8e(a16, d7.w * 2), d7 */
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                       /* 0x04FAA2 swap d7 */
    r->d[6] = 0u;                                                      /* 0x04FAA4 moveq #$0, d6 */
    r->d[4] = 0xFFFFFFFFu;                                             /* 0x04FAA6 moveq #$ff, d4 */
    r->d[7] = set_word(r->d[7], 0x0001u);                              /* 0x04FAA8 move.w #$1, d7 */
    r->d[5] = 0u;                                                      /* 0x04FAAC moveq #$0, d5 */
    r->a[2] = 0x00610308u;                                             /* 0x04FAAE lea.l $610308.l, a2 */
L_04FAB4:
    r->d[0] = rd32(m, a5 - 0x7EC4u);                                   /* 0x04FAB4 move.l -$7ec4(a5), d0 */
    if (rd16(m, a5 - 0x7EECu) == 0x0100u) goto L_04FAD6;               /* 0x04FAB8..0x04FABE cmpi.w #$100, -$7eec(a5) ; beq.b $4fad6 */
    r->d[1] = r->d[0];                                                 /* 0x04FAC0 move.l d0, d1 */
    r->d[1] += r->a[1];                                                /* 0x04FAC2 add.l a1, d1 */
    wr32(m, a5 - 0x7EE4u, r->d[1]);                                    /* 0x04FAC4 move.l d1, -$7ee4(a5) */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x7ECCu));                /* 0x04FAC8 move.w -$7ecc(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0008u)); /* 0x04FACC subq.w #$8, d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                       /* 0x04FACE swap d1 */
    r->d[1] = set_word(r->d[1], 0u);                                   /* 0x04FAD0 clr.w d1 */
    wr16(m, a5 - 0x7EECu, (uint16_t)r->d[1]);                          /* 0x04FAD2 move.w d1, -$7eec(a5) */
L_04FAD6:
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x04FAD6 swap d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[5]);                    /* 0x04FAD8 move.w d5, d1 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[0]);                    /* 0x04FADA move.w d0, d5 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0001u)); /* 0x04FADC..0x04FADE subq.w #$1, d7 ; beq.b $4fb1c */
    if ((uint16_t)r->d[7] == 0u) goto L_04FB1C;
    if ((int16_t)r->d[0] > (int16_t)r->d[1]) goto L_04FAF2;            /* 0x04FAE0..0x04FAE2 cmp.w d1, d0 ; bgt.b $4faf2 */
    if ((int16_t)r->d[0] < (int16_t)r->d[1]) goto L_04FB08;            /* 0x04FAE4 blt.b $4fb08 */
L_04FAE6:
    push_word(m, r, 0x0001u);                                          /* 0x04FAE6 move.w #$1, -(a7) */
    push_long(m, r, 0x0004FAEEu);                                      /* 0x04FAEA jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04FAEE:
    r->a[7] += 2u;                                                     /* 0x04FAEE addq.l #$2, a7 */
    goto L_04FAB4;                                                     /* 0x04FAF0 bra.b $4fab4 */
L_04FAF2:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x014Fu)); /* 0x04FAF2 addi.w #$14f, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x014Fu)); /* 0x04FAF6 addi.w #$14f, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 5));    /* 0x04FAFA asr.w #$5, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 5));    /* 0x04FAFC asr.w #$5, d1 */
    if ((uint16_t)r->d[0] == (uint16_t)r->d[1]) goto L_04FAE6;         /* 0x04FAFE..0x04FB00 cmp.w d1, d0 ; beq.b $4fae6 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0001u)); /* 0x04FB02 addq.w #$1, d1 */
    { const uint32_t t = r->d[0]; r->d[0] = r->d[1]; r->d[1] = t; }    /* 0x04FB04 exg.l d0, d1 */
    goto L_04FB3C;                                                     /* 0x04FB06 bra.b $4fb3c */
L_04FB08:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0010u)); /* 0x04FB08 subi.w #$10, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0010u)); /* 0x04FB0C subi.w #$10, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 5));    /* 0x04FB10 asr.w #$5, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 5));    /* 0x04FB12 asr.w #$5, d1 */
    if ((uint16_t)r->d[0] == (uint16_t)r->d[1]) goto L_04FAE6;         /* 0x04FB14..0x04FB16 cmp.w d1, d0 ; beq.b $4fae6 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0001u)); /* 0x04FB18 addq.w #$1, d1 */
    goto L_04FB3C;                                                     /* 0x04FB1A bra.b $4fb3c */
L_04FB1C:
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + 0x0001u)); /* 0x04FB1C addq.w #$1, d4 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u)); /* 0x04FB1E..0x04FB22 move.w (a4, d4.w * 2), d6 ; bpl.b $4fb2a */
    if ((int16_t)r->d[6] >= 0) goto L_04FB2A;
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + (uint16_t)r->d[6])); /* 0x04FB24 add.w d6, d4 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u)); /* 0x04FB26 move.w (a4, d4.w * 2), d6 */
L_04FB2A:
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (uint8_t)r->d[6];              /* 0x04FB2A move.b d6, d7 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] >> 8));   /* 0x04FB2C lsr.w #$8, d6 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x04FB2E move.w d0, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0010u)); /* 0x04FB30 subi.w #$10, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x014Fu)); /* 0x04FB34 addi.w #$14f, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 5));    /* 0x04FB38 asr.w #$5, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 5));    /* 0x04FB3A asr.w #$5, d1 */
L_04FB3C:
    r->d[3] = set_word(r->d[3], 0x002Fu);                              /* 0x04FB3C move.w #$2f, d3 */
    r->d[2] = set_word(r->d[2], 0x0000u);                              /* 0x04FB40 move.w #$0, d2 */
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[3]) goto L_04FB4A;         /* 0x04FB44..0x04FB46 cmp.w d3, d1 ; bls.b $4fb4a */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);                    /* 0x04FB48 move.w d3, d1 */
L_04FB4A:
    r->d[2] = 0u;                                                      /* 0x04FB4A moveq #$0, d2 */
    if ((int16_t)r->d[0] >= (int16_t)r->d[2]) goto L_04FB52;           /* 0x04FB4C..0x04FB4E cmp.w d2, d0 ; bge.b $4fb52 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                    /* 0x04FB50 move.w d2, d0 */
L_04FB52:
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[1]);                    /* 0x04FB52 move.w d1, d2 */
    {                                                                  /* 0x04FB54..0x04FB56 sub.w d0, d2 ; blt.b $4fae6 */
        const uint16_t s = (uint16_t)r->d[0], d = (uint16_t)r->d[2];
        r->d[2] = set_word(r->d[2], (uint16_t)(d - s));
        if ((int16_t)d < (int16_t)s) goto L_04FAE6;
    }
    push_long(m, r, r->a[1]);                                          /* 0x04FB58 movem.l d5/a1, -(a7) */
    push_long(m, r, r->d[5]);
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                       /* 0x04FB5C swap d7 */
    r->a[6] = a5 + 0x5EAAu + (uint32_t)(int32_t)(int16_t)r->d[1] * 2u; /* 0x04FB5E lea.l $5eaa(a5, d1.w * 2), a6 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[1]);                    /* 0x04FB64 move.w d1, d5 */
L_04FB66:
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] & 0x000Fu)); /* 0x04FB66 andi.w #$f, d5 */
    r->a[6] -= 2u;                                                     /* 0x04FB6A move.w -(a6), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6]));
    r->a[0] = rd32(m, 0x0004F730u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x04FB6C movea.l $fbc2(a16, d0.w * 4), a0 */
    push_word(m, r, (uint16_t)r->d[7]);                                /* 0x04FB72 move.w d7, -(a7) */
    push_long(m, r, r->a[2] + (uint32_t)(int32_t)(int16_t)r->d[5] * 8u); /* 0x04FB74 pea.l (a2, d5.w * 8) */
    push_long(m, r, rd32(m, r->a[0] + 0x0u + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u) + 0x0u); /* 0x04FB78 pea.l ([a0, d6.w * 4]) */
    push_long(m, r, 0x0004FB80u);                                      /* 0x04FB7C jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x04FB80 lea.l $a(a7), a7 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] - 0x0001u)); /* 0x04FB84 subq.w #$1, d5 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));             /* 0x04FB86 dbra d2, $4fb66 */
    if ((uint16_t)r->d[2] != 0xFFFFu) goto L_04FB66;
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                       /* 0x04FB8A swap d7 */
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x04FB8C movem.l (a7)+, d5/a1 */
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    goto L_04FAE6;                                                     /* 0x04FB90 bra.w $4fae6 */
}
