/* ROM 0x05FB48: initialize UI/HUD sprite animation slot D0[23:16] from table 0x05EE84[D0.w] and fall through to 0x05FB8A. */
#include "kk_auto.h"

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
    a0 = rd32(m, 0x0005F884u + (uint32_t)(int32_t)(int16_t)d2w);   /* 0x05FBA4..0x05FBAA lea.l $5f884(pc),a0 ; adda.w d2,a0 ; movea.l (a0),a0 */
    r->a[0] = a0;
    wr8(m, a0 + 0x0Eu, (uint8_t)r->d[1]);                          /* 0x05FBAC move.b d1,$e(a0) */
    d1w = rd16(m, a0 + 4u);                                        /* 0x05FBB0 move.w $4(a0),d1 */
    a1 = rd32(m, a0);                                              /* 0x05FBB4 movea.l (a0),a1 */
    r->a[1] = a1;

    if ((int16_t)d1w >= (int16_t)rd16(m, a1)) {                    /* 0x05FBB6..0x05FBBC cmp.w (a1),d1 ; bge.w $5fbc0 ; bra.w $5fc10 */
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

int Kk_05FB48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 12u;
    uint32_t d0 = r->d[0];
    uint16_t idx_off, slot_off;
    uint32_t a0, a1;

    r->a[7] = sp;                                                  /* 0x05FB48 movem.l d0/a0-a1,-(a7) */
    wr32(m, sp + 0u, d0);
    wr32(m, sp + 4u, r->a[0]);
    wr32(m, sp + 8u, r->a[1]);

    idx_off = (uint16_t)((uint16_t)d0 << 4);                       /* 0x05FB4C lsl.w #$4,d0 */
    a0 = 0x0005EE84u + (uint32_t)(int32_t)(int16_t)idx_off;        /* 0x05FB4E..0x05FB52 lea.l $5ee84(pc),a0 ; adda.w d0,a0 */

    slot_off = (uint16_t)(((d0 >> 16) & 0xFFu) * 4u);              /* 0x05FB54..0x05FB5C swap d0 ; andi.w #$ff,d0 ; add.w d0,d0 ; add.w d0,d0 */
    a1 = rd32(m, 0x0005F884u + (uint32_t)(int32_t)(int16_t)slot_off); /* 0x05FB5E..0x05FB64 lea.l $5f884(pc),a1 ; adda.w d0,a1 ; movea.l (a1),a1 */

    wr32(m, a1 + 0u, a0);                                          /* 0x05FB66 move.l a0,(a1) */
    wr16(m, a1 + 4u, 0u);                                          /* 0x05FB68 move.w #$0,$4(a1) */
    wr32(m, a1 + 6u, rd32(m, a0 + 8u));                            /* 0x05FB6E move.l $8(a0),$6(a1) */
    wr32(m, a1 + 0x0Au, rd32(m, a0 + 8u));                         /* 0x05FB74 move.l $8(a0),$a(a1) */
    wr8(m, a1 + 0x0Fu, 0u);                                        /* 0x05FB7A move.b #$0,$f(a1) */
    wr8(m, a1 + 0x0Eu, 0u);                                        /* 0x05FB80 move.b #$0,$e(a1) */

    r->d[0] = rd32(m, sp + 0u);                                    /* 0x05FB86 movem.l (a7)+,d0/a0-a1 */
    r->a[0] = rd32(m, sp + 4u);
    r->a[1] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u;

    return sKk_05FB8A(m, r);                                       /* fall through to 0x05FB8A */
}
