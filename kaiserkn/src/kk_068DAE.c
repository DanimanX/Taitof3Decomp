/* ROM 0x068DAE: task segment: pick random offset D5, draw two sprite animations (0x0A007F, 0x030078) via 0x05FB8A with offset at A5+0x677E/0x6782, yield 1 frame, loop via Kk_068E3C, then exit via 0x000CFE. */
#include "kk_auto.h"

/* 0x001FF4: call Kk_001FFA twice to produce a 32-bit random value in D0. */
static int sKk_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00001FF8u);                                  /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* 0x001FFA..0x00200C */
}

/* 0x05FB8A: advance animation descriptor selected by D0[23:16] and submit sprite via Kk_003E3C. */
static int sKk_05FB8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp_save, a0, a1, a2;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2;
    uint16_t frame;

    if (rd8(m, a5 + 0x67C2u) == 0x44u) {                           /* 0x05FB8A..0x05FB90 */
        r->a[7] += 4u;                                             /* 0x05FC46 rts */
        return 0;
    }
    /* 0x05FB94 movem.l d0-d7/a0-a4, -(a7) */
    sp_save = r->a[7];
    r->a[7] = sp_save - 52u;
    for (int i = 0; i < 8; i++)
        wr32(m, r->a[7] + (uint32_t)(i * 4), r->d[i]);
    for (int i = 0; i < 5; i++)
        wr32(m, r->a[7] + (uint32_t)(32 + i * 4), r->a[i]);

    d2 = (d0 >> 16) & 0x00FFu;                                     /* 0x05FB98..0x05FB9C */
    d2 = (d2 << 2) & 0xFFFFu;                                      /* 0x05FBA0..0x05FBA2 */
    a0 = rd32(m, 0x0005F884u + (uint32_t)(int16_t)d2);             /* 0x05FBA4..0x05FBAA */
    wr8(m, a0 + 0x0Eu, (uint8_t)d1);                               /* 0x05FBAC move.b d1, $e(a0) */
    frame = rd16(m, a0 + 4u);                                      /* 0x05FBB0 move.w $4(a0), d1 */
    a1 = rd32(m, a0);                                              /* 0x05FBB4 movea.l (a0), a1 */
    if ((int16_t)frame >= (int16_t)rd16(m, a1)) {                  /* 0x05FBB6..0x05FBB8 */
        int adv = 1;
        if ((int8_t)rd8(m, a0 + 0x0Eu) >= 0) {                     /* 0x05FBC0..0x05FBC4 */
            if (rd8(m, a0 + 0x0Fu) == rd8(m, a0 + 0x0Eu))          /* 0x05FBC8..0x05FBD2 */
                adv = 0;
        }
        if (adv) {
            uint32_t p = rd32(m, a0 + 6u) + 2u;                    /* 0x05FBD6 addq.l #$2, $6(a0) */
            wr32(m, a0 + 6u, p);
            wr8(m, a0 + 0x0Fu, (uint8_t)(rd8(m, a0 + 0x0Fu) + 1u)); /* 0x05FBDA */
            a2 = p;                                                /* 0x05FBDE */
            if ((int16_t)rd16(m, a2) < 0) {                        /* 0x05FBE2..0x05FBE4 */
                if ((int32_t)d0 < 0) {                             /* 0x05FBE8..0x05FBEA */
                    wr32(m, a0 + 6u, p - 2u);                      /* 0x05FBEE */
                    wr8(m, a0 + 0x0Fu, (uint8_t)(rd8(m, a0 + 0x0Fu) - 1u)); /* 0x05FBF2 */
                } else {
                    wr32(m, a0 + 6u, rd32(m, a0 + 0x0Au));         /* 0x05FBFA */
                    wr8(m, a0 + 0x0Fu, 0u);                        /* 0x05FC00 */
                }
            }
            wr16(m, a0 + 4u, 0u);                                  /* 0x05FC0A */
        }
    }
    a2 = rd32(m, a0 + 6u);                                         /* 0x05FC10 */
    if (rd16(m, a2) != 0u) {                                       /* 0x05FC14..0x05FC16 */
        r->d[0] = set_word(d0, rd16(m, a2));                       /* 0x05FC1A */
        r->d[2] = set_word(d2, (uint16_t)(rd16(m, a1 + 2u) + rd16(m, a5 + 0x677Eu))); /* 0x05FC1C, 0x05FC24 */
        r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a1 + 4u) + rd16(m, a5 + 0x6782u))); /* 0x05FC20, 0x05FC28 */
        r->d[5] = set_word(r->d[5], rd16(m, a1 + 6u));             /* 0x05FC2C */
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2;
        push_long(m, r, a0);                                       /* 0x05FC30 movem.l a0, -(a7) */
        push_long(m, r, 0x0005FC3Au);                              /* 0x05FC34 jsr $3e3c.l */
        if (Kk_003E3C(m, r) < 0)
            return -1;
        a0 = rd32(m, r->a[7]);                                     /* 0x05FC3A movem.l (a7)+, a0 */
        r->a[7] += 4u;
    }
    wr16(m, a0 + 4u, (uint16_t)(rd16(m, a0 + 4u) + 1u));           /* 0x05FC3E addq.w #$1, $4(a0) */

    for (int i = 0; i < 8; i++)                                    /* 0x05FC42 movem.l (a7)+, d0-d7/a0-a4 */
        r->d[i] = rd32(m, r->a[7] + (uint32_t)(i * 4));
    for (int i = 0; i < 5; i++)
        r->a[i] = rd32(m, r->a[7] + (uint32_t)(32 + i * 4));
    r->a[7] = sp_save + 4u;                                        /* 0x05FC46 rts */
    return 0;
}

int Kk_068DAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x068DAEu: goto L_068DAE;
    case 0x068E2Eu: goto L_068E2E;
    default: return -1;
    }

L_068DAE:
    r->d[7] = 0x000A007Fu;                                         /* 0x068DAE move.l #$a007f, d7 */
    r->d[6] = 0x00030078u;                                         /* 0x068DB4 move.l #$30078, d6 */
    push_long(m, r, r->d[7]);                                      /* 0x068DBA movem.l d7, -(a7) */
    push_long(m, r, r->d[6]);                                      /* 0x068DBE movem.l d6, -(a7) */
    do {
        push_long(m, r, 0x00068DC8u);                              /* 0x068DC2 jsr $1ff4.l */
        if (sKk_001FF4(m, r) < 0)
            return -1;
    } while (r->d[0] == 0u);                                       /* 0x068DC8 beq.b $68dc2 */
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 3u) << 3));  /* 0x068DCA..0x068DCE */
    push_long(m, r, r->d[0]);                                      /* 0x068DD0 movem.l d0, -(a7) */
    push_long(m, r, 0x00068DDAu);                                  /* 0x068DD4 jsr $1ff4.l */
    if (sKk_001FF4(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                    /* 0x068DDA movem.l (a7)+, d5 */
    r->a[7] += 4u;
    if ((r->d[0] & 1u) != 0u)                                      /* 0x068DDE..0x068DE2 */
        r->d[5] = (uint32_t)(-(int32_t)r->d[5]);                   /* 0x068DE4 neg.l d5 */
    r->d[7] = rd32(m, r->a[7]);                                    /* 0x068DE6 movem.l (a7)+, d7 */
    r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]);                                    /* 0x068DEA movem.l (a7)+, d6 */
    r->a[7] += 4u;
    r->d[4] = 0x0000FFFFu;                                         /* 0x068DEE move.l #$ffff, d4 */

L_068DF4:
    push_long(m, r, r->d[5]);                                      /* 0x068DF4 movem.l d4-d5, -(a7) */
    push_long(m, r, r->d[4]);
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[5]);                      /* 0x068DF8 move.w d5, $677e(a5) */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[5]);                      /* 0x068DFC move.w d5, $6782(a5) */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                   /* 0x068E00 swap d4 */
    r->d[0] = r->d[7];                                             /* 0x068E02 move.l d7, d0 */
    r->d[1] = set_word(r->d[1], 8u);                               /* 0x068E04 move.w #$8, d1 */
    push_long(m, r, 0x00068E0Eu);                                  /* 0x068E08 jsr $5fb8a.l */
    if (sKk_05FB8A(m, r) < 0)
        return -1;
    r->d[0] = r->d[6];                                             /* 0x068E0E move.l d6, d0 */
    push_long(m, r, 0x00068E16u);                                  /* 0x068E10 jsr $5fb8a.l */
    if (sKk_05FB8A(m, r) < 0)
        return -1;
    r->d[4] = rd32(m, r->a[7]);                                    /* 0x068E16 movem.l (a7)+, d4-d5 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    wr16(m, a5 + 0x677Eu, 0u);                                     /* 0x068E1A move.w #$0, $677e(a5) */
    wr16(m, a5 + 0x6782u, 0u);                                     /* 0x068E20 move.w #$0, $6782(a5) */
    push_word(m, r, 1u);                                           /* 0x068E26 move.w #$1, -(a7) */
    push_long(m, r, 0x00068E2Eu);                                  /* 0x068E2A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_068E2E:
    r->a[7] += 2u;                                                 /* 0x068E2E addq.l #$2, a7 */
    push_long(m, r, 0x00068E34u);                                  /* 0x068E30 jsr $68e3c(pc) */
    if (Kk_068E3C(m, r) < 0)
        return -1;
    if (r->d[4] != 0u)                                             /* 0x068E34 bne.w $68df4 */
        goto L_068DF4;
    push_long(m, r, 0x00068E3Cu);                                  /* 0x068E38 jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                                /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                     /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x000A92u;                                             /* 0x000D08 bra.w $a92 */
    return 0;
}
