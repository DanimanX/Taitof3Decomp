/* ROM 0x014FEE: attack 0x014F62 after its frame wait: flight loop, landing spark and recovery */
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

/* 0x04D7D6: spark effect of kind D0 at x = D1: sound 0x1ED (0x096D0A plays it only when 0x1398 or
 * 0x3156 of A5 allow it), then falls into 0x04D7E2 */
static int spark(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x01EDu);                                          /* 0x04D7D6 move.w #$1ed, -(a7) */
    push_long(m, r, 0x04D7E0u);                                        /* 0x04D7DA jsr $96d0a.l */
    if ((rd8(m, r->a[5] + 0x1398u) & 0x80u) != 0u || (rd8(m, r->a[5] + 0x3156u) & 0x40u) != 0u) {
        if (Kk_096D1A(m, r) < 0) return -1;
    } else {
        r->a[7] += 4u;                                                 /* 0x096D18 rts (not run in this copy, not counted here: validated in another file) */
    }
    r->a[7] += 2u;                                                     /* 0x04D7E0 addq.l #$2, a7 */
    return Kk_04D7E2(m, r);
}

int Kk_014FEE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x015044u: goto L_015044;
    default: goto L_014FEE;
    }
L_014FC0:
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_014FF0;              /* 0x014FC0..0x014FC4 tst.l $8(a2) ; ble.b $14ff0 */
    if (rd32(m, r->a[4] + 0x0Cu) != 0u) goto L_014FEA;                 /* 0x014FC6..0x014FCA tst.l $c(a4) ; bne.w $14fea */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x014FCE move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x014FD2 andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_014FEA;                        /* 0x014FD6 bne.b $14fea */
    if (play_sound(m, r, 0xABu, 0x014FE6u) < 0) return -1;             /* 0x014FD8..0x014FE6 jsr $7c16.l, sound 0xAB */
L_014FEA:
    push_long(m, r, 0x014FEEu);                                        /* 0x014FEA jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_014FEE:
    goto L_014FC0;                                                     /* 0x014FEE bra.b $14fc0 */
L_014FF0:
    if (play_sound(m, r, 0xB4u, 0x014FFEu) < 0) return -1;             /* 0x014FF0..0x014FFE jsr $7c16.l, sound 0xB4 */
    r->d[0] = 0x0u;                                                    /* 0x015002 moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], 0x0040u);                              /* 0x015004 move.w #$40, d1 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_015012;             /* 0x015008..0x01500E btst.b #$0, $c(a2) ; beq.b $15012 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));   /* 0x015010 neg.w d1 */
L_015012:
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, a2 + 0x04u))); /* 0x015012 add.w $4(a2), d1 */
    push_long(m, r, 0x01501Cu);                                        /* 0x015016 jsr $4d7d6.l */
    if (spark(m, r) < 0) return -1;
    r->a[4] += 0x1Au;                                                  /* 0x01501C lea.l $1a(a4), a4 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x015020 clr.l $34(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x015024 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x015028 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01502C clr.w $62(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                           /* 0x015030 clr.w $a8(a2) */
L_015034:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_015046;                      /* 0x015034..0x015038 tst.w $5e(a2) ; bne.b $15046 */
    wr8(m, a2 + 0x67u, 0xFFu);                                         /* 0x01503A move.b #$ff, $67(a2) */
    push_long(m, r, 0x015044u);                                        /* 0x015040 jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_015044:
    goto L_015034;                                                     /* 0x015044 bra.b $15034 */
L_015046:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x015046 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01504A clr.w $5e(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x01504E..0x015054 move.w $bc(a2), $1c(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
}
