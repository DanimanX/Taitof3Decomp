/* ROM 0x017490: jump attack started by 0x0172B8 and 0x017314: launch, landing, recovery */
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

int Kk_017490(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x017516u: goto L_017516;
    default: goto L_017490;
    }
L_017490:
    push_long(m, r, 0x017494u);                                        /* 0x017490 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x08u, 0x0001u);                                      /* 0x017494 move.w #$1, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01749A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01749E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x30000u);                                     /* 0x0174A2 move.l #$30000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFD000u);                                  /* 0x0174AA move.l #$ffffd000, $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x0174B2 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x0174B8 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x0174BE move.w #$30, $a8(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0174C4 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x0174C8 clr.w $54(a2) */
    push_long(m, r, 0x0174D0u);                                        /* 0x0174CC jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_0174D0:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_017518;                      /* 0x0174D0..0x0174D4 tst.w $5e(a2) ; bne.b $17518 */
    if (rd32(m, a2 + 0x40u) == 0u) goto L_017512;                      /* 0x0174D6..0x0174DA tst.l $40(a2) ; beq.b $17512 */
    if ((int32_t)rd32(m, a2 + 0x08u) > 0) goto L_017512;               /* 0x0174DC..0x0174E0 tst.l $8(a2) ; bgt.b $17512 */
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x0174E2 bclr.b #$7, $0(a2) */
    r->a[4] += 0x10u;                                                  /* 0x0174E8 lea.l $10(a4), a4 */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0174EC clr.w $62(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0174F0 clr.l $34(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0174F4 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0174F8 clr.l $40(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                           /* 0x0174FC clr.w $a8(a2) */
    if (play_sound(m, r, 0x96u, 0x01750Eu) < 0) return -1;             /* 0x017500..0x01750E jsr $7c16.l, sound 0x96 */
L_017512:
    push_long(m, r, 0x017516u);                                        /* 0x017512 jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_017516:
    goto L_0174D0;                                                     /* 0x017516 bra.b $174d0 */
L_017518:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x017518..0x01751C clr.w $5e(a2) ; bra.w $16b3e */
    r->pc = 0x016B3Eu; return 0;
}
