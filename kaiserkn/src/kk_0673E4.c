/* ROM 0x0673E4: spawn and step one of three random foreground effects via PRNG 0x001FF4, motion helper 0x05DE70, and sprite anim 0x05FB48/0x05FB8A. */
#include "kk_auto.h"

/* ROM 0x001FF4: advance 16-bit PRNG state at A5-0x1E40 twice (high and low words of D0). */
static void sKk_001FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, 0x00001FF8u);                                  /* 0x001FF4 jsr $1ffa(pc) */
    d0w = rd16(m, a5 - 0x1E40u);                                   /* 0x001FFA move.w -$1e40(a5), d0 */
    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630, d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553, d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #$2, d0 */
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0, -$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x001FF8 swap d0 */
    d0w = rd16(m, a5 - 0x1E40u);                                   /* 0x001FFA move.w -$1e40(a5), d0 */
    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630, d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553, d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #$2, d0 */
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0, -$1e40(a5) */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

/* ROM 0x05FB8A: advance and draw animated UI/HUD sprite slot indexed by D0[23:16]. */
static int sKk_05FB8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, a0, a1, a2;
    uint16_t d1w, d2w;
    int16_t w;

    if (rd8(m, a5 + 0x67C2u) == 0x44u) {                           /* 0x05FB8A..0x05FB90 cmpi.b #$44,$67c2(a5) ; beq.w $5fc46 */
        r->a[7] += 4u;                                             /* 0x05FC46 rts */
        return 0;
    }

    sp = r->a[7] - 52u;                                            /* 0x05FB94 movem.l d0-d7/a0-a4,-(a7) */
    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->d[2]);
    wr32(m, sp + 12u, r->d[3]);
    wr32(m, sp + 16u, r->d[4]);
    wr32(m, sp + 20u, r->d[5]);
    wr32(m, sp + 24u, r->d[6]);
    wr32(m, sp + 28u, r->d[7]);
    wr32(m, sp + 32u, r->a[0]);
    wr32(m, sp + 36u, r->a[1]);
    wr32(m, sp + 40u, r->a[2]);
    wr32(m, sp + 44u, r->a[3]);
    wr32(m, sp + 48u, r->a[4]);

    d2w = (uint16_t)(((r->d[0] >> 16) & 0xFFu) * 4u);              /* 0x05FB98..0x05FBA2 */
    a0 = rd32(m, 0x0005F884u + (uint32_t)(int32_t)(int16_t)d2w);   /* 0x05FBA4..0x05FBAA */
    r->a[0] = a0;
    wr8(m, a0 + 0x0Eu, (uint8_t)r->d[1]);                          /* 0x05FBAC move.b d1,$e(a0) */
    d1w = rd16(m, a0 + 4u);                                        /* 0x05FBB0 move.w $4(a0),d1 */
    a1 = rd32(m, a0);                                              /* 0x05FBB4 movea.l (a0),a1 */
    r->a[1] = a1;

    if ((int16_t)d1w >= (int16_t)rd16(m, a1)) {                    /* 0x05FBB6..0x05FBBC */
        /* 0x05FBC0 (not run in this copy, not counted here: validated in another file) */
        if ((int8_t)rd8(m, a0 + 0x0Eu) < 0 ||
            rd8(m, a0 + 0x0Fu) != rd8(m, a0 + 0x0Eu)) {
            uint32_t cur = rd32(m, a0 + 6u) + 2u;
            uint8_t step = (uint8_t)(rd8(m, a0 + 0x0Fu) + 1u);
            wr32(m, a0 + 6u, cur);
            wr8(m, a0 + 0x0Fu, step);
            a2 = cur;
            if ((int16_t)rd16(m, a2) < 0) {
                if ((int32_t)r->d[0] < 0) {
                    wr32(m, a0 + 6u, cur - 2u);
                    wr8(m, a0 + 0x0Fu, (uint8_t)(step - 1u));
                } else {
                    wr32(m, a0 + 6u, rd32(m, a0 + 0x0Au));
                    wr8(m, a0 + 0x0Fu, 0u);
                }
            }
            wr16(m, a0 + 4u, 0u);
        }
    }

    a2 = rd32(m, a0 + 6u);                                         /* 0x05FC10 movea.l $6(a0),a2 */
    w = (int16_t)rd16(m, a2);
    if (w != 0) {                                                  /* 0x05FC14..0x05FC16 */
        r->d[0] = set_word(r->d[0], (uint16_t)w);                  /* 0x05FC1A */
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a1 + 2u) + rd16(m, a5 + 0x677Eu))); /* 0x05FC1C..0x05FC24 */
        r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a1 + 4u) + rd16(m, a5 + 0x6782u))); /* 0x05FC20..0x05FC28 */
        r->d[5] = set_word(r->d[5], rd16(m, a1 + 6u));             /* 0x05FC2C */
        push_long(m, r, r->a[0]);                                  /* 0x05FC30 movem.l a0,-(a7) */
        push_long(m, r, 0x0005FC3Au);                              /* 0x05FC34 jsr $3e3c.l */
        if (Kk_003E3C(m, r) < 0) {
            return -1;
        }
        a0 = rd32(m, r->a[7]);                                     /* 0x05FC3A movem.l (a7)+,a0 */
        r->a[7] += 4u;
    }

    wr16(m, a0 + 4u, (uint16_t)(rd16(m, a0 + 4u) + 1u));           /* 0x05FC3E addq.w #$1,$4(a0) */

    sp = r->a[7];                                                  /* 0x05FC42 movem.l (a7)+,d0-d7/a0-a4 */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);
    r->d[6] = rd32(m, sp + 24u);
    r->d[7] = rd32(m, sp + 28u);
    r->a[0] = rd32(m, sp + 32u);
    r->a[1] = rd32(m, sp + 36u);
    r->a[2] = rd32(m, sp + 40u);
    r->a[3] = rd32(m, sp + 44u);
    r->a[4] = rd32(m, sp + 48u);
    r->a[7] = sp + 52u;
    r->a[7] += 4u;                                                 /* 0x05FC46 rts */
    return 0;
}

int Kk_0673E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (r->pc == 0x0674F6u) {
        goto L_0674F6;
    }

L_0673E4:
    push_long(m, r, 0x000673EAu);                                  /* 0x0673E4 jsr $1ff4.l */
    sKk_001FF4(m, r);
    {
        uint16_t d0w = (uint16_t)(r->d[0] & 0x0003u);              /* 0x0673EA andi.w #$3, d0 */
        d0w = (uint16_t)(d0w << 2);                                /* 0x0673EE..0x0673F0 add.w d0, d0 ; add.w d0, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        r->a[0] = rd32(m, 0x000673D4u + d0w);                      /* 0x0673F2 movea.l $673d4(pc, d0.w), a0 */
    }
    switch (r->a[0]) {                                             /* 0x0673F6 jmp (a0) */
    case 0x000673F8u:
        r->d[0] = 0xFF0D0001u;                                     /* 0x0673F8 */
        push_long(m, r, 0x00067404u);                              /* 0x0673FE jsr $5de70.l */
        if (Kk_05DE70(m, r) < 0) {
            return -1;
        }
        r->d[0] = 0x0001005Eu;                                     /* 0x067404 */
        r->d[4] = set_word(r->d[4], 0x0000u);                      /* 0x06740A */
        r->d[1] = set_word(r->d[1], 0xFFFFu);                      /* 0x06740E */
        push_long(m, r, 0x00067418u);                              /* 0x067412 jsr $5fb48.l */
        if (Kk_05FB48(m, r) < 0) {
            return -1;
        }
        r->d[6] = 0x000D0001u;                                     /* 0x067418..0x06741E */
        r->d[7] = 0x0001005Eu;                                     /* 0x067424 */
        r->d[4] = 0x40400001u;                                     /* 0x06742A */
        goto L_0674A8;                                             /* 0x067430 */

    case 0x00067434u:
        r->d[0] = 0xFF0E0002u;                                     /* 0x067434 */
        push_long(m, r, 0x00067440u);                              /* 0x06743A jsr $5de70.l */
        if (Kk_05DE70(m, r) < 0) {
            return -1;
        }
        r->d[0] = 0x0002005Fu;                                     /* 0x067440 */
        r->d[4] = set_word(r->d[4], 0x0000u);                      /* 0x067446 */
        r->d[1] = set_word(r->d[1], 0xFFFFu);                      /* 0x06744A */
        push_long(m, r, 0x00067454u);                              /* 0x06744E jsr $5fb48.l */
        if (Kk_05FB48(m, r) < 0) {
            return -1;
        }
        r->d[6] = 0x000E0002u;                                     /* 0x067454..0x06745A */
        r->d[7] = 0x0002005Fu;                                     /* 0x067460 */
        r->d[4] = 0x06000001u;                                     /* 0x067466 */
        goto L_0674A8;                                             /* 0x06746C */

    case 0x00067470u:
        r->d[0] = 0xFF0F0003u;                                     /* 0x067470 */
        push_long(m, r, 0x0006747Cu);                              /* 0x067476 jsr $5de70.l */
        if (Kk_05DE70(m, r) < 0) {
            return -1;
        }
        r->d[0] = 0x00030060u;                                     /* 0x06747C */
        r->d[4] = set_word(r->d[4], 0x0000u);                      /* 0x067482 */
        r->d[1] = set_word(r->d[1], 0xFFFFu);                      /* 0x067486 */
        push_long(m, r, 0x00067490u);                              /* 0x06748A jsr $5fb48.l */
        if (Kk_05FB48(m, r) < 0) {
            return -1;
        }
        r->d[6] = 0x000F0003u;                                     /* 0x067490..0x067496 */
        r->d[7] = 0x00030060u;                                     /* 0x06749C */
        r->d[4] = 0x80800001u;                                     /* 0x0674A2 */
        goto L_0674A8;

    default:
        return -1;
    }

L_0674F6:
    r->a[7] += 2u;                                                 /* 0x0674F6 addq.l #$2, a7 ; 0x0674F8 bra.w $674a8 */
L_0674A8:
    {
        uint32_t d4_s = r->d[4], d5_s = r->d[5], d6_s = r->d[6], d7_s = r->d[7];
        push_long(m, r, d7_s);                                     /* 0x0674A8 movem.l d4-d7, -(a7) */
        push_long(m, r, d6_s);
        push_long(m, r, d5_s);
        push_long(m, r, d4_s);
        r->d[0] = r->d[6];                                         /* 0x0674AC move.l d6, d0 */
        push_long(m, r, 0x000674B4u);                              /* 0x0674AE jsr $5de70.l */
        if (Kk_05DE70(m, r) < 0) {
            return -1;
        }
        r->d[4] = d4_s;                                            /* 0x0674B4 movem.l (a7)+, d4-d7 */
        r->d[5] = d5_s;
        r->d[6] = d6_s;
        r->d[7] = d7_s;
        r->a[7] += 16u;
    }
    if ((int32_t)r->d[1] > 0x00D00000) {                           /* 0x0674B8..0x0674BE cmpi.l #$d00000, d1 ; bgt.b $674fc */
        goto L_0673E4;                                             /* 0x0674FC bra.w $673e4 */
    }
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                      /* 0x0674C0 move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                   /* 0x0674C4 swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                      /* 0x0674C6 move.w d1, $6782(a5) */
    r->d[0] = r->d[7];                                             /* 0x0674CA move.l d7, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x0674CC move.b #$ff, d1 */
    {
        uint32_t d4_s = r->d[4], d5_s = r->d[5], d6_s = r->d[6], d7_s = r->d[7];
        push_long(m, r, d7_s);                                     /* 0x0674D0 movem.l d4-d7, -(a7) */
        push_long(m, r, d6_s);
        push_long(m, r, d5_s);
        push_long(m, r, d4_s);
        push_long(m, r, 0x000674DAu);                              /* 0x0674D4 jsr $5fb8a.l */
        if (sKk_05FB8A(m, r) < 0) {
            return -1;
        }
        r->d[4] = d4_s;                                            /* 0x0674DA movem.l (a7)+, d4-d7 */
        r->d[5] = d5_s;
        r->d[6] = d6_s;
        r->d[7] = d7_s;
        r->a[7] += 16u;
    }
    wr32(m, a5 + 0x677Eu, 0u);                                     /* 0x0674DE move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0u);                                     /* 0x0674E6 move.l #$0, $6782(a5) */
    push_word(m, r, 1u);                                           /* 0x0674EE move.w #$1, -(a7) */
    push_long(m, r, 0x000674F6u);                                  /* 0x0674F2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
