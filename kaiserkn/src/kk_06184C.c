/* ROM 0x06184C: advance and draw animation slot 0 descriptor 0x3D (limit 0xFF, d4=2) via 0x05FB8A. */
#include "kk_auto.h"

/* The callee refused: the ROM writes an error code and hangs at 0x003E26 (D0 not a sprite code) or 0x003E30 (list full) */
static int sprite_error(const f3mem_t *m, f3regs_t *r)
{
    r->pc = (uint16_t)r->d[0] >= 0x1527u ? 0x003E1Eu : 0x003E28u;
    return Kk_003E1E(m, r);
}

/* ROM 0x05FB8A: advance and draw a sequence animation slot indexed by D0 high byte. */
static int kk_05fb8a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t saved_sp;
    uint32_t a0, a1, a2;
    uint16_t d1w, d2w;
    int advance = 0;

    if (rd8(m, a5 + 0x67C2u) == 0x44u) {                        /* 0x05FB8A..0x05FB90 cmpi.b/beq */
        r->a[7] += 4u;                                          /* 0x05FC46 rts */
        return 0;
    }

    r->a[7] -= 52u;                                             /* 0x05FB94 movem.l d0-d7/a0-a4,-(a7) */
    saved_sp = r->a[7];
    wr32(m, saved_sp + 0u,  r->d[0]);
    wr32(m, saved_sp + 4u,  r->d[1]);
    wr32(m, saved_sp + 8u,  r->d[2]);
    wr32(m, saved_sp + 12u, r->d[3]);
    wr32(m, saved_sp + 16u, r->d[4]);
    wr32(m, saved_sp + 20u, r->d[5]);
    wr32(m, saved_sp + 24u, r->d[6]);
    wr32(m, saved_sp + 28u, r->d[7]);
    wr32(m, saved_sp + 32u, r->a[0]);
    wr32(m, saved_sp + 36u, r->a[1]);
    wr32(m, saved_sp + 40u, r->a[2]);
    wr32(m, saved_sp + 44u, r->a[3]);
    wr32(m, saved_sp + 48u, r->a[4]);

    d2w = (uint16_t)(((d0 >> 16) & 0x00FFu) << 2);              /* 0x05FB98..0x05FBA2 */
    r->d[2] = set_word(d0 << 16, d2w);                          /* the swap left D0.w in the high word */
    a0 = rd32(m, 0x05F884u + (uint32_t)(int16_t)d2w);           /* 0x05FBA4..0x05FBAA */
    r->a[0] = a0;

    wr8(m, a0 + 0x0Eu, (uint8_t)r->d[1]);                       /* 0x05FBAC move.b d1,$e(a0) */
    d1w = rd16(m, a0 + 0x04u);                                  /* 0x05FBB0 move.w $4(a0),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    a1 = rd32(m, a0);                                           /* 0x05FBB4 movea.l (a0),a1 */
    r->a[1] = a1;

    if ((int16_t)d1w >= (int16_t)rd16(m, a1)) {                 /* 0x05FBB6..0x05FBBC cmp.w (a1),d1 ; bge */
        if ((int8_t)rd8(m, a0 + 0x0Eu) < 0) {                   /* 0x05FBC0..0x05FBC4 tst.b $e(a0) ; bmi */
            advance = 1;
        } else {
            uint8_t f = rd8(m, a0 + 0x0Fu);                     /* 0x05FBC8..0x05FBD2 (no capture reaches it yet, not counted) */
            r->d[1] = (uint32_t)f;
            if (f != rd8(m, a0 + 0x0Eu)) {
                advance = 1;
            }
        }
    }

    if (advance) {
        uint32_t p = rd32(m, a0 + 0x06u) + 2u;                  /* 0x05FBD6 addq.l #$2,$6(a0) */
        uint8_t f = (uint8_t)(rd8(m, a0 + 0x0Fu) + 1u);         /* 0x05FBDA addq.b #$1,$f(a0) */
        wr32(m, a0 + 0x06u, p);
        wr8(m, a0 + 0x0Fu, f);
        a2 = p;                                                 /* 0x05FBDE movea.l $6(a0),a2 */
        r->a[2] = a2;
        if ((int16_t)rd16(m, a2) < 0) {                         /* 0x05FBE2..0x05FBE4 tst.w (a2) ; bpl */
            if ((int32_t)d0 < 0) {                              /* 0x05FBE8..0x05FBEA (no capture reaches it yet, not counted) */
                wr32(m, a0 + 0x06u, p - 2u);
                wr8(m, a0 + 0x0Fu, (uint8_t)(f - 1u));
            } else {
                wr32(m, a0 + 0x06u, rd32(m, a0 + 0x0Au));       /* 0x05FBFA move.l $a(a0),$6(a0) */
                wr8(m, a0 + 0x0Fu, 0u);                         /* 0x05FC00 move.b #$0,$f(a0) */
            }
        }
        wr16(m, a0 + 0x04u, 0u);                                /* 0x05FC0A move.w #$0,$4(a0) */
    }

    a2 = rd32(m, a0 + 0x06u);                                   /* 0x05FC10 movea.l $6(a0),a2 */
    r->a[2] = a2;
    if (rd16(m, a2) != 0u) {                                    /* 0x05FC14..0x05FC16 tst.w (a2) ; beq */
        r->d[0] = set_word(r->d[0], rd16(m, a2));               /* 0x05FC1A move.w (a2),d0 */
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a1 + 2u) + rd16(m, a5 + 0x677Eu))); /* 0x05FC1C,0x05FC24 */
        r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a1 + 4u) + rd16(m, a5 + 0x6782u))); /* 0x05FC20,0x05FC28 */
        r->d[5] = set_word(r->d[5], rd16(m, a1 + 6u));          /* 0x05FC2C move.w $6(a1),d5 */
        push_long(m, r, a0);                                    /* 0x05FC30 movem.l a0,-(a7) */
        push_long(m, r, 0x05FC3Au);                             /* 0x05FC34 jsr $3e3c.l */
        if (Kk_003E3C(m, r) < 0) { sprite_error(m, r); return 1; }
        a0 = rd32(m, r->a[7]);                                  /* 0x05FC3A movem.l (a7)+,a0 */
        r->a[7] += 4u;
        r->a[0] = a0;
    }

    wr16(m, a0 + 0x04u, (uint16_t)(rd16(m, a0 + 0x04u) + 1u));  /* 0x05FC3E addq.w #$1,$4(a0) */

    r->d[0] = rd32(m, saved_sp + 0u);                           /* 0x05FC42 movem.l (a7)+,d0-d7/a0-a4 */
    r->d[1] = rd32(m, saved_sp + 4u);
    r->d[2] = rd32(m, saved_sp + 8u);
    r->d[3] = rd32(m, saved_sp + 12u);
    r->d[4] = rd32(m, saved_sp + 16u);
    r->d[5] = rd32(m, saved_sp + 20u);
    r->d[6] = rd32(m, saved_sp + 24u);
    r->d[7] = rd32(m, saved_sp + 28u);
    r->a[0] = rd32(m, saved_sp + 32u);
    r->a[1] = rd32(m, saved_sp + 36u);
    r->a[2] = rd32(m, saved_sp + 40u);
    r->a[3] = rd32(m, saved_sp + 44u);
    r->a[4] = rd32(m, saved_sp + 48u);
    r->a[7] = saved_sp + 56u;                                   /* pop movem + rts */
    return 0;
}

int Kk_06184C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x0000003Du;                                      /* 0x06184C moveq #$3d,d0 */
    r->d[4] = 0x00000002u;                                      /* 0x06184E moveq #$2,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                  /* 0x061850 move.b #$ff,d1 */
    push_long(m, r, 0x06185Au);                                 /* 0x061854 jsr $5fb8a.l */
    if (kk_05fb8a(m, r)) return 0;                              /* hung in the sprite routine */
    r->a[7] += 4u;                                              /* 0x06185A rts */
    return 0;
}
