/* ROM 0x061DD0: ending cutscene scroll task: each frame draw UI/HUD sprite slot 0 at X offset A5+0x67BA, then move that offset left by 2.25 px until it reaches -160 (0xFF60). */
#include "kk_auto.h"

/* ROM 0x05FB8A: advance and draw animated UI/HUD sprite slot indexed by D0[23:16]. */
static int sKk_05FB8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, a0, a1, a2;
    uint16_t d1w, d2w;
    int16_t w;
    int i;

    if (rd8(m, a5 + 0x67C2u) == 0x44u) {                           /* 0x05FB8A..0x05FB90 cmpi.b #$44,$67c2(a5) ; beq.w $5fc46 */
        r->a[7] += 4u;                                             /* 0x05FC46 rts */
        return 0;
    }

    sp = r->a[7] - 52u;                                            /* 0x05FB94 movem.l d0-d7/a0-a4,-(a7) */
    r->a[7] = sp;
    for (i = 0; i < 8; i++)
        wr32(m, sp + 4u * (uint32_t)i, r->d[i]);
    for (i = 0; i < 5; i++)
        wr32(m, sp + 32u + 4u * (uint32_t)i, r->a[i]);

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
            wr32(m, a0 + 6u, rd32(m, a0 + 6u) + 2u);               /* 0x05FBD6 addq.l #$2,$6(a0) */
            wr8(m, a0 + 0x0Fu, (uint8_t)(rd8(m, a0 + 0x0Fu) + 1u)); /* 0x05FBDA addq.b #$1,$f(a0) */
            a2 = rd32(m, a0 + 6u);                                 /* 0x05FBDE movea.l $6(a0),a2 */
            if ((int16_t)rd16(m, a2) < 0) {                        /* 0x05FBE2..0x05FBE4 tst.w (a2) ; bpl.w $5fc0a */
                if ((int32_t)r->d[0] < 0) {                        /* 0x05FBE8..0x05FBEA tst.l d0 ; bpl.w $5fbfa */
                    /* 0x05FBEE (not run in this copy, not counted here: validated in another file) */
                    wr32(m, a0 + 6u, a2 - 2u);
                    wr8(m, a0 + 0x0Fu, (uint8_t)(rd8(m, a0 + 0x0Fu) - 1u));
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
        if (Kk_003E3C(m, r) < 0)
            return -1;
        a0 = rd32(m, r->a[7]);                                     /* 0x05FC3A movem.l (a7)+,a0 */
        r->a[7] += 4u;
    }

    wr16(m, a0 + 4u, (uint16_t)(rd16(m, a0 + 4u) + 1u));           /* 0x05FC3E addq.w #$1,$4(a0) */

    sp = r->a[7];                                                  /* 0x05FC42 movem.l (a7)+,d0-d7/a0-a4 */
    for (i = 0; i < 8; i++)
        r->d[i] = rd32(m, sp + 4u * (uint32_t)i);
    for (i = 0; i < 5; i++)
        r->a[i] = rd32(m, sp + 32u + 4u * (uint32_t)i);
    r->a[7] = sp + 52u;
    r->a[7] += 4u;                                                 /* 0x05FC46 rts */
    return 0;
}

int Kk_061DD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x061DD0u:
        wr32(m, a5 + 0x67BAu, 0u);                                 /* 0x061DD0 move.l #$0,$67ba(a5) */
        break;
    case 0x061E0Eu:
        r->a[7] += 2u;                                             /* 0x061E0E addq.l #$2,a7 */
        break;                                                     /* 0x061E10 bra.w $61dd8 */
    default:
        return -1;
    }

    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x67BAu));                  /* 0x061DD8 move.w $67ba(a5),$677e(a5) */
    r->d[0] = 6u;                                                  /* 0x061DDE moveq #$6,d0 */
    r->d[4] = 0u;                                                  /* 0x061DE0 moveq #$0,d4 */
    push_long(m, r, 0x00061DE8u);                                  /* 0x061DE2 jsr $5fb8a.l */
    if (sKk_05FB8A(m, r) < 0)
        return -1;
    wr16(m, a5 + 0x677Eu, 0u);                                     /* 0x061DE8 move.w #$0,$677e(a5) */

    if ((int16_t)rd16(m, a5 + 0x67BAu) > (int16_t)0xFF60) {        /* 0x061DEE..0x061DF4 cmpi.w #$ff60,$67ba(a5) ; ble.b $61e00 */
        wr32(m, a5 + 0x67BAu, rd32(m, a5 + 0x67BAu) + 0xFFFDC000u); /* 0x061DF6 addi.l #$fffdc000,$67ba(a5) ; 0x061DFE bra.b $61e06 */
    } else {
        wr16(m, a5 + 0x67BAu, 0xFF60u);                            /* 0x061E00 move.w #$ff60,$67ba(a5) */
    }

    push_word(m, r, 1u);                                           /* 0x061E06 move.w #$1,-(a7) */
    push_long(m, r, 0x00061E0Eu);                                  /* 0x061E0A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
