/* ROM 0x061E52: task sliding A5+0x677E while stepping sprite animation slot 0 via 0x05FB8A, yielding 1 frame per step. */
#include "kk_auto.h"

/* ROM 0x000CFE: deactivate current task slot and exit to scheduler at 0x000A92. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = rd32(m, 0x0040E162u);                            /* 0x000CFE movea.l $40e162.l,a6 */
    wr16(m, a6 - 2u, 0u);                                          /* 0x000D04 clr.w -$2(a6) */
    r->a[6] = a6;
    r->pc = 0x000A92u;                                             /* 0x000D08 bra.w $a92 */
    return 0;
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
                    wr32(m, a0 + 6u, cur - 2u);                    /* 0x05FBEE subq.l #$2,$6(a0) */
                    wr8(m, a0 + 0x0Fu, (uint8_t)(step - 1u));      /* 0x05FBF2 subq.b #$1,$f(a0) */
                } else {
                    wr32(m, a0 + 6u, rd32(m, a0 + 0x0Au));         /* 0x05FBFA..0x05FC04 */
                    wr8(m, a0 + 0x0Fu, 0u);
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

int Kk_061E52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    switch (r->pc) {
    case 0x061E52u: goto L_061E52;
    case 0x061EA8u: goto L_061EA8;
    default: return -1;
    }

L_061E52:
    r->d[1] = 0u;                                                  /* 0x061E52 moveq #$0,d1 */
    goto L_061E54;

L_061EA8:
    r->a[7] += 2u;                                                 /* 0x061EA8 addq.l #$2,a7 */
    /* 0x061EAA bra.w $61e54 */

L_061E54:
    d1 = r->d[1];
    d0 = (d1 >> 16) | (d1 << 16);                                  /* 0x061E54..0x061E56 move.l d1,d0 ; swap d0 */
    r->d[0] = d0;
    if ((rd8(m, a5 + 0x67C2u) & 0x08u) == 0u) {                    /* 0x061E58..0x061E5E btst.b #$3,$67c2(a5) ; bne.b $61e70 */
        if ((d0 & 0xFFFFu) != 0x00D0u) {                           /* 0x061E60..0x061E64 cmpi.w #$d0,d0 ; beq.w $61e7e */
            d1 += 0x0001A000u;                                     /* 0x061E68 addi.l #$1a000,d1 ; 0x061E6E bra.b $61e7e */
        }
    } else {
        if ((d0 & 0xFFFFu) == 0x0170u) {                           /* 0x061E70..0x061E74 cmpi.w #$170,d0 ; beq.w $61eae */
            wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x08u)); /* 0x061EAE bclr.b #$3,$67c2(a5) */
            push_long(m, r, 0x00061EB8u);                          /* 0x061EB4 jsr $cfe.w */
            return sKk_000CFE(m, r);
        }
        d1 += 0x00040000u;                                         /* 0x061E78 addi.l #$40000,d1 */
    }
    r->d[1] = d1;
    wr32(m, a5 + 0x677Eu, d1);                                     /* 0x061E7E move.l d1,$677e(a5) */
    push_long(m, r, d1);                                           /* 0x061E82 movem.l d1,-(a7) */
    r->d[0] = 7u;                                                  /* 0x061E86 moveq #$7,d0 */
    r->d[1] = (d1 & 0xFFFFFF00u) | 0xFFu;                          /* 0x061E88 move.b #$ff,d1 */
    r->d[4] = 2u;                                                  /* 0x061E8C moveq #$2,d4 */
    push_long(m, r, 0x00061E94u);                                  /* 0x061E8E jsr $5fb8a.l */
    if (sKk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x061E94 movem.l (a7)+,d1 */
    r->a[7] += 4u;
    wr32(m, a5 + 0x677Eu, 0u);                                     /* 0x061E98 move.l #$0,$677e(a5) */
    push_word(m, r, 1u);                                           /* 0x061EA0 move.w #$1,-(a7) */
    push_long(m, r, 0x00061EA8u);                                  /* 0x061EA4 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
