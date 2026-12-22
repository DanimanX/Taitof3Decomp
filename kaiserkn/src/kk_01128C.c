/* ROM 0x01128C: initialize fighter action 0x52 (set X/Y velocities, play SFX 0x37/0x94, call 0x0066D0/0x0076F0, negate X vel if facing left, clear Y vel if A4+6==1), then enter 0x0066DE coroutine yield. */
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

int Kk_01128C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x011346u: goto L_011346;
    default: goto L_01128C;
    }
L_01128C:
    wr16(m, a2 + 0x5Au, 0x0052u);                                      /* 0x01128C move.w #$52, $5a(a2) */
    wr32(m, a2 + 0x34u, 0xFFFDC000u);                                  /* 0x011292 move.l #$fffdc000, $34(a2) */
    push_long(m, r, 0x01129Eu);                                        /* 0x01129A jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x37u, 0x0112ACu) < 0) return -1;             /* 0x01129E..0x0112AC jsr $7c16.l, sound 0x37 */
    if (play_sound(m, r, 0x94u, 0x0112BEu) < 0) return -1;             /* 0x0112B0..0x0112BE jsr $7c16.l, sound 0x94 */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x0112C2 bclr.b #$2, $3(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0112C8 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x30000u);                                     /* 0x0112CC move.l #$30000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0112D4 clr.l $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x0112D8 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x0112DE move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x0112E4 move.w #$30, $a8(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0112EA clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x0112EE clr.w $9a(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x0112F2 clr.w $54(a2) */
    r->d[7] = 0x0u;                                                    /* 0x0112F6 moveq #$0, d7 */
    push_long(m, r, 0x0112FCu);                                        /* 0x0112F8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_011308;             /* 0x0112FC..0x011302 btst.b #$0, $c(a2) ; bne.b $11308 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x011304 neg.l $34(a2) */
L_011308:
    if ((uint16_t)r->d[7] != 0u) goto L_01131C;                        /* 0x011308..0x01130A tst.w d7 ; bne.b $1131c */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_011342;               /* 0x01130C..0x011312 cmpi.b #$1, $6(a4) ; bne.b $11342 */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x011314 clr.l $3c(a2) */
    r->d[7] = 0x1u;                                                    /* 0x011318..0x01131A moveq #$1, d7 ; bra.b $11342 */
    goto L_011342;
L_01131C:
    if ((uint16_t)r->d[7] != 0x0002u) goto L_01132C;                   /* 0x01131C..0x011320 cmpi.w #$2, d7 ; bne.b $1132c */
    if ((int32_t)rd32(m, a2 + 0x08u) > 0) goto L_011342;               /* 0x011322..0x011326 tst.l $8(a2) ; bgt.b $11342 */
    r->pc = 0x005A74u; return 0;                                       /* 0x011328 jmp $5a74.w */
L_01132C:
    if (rd8(m, r->a[4] + 0x06u) != 0x02u) goto L_011342;               /* 0x01132C..0x011332 cmpi.b #$2, $6(a4) ; bne.b $11342 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x011334 clr.l $34(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFA000u);                                  /* 0x011338 move.l #$ffffa000, $40(a2) */
    r->d[7] = 0x2u;                                                    /* 0x011340 moveq #$2, d7 */
L_011342:
    push_long(m, r, 0x011346u);                                        /* 0x011342 jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_011346:
    goto L_011308;                                                     /* 0x011346 bra.b $11308 */
}
