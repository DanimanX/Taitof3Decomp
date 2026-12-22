/* ROM 0x01ECE6: initialize fighter action 0x49 (zero velocity/counters, load script via 0x0066D0), yield via 0x0066DE until A4+6 is nonzero, play SFX 0x68, set X velocity from 0x01ECD4[0] and frame count from 0x01ECE0[0], play SFX 0xAB, then exit to 0x005A74/0x005D4A or yield via 0x0066DE. */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_01ECE6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01ED3Au: goto L_01ED3A;
    case 0x01EDA8u: goto L_01EDA8;
    default: goto L_01ECE6;
    }
L_01ECE6:
    r->d[7] = 0x0u;                                                    /* 0x01ECE6 moveq #$0, d7 */
    wr16(m, a2 + 0x5Au, 0x0049u);                                      /* 0x01ECE8..0x01ECEE move.w #$49, $5a(a2) ; bra.b $1ed02 */
    goto L_01ED02;
L_01ED02:
    push_long(m, r, 0x01ED06u);                                        /* 0x01ED02 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01ED06 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01ED0A clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01ED0E clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01ED12 clr.l $40(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01ED16 clr.w $54(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x01ED1A clr.w $9a(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01ED1E clr.w $62(a2) */
    wr16(m, a2 + 0x5Cu, 0x0008u);                                      /* 0x01ED22 move.w #$8, $5c(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01ED28 move.w #$b, $10(a2) */
    push_long(m, r, 0x01ED32u);                                        /* 0x01ED2E jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_01ED32:
    if (rd8(m, r->a[4] + 0x06u) != 0u) goto L_01ED3C;                  /* 0x01ED32..0x01ED36 tst.b $6(a4) ; bne.b $1ed3c */
    push_long(m, r, 0x01ED3Au);                                        /* 0x01ED38 bsr.b $1edaa ; 0x01EDAA jmp $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_01ED3A:
    goto L_01ED32;                                                     /* 0x01ED3A bra.b $1ed32 */
L_01ED3C:
    if (play_sound(m, r, 0x68u, 0x01ED4Au) < 0) return -1;             /* 0x01ED3C..0x01ED4A jsr $7c16.l, sound 0x68 */
    r->a[4] += 0x1Au;                                                  /* 0x01ED4E lea.l $1a(a4), a4 */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01ED52 clr.w $62(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x01ED56 bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x08u, 0x0010u);                                      /* 0x01ED5C move.w #$10, $8(a2) */
    r->d[0] = rd32(m, 0x01ECD4u + (uint32_t)((int32_t)(int16_t)r->d[7] * 4)); /* 0x01ED62 move.l $ff70(a16, d7.w * 4), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01ED72;             /* 0x01ED68..0x01ED6E btst.b #$0, $c(a2) ; bne.b $1ed72 */
    r->d[0] = 0u - r->d[0];                                            /* 0x01ED70 neg.l d0 */
L_01ED72:
    wr32(m, a2 + 0x34u, r->d[0]);                                      /* 0x01ED72 move.l d0, $34(a2) */
    r->d[7] = set_word(r->d[7], rd16(m, 0x01ECE0u + (uint32_t)((int32_t)(int16_t)r->d[7] * 2))); /* 0x01ED76 move.w $ff68(a16, d7.w * 2), d7 */
L_01ED7C:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                    /* 0x01ED7C move.w d7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x01ED7E andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_01ED96;                        /* 0x01ED82 bne.b $1ed96 */
    if (play_sound(m, r, 0xABu, 0x01ED92u) < 0) return -1;             /* 0x01ED84..0x01ED92 jsr $7c16.l, sound 0xAB */
L_01ED96:
    if (rd16(m, a2 + 0x54u) != 0u) goto L_01EDB6;                      /* 0x01ED96..0x01ED9A tst.w $54(a2) ; bne.b $1edb6 */
    if (rd8(m, r->a[5] + 0x6175u) != 0u) goto L_01EDAE;                /* 0x01ED9C..0x01EDA0 tst.b $6175(a5) ; bne.b $1edae */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0001u)); /* 0x01EDA2 subq.w #$1, d7 */
    if ((int16_t)(uint16_t)r->d[7] < 0) goto L_01EDAE;                 /* 0x01EDA4 bmi.b $1edae */
    push_long(m, r, 0x01EDA8u);                                        /* 0x01EDA6 bsr.b $1edaa ; 0x01EDAA jmp $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_01EDA8:
    goto L_01ED7C;                                                     /* 0x01EDA8 bra.b $1ed7c */
L_01EDAE:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01EDAE..0x01EDB2 clr.w $5c(a2) ; jmp $5a74.w */
    r->pc = 0x005A74u; return 0;
L_01EDB6:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01EDB6..0x01EDBA clr.w $5c(a2) ; jmp $5d4a.w */
    r->pc = 0x005D4Au; return 0;
}
