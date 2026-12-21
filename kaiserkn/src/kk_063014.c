/* ROM 0x063014: ending sprite task loop; clears A5+0x677E/0x6782, steps slot 0 (D0=0x1D) via 0x05FB8A, runs Kk_063838, and yields 1 frame via jsr $A86.
 * ROM 0x06302A: Ghidra's separate entry for the absolute-long operand of the `jsr $5fb8a.l` at 0x063028 (mid-instruction, from a false pointer match at 0x002A08; covered by this translation). */
#include "kk_auto.h"

/* ROM 0x05FB8A: advance and draw animated UI/HUD sprite slot indexed by D0[23:16]. */
static int sKk_05FB8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, a0, a1, a2;
    uint16_t d1w, d2w;
    int16_t w;

    if (rd8(m, a5 + 0x67C2u) == 0x44u) {                           /* 0x05FB8A..0x05FB90 (no capture reaches it yet, not counted) */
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
    a0 = rd32(m, 0x0005F884u + (uint32_t)(int32_t)(int16_t)d2w);   /* 0x05FBA4..0x05FBAA lea.l $5f884(pc),a0 ; adda.w d2,a0 ; movea.l (a0),a0 */
    r->a[0] = a0;
    wr8(m, a0 + 0x0Eu, (uint8_t)r->d[1]);                          /* 0x05FBAC move.b d1,$e(a0) */
    d1w = rd16(m, a0 + 4u);                                        /* 0x05FBB0 move.w $4(a0),d1 */
    a1 = rd32(m, a0);                                              /* 0x05FBB4 movea.l (a0),a1 */
    r->a[1] = a1;

    if ((int16_t)d1w >= (int16_t)rd16(m, a1)) {                    /* 0x05FBB6..0x05FBBC cmp.w (a1),d1 ; bge.w $5fbc0 ; bra.w $5fc10 */
        if ((int8_t)rd8(m, a0 + 0x0Eu) < 0 ||                      /* 0x05FBC0..0x05FBD2 */
            rd8(m, a0 + 0x0Fu) != rd8(m, a0 + 0x0Eu)) {
            uint32_t cur = rd32(m, a0 + 6u) + 2u;                  /* 0x05FBD6 addq.l #$2,$6(a0) */
            uint8_t step = (uint8_t)(rd8(m, a0 + 0x0Fu) + 1u);     /* 0x05FBDA addq.b #$1,$f(a0) */
            wr32(m, a0 + 6u, cur);
            wr8(m, a0 + 0x0Fu, step);
            a2 = cur;                                              /* 0x05FBDE movea.l $6(a0),a2 */
            if ((int16_t)rd16(m, a2) < 0) {                        /* 0x05FBE2..0x05FBE4 tst.w (a2) ; bpl.w $5fc0a */
                if ((int32_t)r->d[0] < 0) {                        /* 0x05FBE8..0x05FBEA tst.l d0 ; bpl.w $5fbfa */
                    /* 0x05FBEE..0x05FBF6 (no capture reaches it yet, not counted) */
                    wr32(m, a0 + 6u, cur - 2u);
                    wr8(m, a0 + 0x0Fu, (uint8_t)(step - 1u));
                } else {
                    wr32(m, a0 + 6u, rd32(m, a0 + 0x0Au));         /* 0x05FBFA move.l $a(a0),$6(a0) */
                    wr8(m, a0 + 0x0Fu, 0u);                        /* 0x05FC00 move.b #$0,$f(a0) */
                }
            }
            wr16(m, a0 + 4u, 0u);                                  /* 0x05FC0A move.w #$0,$4(a0) */
        }
    }

    a2 = rd32(m, a0 + 6u);                                         /* 0x05FC10 movea.l $6(a0),a2 */
    w = (int16_t)rd16(m, a2);
    if (w != 0) {                                                  /* 0x05FC14..0x05FC16 tst.w (a2) ; beq.w $5fc3e */
        r->d[0] = set_word(r->d[0], (uint16_t)w);                  /* 0x05FC1A move.w (a2),d0 */
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a1 + 2u) + rd16(m, a5 + 0x677Eu))); /* 0x05FC1C..0x05FC24 */
        r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a1 + 4u) + rd16(m, a5 + 0x6782u))); /* 0x05FC20..0x05FC28 */
        r->d[5] = set_word(r->d[5], rd16(m, a1 + 6u));             /* 0x05FC2C move.w $6(a1),d5 */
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

int Kk_063014(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x063014u: goto L_063014;
    case 0x06303Cu:
        /* 0x06303C (no capture reaches it yet, not counted) */
        r->a[7] += 2u;                                             /* 0x06303C addq.l #$2,a7 */
        if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) {                /* 0x06303E..0x063044 btst.b #$5,$67c2(a5) ; bne.b $63014 */
            goto L_063014;
        }
        r->pc = 0x00063046u;
        return -1;
    default:
        return -1;
    }

L_063014:
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x063014 move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x06301A move.w #$0,$6782(a5) */
    r->d[0] = 0x0000001Du;                                         /* 0x063020 moveq #$1d,d0 */
    r->d[4] = 0x00000000u;                                         /* 0x063022 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x000000FFu;               /* 0x063024 move.b #$ff,d1 */
    push_long(m, r, 0x0006302Eu);                                  /* 0x063028 jsr $5fb8a.l */
    if (sKk_05FB8A(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00063034u);                                  /* 0x06302E jsr $63838.l */
    if (Kk_063838(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0001u);                                      /* 0x063034 move.w #$1,-(a7) */
    push_long(m, r, 0x0006303Cu);                                  /* 0x063038 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
