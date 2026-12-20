/* ROM 0x04FA7E: animate and scroll a parallax background layer by streaming strip entries from ROM tables across task frames. */
#include "kk_auto.h"

/* ROM 0x0481EE: compute scaled scroll step in D2 and D3 from D4 and flip flag at A5-0x7EFA. */
static int sKk_0481EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d2w, d3w;
    int32_t prod;

    r->d[0] = r->d[4];                                             /* 0x0481EE move.l d4,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x0481F0 swap d0 */
    d0w = (uint16_t)r->d[0];
    d2w = (uint16_t)r->d[2];
    d3w = (uint16_t)r->d[3];

    if (rd16(m, a5 - 0x7EFAu) != 0u) {                             /* 0x0481F2..0x0481F6 tst.w -$7efa(a5) ; beq.b $4821a */
        /* 0x0481F8 (no capture reaches it yet, not counted) */
        d3w = (uint16_t)(0u - d3w);
        d3w = (uint16_t)(d3w + 0x00E0u);
        d3w = (uint16_t)(d3w + d3w);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((r->d[1] & 0xFFu) - 0x80u);
        d1w = (uint16_t)((int16_t)r->d[1] << 8);
        r->d[1] = set_word(r->d[1], d1w);
        prod = (int32_t)(int16_t)d1w * (int32_t)(int16_t)d3w;
        r->d[3] = (uint32_t)prod;
        d2w = (uint16_t)(d2w - rd16(m, 0x000481DEu + (uint32_t)(int32_t)(int16_t)d0w * 2u));
        d2w = (uint16_t)(0u - d2w);
        d0w = (uint16_t)(r->d[4] & 0xFF00u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[2] = (uint32_t)d0w * (uint32_t)d2w;
        r->d[2] = 0u - r->d[2];
        r->a[7] += 4u;
        return 0;
    }

    d3w = (uint16_t)(0u - d3w);                                    /* 0x04821A neg.w d3 */
    d3w = (uint16_t)(d3w - 1u);                                    /* 0x04821C subq.w #$1,d3 */
    d3w = (uint16_t)(d3w + d3w);                                   /* 0x04821E add.w d3,d3 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);         /* 0x048220 move.b d4,d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((r->d[1] & 0xFFu) - 0x80u); /* 0x048222 subi.b #$80,d1 */
    d1w = (uint16_t)((int16_t)r->d[1] << 8);                       /* 0x048226 asl.w #$8,d1 */
    r->d[1] = set_word(r->d[1], d1w);
    prod = (int32_t)(int16_t)d1w * (int32_t)(int16_t)d3w;          /* 0x048228 muls.w d1,d3 */
    r->d[3] = (uint32_t)prod;
    d2w = (uint16_t)(d2w + rd16(m, 0x000481E6u + (uint32_t)(int32_t)(int16_t)d0w * 2u)); /* 0x04822A add.w $481e6(pc,d0.w*2),d2 */
    d0w = (uint16_t)(r->d[4] & 0xFF00u);                           /* 0x04822E..0x048230 move.w d4,d0 ; clr.b d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[2] = (uint32_t)d0w * (uint32_t)d2w;                       /* 0x048232 mulu.w d0,d2 */
    r->a[7] += 4u;                                                 /* 0x048234 rts */
    return 0;
}

int Kk_04FA7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d2w, d3w, d4w, d5w, d6w, d7w;

    switch (r->pc) {
    case 0x04FA7Eu: goto L_04FA7E;
    case 0x04FAEEu: goto L_04FAEE;
    default: return -1;
    }

L_04FA7E:
    r->d[2] = set_word(r->d[2], 0x00A0u);                          /* 0x04FA7E move.w #$a0,d2 */
    r->d[3] = 0u;                                                  /* 0x04FA82 moveq #$0,d3 */
    r->d[4] = 0u;                                                  /* 0x04FA84 moveq #$0,d4 */
    r->d[4] = set_word(r->d[4], rd16(m, a5 + 0x5EA6u));            /* 0x04FA86 move.w $5ea6(a5),d4 */
    push_long(m, r, 0x0004FA90u);                                  /* 0x04FA8A jsr $481ee.l */
    if (sKk_0481EE(m, r) < 0) {
        return -1;
    }
    r->a[1] = r->d[2];                                             /* 0x04FA90 movea.l d2,a1 */
    d7w = rd16(m, a5 + 0x5EA4u);                                   /* 0x04FA92 move.w $5ea4(a5),d7 */
    r->a[4] = rd32(m, 0x0004F80Cu + (uint32_t)(int32_t)(int16_t)d7w * 4u); /* 0x04FA96 movea.l $4f80c(pc,d7.w*4),a4 */
    d7w = rd16(m, 0x0004F72Cu + (uint32_t)(int32_t)(int16_t)d7w * 2u);     /* 0x04FA9C move.w $4f72c(pc,d7.w*2),d7 */
    r->d[7] = set_word(r->d[7], d7w);
    r->d[7] = (r->d[7] << 16) | (r->d[7] >> 16);                   /* 0x04FAA2 swap d7 */
    r->d[6] = 0u;                                                  /* 0x04FAA4 moveq #$0,d6 */
    r->d[4] = 0xFFFFFFFFu;                                         /* 0x04FAA6 moveq #$ff,d4 */
    r->d[7] = set_word(r->d[7], 0x0001u);                          /* 0x04FAA8 move.w #$1,d7 */
    r->d[5] = 0u;                                                  /* 0x04FAAC moveq #$0,d5 */
    r->a[2] = 0x00610308u;                                         /* 0x04FAAE lea.l $610308.l,a2 */

L_04FAB4:
    r->d[0] = rd32(m, a5 - 0x7EC4u);                               /* 0x04FAB4 move.l -$7ec4(a5),d0 */
    if (rd16(m, a5 - 0x7EECu) != 0x0100u) {                        /* 0x04FAB8..0x04FABE cmpi.w #$100,-$7eec(a5) ; beq.b $4fad6 */
        uint32_t d1 = r->d[0];                                     /* 0x04FAC0 move.l d0,d1 */
        d1 += r->a[1];                                             /* 0x04FAC2 add.l a1,d1 */
        wr32(m, a5 - 0x7EE4u, d1);                                 /* 0x04FAC4 move.l d1,-$7ee4(a5) */
        d1 = set_word(d1, rd16(m, a5 - 0x7ECCu));                  /* 0x04FAC8 move.w -$7ecc(a5),d1 */
        d1 = set_word(d1, (uint16_t)(d1 - 8u));                    /* 0x04FACC subq.w #$8,d1 */
        d1 = (d1 << 16) | (d1 >> 16);                              /* 0x04FACE swap d1 */
        d1 = set_word(d1, 0u);                                     /* 0x04FAD0 clr.w d1 */
        r->d[1] = d1;
        wr16(m, a5 - 0x7EECu, (uint16_t)d1);                       /* 0x04FAD2 move.w d1,-$7eec(a5) */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x04FAD6 swap d0 */
    d0w = (uint16_t)r->d[0];
    d1w = (uint16_t)r->d[5];                                       /* 0x04FAD8 move.w d5,d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[5] = set_word(r->d[5], d0w);                              /* 0x04FADA move.w d0,d5 */
    d7w = (uint16_t)(r->d[7] - 1u);                                /* 0x04FADC subq.w #$1,d7 */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w == 0u) {                                               /* 0x04FADE beq.b $4fb1c */
        goto L_04FB1C;
    }
    if ((int16_t)d0w > (int16_t)d1w) {                             /* 0x04FAE0..0x04FAE2 cmp.w d1,d0 ; bgt.b $4faf2 */
        /* 0x04FAF2 (no capture reaches it yet, not counted) */
        d0w = (uint16_t)(d0w + 0x014Fu);
        d1w = (uint16_t)(d1w + 0x014Fu);
        d0w = (uint16_t)((int16_t)d0w >> 5);
        d1w = (uint16_t)((int16_t)d1w >> 5);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        if (d0w == d1w) {
            goto L_04FAE6;
        }
        d1w = (uint16_t)(d1w + 1u);
        r->d[1] = set_word(r->d[1], d1w);
        {
            uint32_t tmp = r->d[0];
            r->d[0] = r->d[1];
            r->d[1] = tmp;
        }
        goto L_04FB3C;
    }
    if ((int16_t)d0w < (int16_t)d1w) {                             /* 0x04FAE4 blt.b $4fb08 */
        /* 0x04FB08 (no capture reaches it yet, not counted) */
        d0w = (uint16_t)(d0w - 0x0010u);
        d1w = (uint16_t)(d1w - 0x0010u);
        d0w = (uint16_t)((int16_t)d0w >> 5);
        d1w = (uint16_t)((int16_t)d1w >> 5);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        if (d0w == d1w) {
            goto L_04FAE6;
        }
        d1w = (uint16_t)(d1w + 1u);
        r->d[1] = set_word(r->d[1], d1w);
        goto L_04FB3C;
    }

L_04FAE6:
    push_word(m, r, 0x0001u);                                      /* 0x04FAE6 move.w #$1,-(a7) */
    push_long(m, r, 0x0004FAEEu);                                  /* 0x04FAEA jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04FAEE:
    r->a[7] += 2u;                                                 /* 0x04FAEE addq.l #$2,a7 */
    goto L_04FAB4;                                                 /* 0x04FAF0 bra.b $4fab4 */

L_04FB1C:
    d4w = (uint16_t)(r->d[4] + 1u);                                /* 0x04FB1C addq.w #$1,d4 */
    r->d[4] = set_word(r->d[4], d4w);
    d6w = rd16(m, r->a[4] + (uint32_t)(int32_t)(int16_t)d4w * 2u); /* 0x04FB1E move.w (a4,d4.w*2),d6 */
    if ((d6w & 0x8000u) != 0u) {                                   /* 0x04FB22 bpl.b $4fb2a */
        d4w = (uint16_t)(d4w + d6w);                               /* 0x04FB24 add.w d6,d4 */
        r->d[4] = set_word(r->d[4], d4w);
        d6w = rd16(m, r->a[4] + (uint32_t)(int32_t)(int16_t)d4w * 2u); /* 0x04FB26 move.w (a4,d4.w*2),d6 */
    }
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (d6w & 0xFFu);             /* 0x04FB2A move.b d6,d7 */
    d6w >>= 8;                                                     /* 0x04FB2C lsr.w #$8,d6 */
    r->d[6] = set_word(r->d[6], d6w);
    d1w = d0w;                                                     /* 0x04FB2E move.w d0,d1 */
    d0w = (uint16_t)(d0w - 0x0010u);                               /* 0x04FB30 subi.w #$10,d0 */
    d1w = (uint16_t)(d1w + 0x014Fu);                               /* 0x04FB34 addi.w #$14f,d1 */
    d0w = (uint16_t)((int16_t)d0w >> 5);                           /* 0x04FB38 asr.w #$5,d0 */
    d1w = (uint16_t)((int16_t)d1w >> 5);                           /* 0x04FB3A asr.w #$5,d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

L_04FB3C:
    d0w = (uint16_t)r->d[0];
    d1w = (uint16_t)r->d[1];
    d3w = 0x002Fu;                                                 /* 0x04FB3C move.w #$2f,d3 */
    r->d[3] = set_word(r->d[3], d3w);
    d2w = 0u;                                                      /* 0x04FB40 move.w #$0,d2 */
    r->d[2] = set_word(r->d[2], d2w);
    if (d1w > d3w) {                                               /* 0x04FB44..0x04FB46 cmp.w d3,d1 ; bls.b $4fb4a */
        d1w = d3w;                                                 /* 0x04FB48 move.w d3,d1 */
        r->d[1] = set_word(r->d[1], d1w);
    }
    d2w = 0u;                                                      /* 0x04FB4A moveq #$0,d2 */
    r->d[2] = 0u;
    if ((int16_t)d0w < (int16_t)d2w) {                             /* 0x04FB4C..0x04FB4E cmp.w d2,d0 ; bge.b $4fb52 */
        d0w = d2w;                                                 /* 0x04FB50 move.w d2,d0 */
        r->d[0] = set_word(r->d[0], d0w);
    }
    d2w = (uint16_t)(d1w - d0w);                                   /* 0x04FB52..0x04FB54 move.w d1,d2 ; sub.w d0,d2 */
    r->d[2] = set_word(r->d[2], d2w);
    if ((d2w & 0x8000u) != 0u) {                                   /* 0x04FB56 blt.b $4fae6 */
        goto L_04FAE6;
    }

    r->a[7] -= 8u;                                                 /* 0x04FB58 movem.l d5/a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[5]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    r->d[7] = (r->d[7] << 16) | (r->d[7] >> 16);                   /* 0x04FB5C swap d7 */
    r->a[6] = a5 + 0x5EAAu + (uint32_t)(int32_t)(int16_t)d1w * 2u; /* 0x04FB5E lea.l $5eaa(a5,d1.w*2),a6 */
    d5w = d1w;                                                     /* 0x04FB64 move.w d1,d5 */
    for (;;) {
        d5w &= 0x000Fu;                                            /* 0x04FB66 andi.w #$f,d5 */
        r->d[5] = set_word(r->d[5], d5w);
        r->a[6] -= 2u;                                             /* 0x04FB6A move.w -(a6),d0 */
        d0w = rd16(m, r->a[6]);
        r->d[0] = set_word(r->d[0], d0w);
        r->a[0] = rd32(m, 0x0004F730u + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x04FB6C movea.l $4f730(pc,d0.w*4),a0 */
        push_word(m, r, (uint16_t)r->d[7]);                        /* 0x04FB72 move.w d7,-(a7) */
        push_long(m, r, r->a[2] + (uint32_t)(int32_t)(int16_t)d5w * 8u); /* 0x04FB74 pea.l (a2,d5.w*8) */
        push_long(m, r, rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u)); /* 0x04FB78 pea.l ([a0,d6.w*4]) */
        push_long(m, r, 0x0004FB80u);                              /* 0x04FB7C jsr $3fbe.w */
        if (Kk_003FBE(m, r) < 0) {
            return -1;
        }
        r->a[7] += 10u;                                            /* 0x04FB80 lea.l $a(a7),a7 */
        d5w = (uint16_t)(r->d[5] - 1u);                            /* 0x04FB84 subq.w #$1,d5 */
        r->d[5] = set_word(r->d[5], d5w);
        d2w = (uint16_t)(r->d[2] - 1u);                            /* 0x04FB86 dbra d2,$4fb66 */
        r->d[2] = set_word(r->d[2], d2w);
        if (d2w == 0xFFFFu) {
            break;
        }
    }
    r->d[7] = (r->d[7] << 16) | (r->d[7] >> 16);                   /* 0x04FB8A swap d7 */
    r->d[5] = rd32(m, r->a[7] + 0u);                               /* 0x04FB8C movem.l (a7)+,d5/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    goto L_04FAE6;                                                 /* 0x04FB90 bra.w $4fae6 */
}
