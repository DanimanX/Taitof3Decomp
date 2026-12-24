/* ROM 0x04FB94: color ramp of the floor lines, a task body */
#include "kk_auto.h"

/* ROM 0x000DCE: D0.w = cosine of the angle D0.b */
static int sKk_000DCE(const f3mem_t *m, f3regs_t *r)
{

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0xC0u); /* 0x000DCE addi.b #$c0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x000DD2 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00000DF6u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x000DD6 move.w $1e(a16, d0.w * 2), d0 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x000DDC rts  */
    return 0;
}


int Kk_04FB94(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0004FB94u: goto L_04FB94;
    case 0x0004FBE6u: goto L_04FBE6;
    case 0x0004FC66u: goto L_04FC66;
    default: goto L_04FB94;
    }

L_04FB94:
    r->d[7] = 0u;                                                      /* 0x04FB94 moveq #$0, d7 */
    r->d[4] = 0u;                                                      /* 0x04FB96 moveq #$0, d4 */
    r->a[2] = 0x00628000u;                                             /* 0x04FB98 lea.l $628000.l, a2 */
    r->a[3] = 0x0062A000u;                                             /* 0x04FB9E lea.l $62a000.l, a3 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x7EF8u));                /* 0x04FBA4 move.w -$7ef8(a5), d0 */
    r->a[2] += (uint32_t)(int32_t)(int16_t)r->d[0];                    /* 0x04FBA8 adda.w d0, a2 */
    r->a[3] += (uint32_t)(int32_t)(int16_t)r->d[0];                    /* 0x04FBAA adda.w d0, a3 */
    if (rd16(m, a5 + 0x5EA4u) != 0u) goto L_04FC5E;                    /* 0x04FBAC..0x04FBB0 tst.w $5ea4(a5) ; bne.w $4fc5e */
    r->d[0] = set_word(r->d[0], 0x003Fu);                              /* 0x04FBB4 move.w #$3f, d0 */
    r->d[1] = 0x5Fu;                                                   /* 0x04FBB8 moveq #$5f, d1 */
    r->a[0] = a5 + 0x5F0Au;                                            /* 0x04FBBA lea.l $5f0a(a5), a0 */
L_04FBBE:
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x04FBBE move.w d0, (a0)+ */
    r->a[0] += 2u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));             /* 0x04FBC0 dbra d1, $4fbbe */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_04FBBE;
L_04FBC4:
    push_long(m, r, 0x0004FBC8u);                                      /* 0x04FBC4 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x04FBC8 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0080u)); /* 0x04FBCC addi.w #$80, d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);                    /* 0x04FBD0 move.w d0, d2 */
    push_long(m, r, 0x0004FBD6u);                                      /* 0x04FBD2 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu)); /* 0x04FBD6 andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0003u)); /* 0x04FBDA addq.w #$3, d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[0]);                    /* 0x04FBDC move.w d0, d3 */
L_04FBDE:
    push_word(m, r, 0x0001u);                                          /* 0x04FBDE move.w #$1, -(a7) */
    push_long(m, r, 0x0004FBE6u);                                      /* 0x04FBE2 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04FBE6:
    r->a[7] += 2u;                                                     /* 0x04FBE6 addq.l #$2, a7 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                    /* 0x04FBE8 move.w d4, d5 */
    r->d[4] = set_word(r->d[4], rd16(m, a5 - 0x7EECu));                /* 0x04FBEA move.w -$7eec(a5), d4 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                       /* 0x04FBEE swap d4 */
    if ((int16_t)r->d[4] < 256) goto L_04FC16;                         /* 0x04FBF0..0x04FBF4 cmpi.w #$100, d4 ; blt.b $4fc16 */
    if ((int16_t)r->d[5] >= 256) goto L_04FBDE;                        /* 0x04FBF6..0x04FBFA cmpi.w #$100, d5 ; bge.b $4fbde */
    r->a[1] = r->a[2];                                                 /* 0x04FBFC movea.l a2, a1 */
    r->d[1] = set_word(r->d[1], 0x0080u);                              /* 0x04FBFE move.w #$80, d1 */
    r->d[0] = 0x5Fu;                                                   /* 0x04FC02 moveq #$5f, d0 */
    push_long(m, r, 0x0004FC08u);                                      /* 0x04FC04 jsr $2cce.w */
    if (Kk_002CCE(m, r) < 0) return -1;
    r->a[1] = r->a[3];                                                 /* 0x04FC08 movea.l a3, a1 */
    r->d[1] = set_word(r->d[1], 0x003Fu);                              /* 0x04FC0A move.w #$3f, d1 */
    r->d[0] = 0x5Fu;                                                   /* 0x04FC0E moveq #$5f, d0 */
    push_long(m, r, 0x0004FC14u);                                      /* 0x04FC10 jsr $2cce.w */
    if (Kk_002CCE(m, r) < 0) return -1;
    goto L_04FBDE;                                                     /* 0x04FC14 bra.b $4fbde */
L_04FC16:
    r->a[0] = a5 + 0x5FC8u;                                            /* 0x04FC16 lea.l $5fc8(a5), a0 */
    r->a[1] = a5 + 0x5FCAu;                                            /* 0x04FC1A lea.l $5fca(a5), a1 */
    r->d[6] = 0x5Eu;                                                   /* 0x04FC1E moveq #$5e, d6 */
L_04FC20:
    r->a[0] -= 2u;                                                     /* 0x04FC20 move.w -(a0), -(a1) */
    r->a[1] -= 2u;
    wr16(m, r->a[1], rd16(m, r->a[0]));
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));             /* 0x04FC22 dbra d6, $4fc20 */
    if ((uint16_t)r->d[6] != 0xFFFFu) goto L_04FC20;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                    /* 0x04FC26 move.w d7, d0 */
    push_long(m, r, 0x0004FC2Cu);                                      /* 0x04FC28 jsr $dce.w */
    if (sKk_000DCE(m, r) < 0) return -1;
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[2] * (int32_t)(int16_t)r->d[0]); /* 0x04FC2C muls.w d2, d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x04FC2E swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] ^ 0x003Fu)); /* 0x04FC30 eori.w #$3f, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x04FC34 move.w d0, (a0)+ */
    r->a[0] += 2u;
    if ((int16_t)r->d[5] < 256) goto L_04FC48;                         /* 0x04FC36..0x04FC3A cmpi.w #$100, d5 ; blt.b $4fc48 */
    r->a[1] = r->a[2];                                                 /* 0x04FC3C movea.l a2, a1 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x5EA6u));                /* 0x04FC3E move.w $5ea6(a5), d1 */
    r->d[0] = 0x5Fu;                                                   /* 0x04FC42 moveq #$5f, d0 */
    push_long(m, r, 0x0004FC48u);                                      /* 0x04FC44 jsr $2cce.w */
    if (Kk_002CCE(m, r) < 0) return -1;
L_04FC48:
    r->a[0] = a5 + 0x5F0Au + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u; /* 0x04FC48 lea.l $5f0a(a5, d4.w * 2), a0 */
    r->a[1] = r->a[3];                                                 /* 0x04FC4E movea.l a3, a1 */
    r->d[0] = 0x5Fu;                                                   /* 0x04FC50 moveq #$5f, d0 */
    push_long(m, r, 0x0004FC56u);                                      /* 0x04FC52 jsr $2c68.w */
    if (Kk_002C68(m, r) < 0) return -1;
    {                                                                  /* 0x04FC56..0x04FC58 add.b d3, d7 ; bcc.b $4fbde */
        const uint8_t s = (uint8_t)r->d[3], d = (uint8_t)r->d[7];
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | (uint8_t)(d + s);
        if ((uint8_t)(d + s) >= d) goto L_04FBDE;
    }
    goto L_04FBC4;                                                     /* 0x04FC5A bra.w $4fbc4 */
L_04FC5E:
    push_word(m, r, 0x0001u);                                          /* 0x04FC5E move.w #$1, -(a7) */
    push_long(m, r, 0x0004FC66u);                                      /* 0x04FC62 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04FC66:
    r->a[7] += 2u;                                                     /* 0x04FC66 addq.l #$2, a7 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                    /* 0x04FC68 move.w d4, d5 */
    r->d[4] = set_word(r->d[4], rd16(m, a5 - 0x7EECu));                /* 0x04FC6A move.w -$7eec(a5), d4 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                       /* 0x04FC6E swap d4 */
    if ((int16_t)r->d[4] < 256) goto L_04FC8A;                         /* 0x04FC70..0x04FC74 cmpi.w #$100, d4 ; blt.b $4fc8a */
    if ((int16_t)r->d[5] >= 256) goto L_04FC5E;                        /* 0x04FC76..0x04FC7A cmpi.w #$100, d5 ; bge.b $4fc5e */
    r->a[1] = r->a[2];                                                 /* 0x04FC7C movea.l a2, a1 */
    r->d[1] = set_word(r->d[1], 0x0080u);                              /* 0x04FC7E move.w #$80, d1 */
    r->d[0] = 0x5Fu;                                                   /* 0x04FC82 moveq #$5f, d0 */
    push_long(m, r, 0x0004FC88u);                                      /* 0x04FC84 jsr $2cce.w */
    if (Kk_002CCE(m, r) < 0) return -1;
    goto L_04FC5E;                                                     /* 0x04FC88 bra.b $4fc5e */
L_04FC8A:
    if ((int16_t)r->d[5] < 256) goto L_04FC5E;                         /* 0x04FC8A..0x04FC8E cmpi.w #$100, d5 ; blt.b $4fc5e */
    r->a[1] = r->a[2];                                                 /* 0x04FC90 movea.l a2, a1 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x5EA6u));                /* 0x04FC92 move.w $5ea6(a5), d1 */
    r->d[0] = 0x5Fu;                                                   /* 0x04FC96 moveq #$5f, d0 */
    push_long(m, r, 0x0004FC9Cu);                                      /* 0x04FC98 jsr $2cce.w */
    if (Kk_002CCE(m, r) < 0) return -1;
    goto L_04FC5E;                                                     /* 0x04FC9C bra.b $4fc5e */
}
