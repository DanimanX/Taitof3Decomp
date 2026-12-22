/* ROM 0x01B378: spin attack 0x01B2C2, frame loop body: trail sprites and sounds */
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

int Kk_01B378(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01B44Au: goto L_01B44A;
    default: goto L_01B378;
    }
L_01B370:
    if (rd16(m, a2 + 0x5Eu) != 0u) { r->pc = 0x01B452u; return 0; }    /* 0x01B370..0x01B374 tst.w $5e(a2) ; bne.w $1b452 */
L_01B378:
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01B3C4;                  /* 0x01B378..0x01B37C tst.b $6(a4) ; beq.b $1b3c4 */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01B37E movea.l $aa(a2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x01B382 adda.w #$a, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                    /* 0x01B386 move.w d7, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + (uint32_t)((int32_t)(int16_t)r->d[0] * 4))); /* 0x01B388 move.w (a1, d0.w * 4), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, a2 + 0x16u))); /* 0x01B38C add.w $16(a2), d1 */
    wr16(m, r->a[0], (uint16_t)r->d[1]); r->a[0] += 2u;                /* 0x01B390 move.w d1, (a0)+ */
    r->d[1] = set_word(r->d[1], 0xFFF9u);                              /* 0x01B392 move.w #$fff9, d1 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01B3A0;             /* 0x01B396..0x01B39C btst.b #$0, $c(a2) ; bne.b $1b3a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));   /* 0x01B39E neg.w d1 */
L_01B3A0:
    wr16(m, r->a[0], (uint16_t)r->d[1]); r->a[0] += 2u;                /* 0x01B3A0 move.w d1, (a0)+ */
    wr16(m, r->a[0], 0x0036u); r->a[0] += 2u;                          /* 0x01B3A2 move.w #$36, (a0)+ */
    wr16(m, r->a[0], 0x000Bu); r->a[0] += 2u;                          /* 0x01B3A6 move.w #$b, (a0)+ */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x12u));                  /* 0x01B3AA move.w $12(a2), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] | rd16(m, a2 + 0x0Cu))); /* 0x01B3AE or.w $c(a2), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[1] + 0x02u + (uint32_t)((int32_t)(int16_t)r->d[0] * 4))); /* 0x01B3B2 move.w $2(a1, d0.w), d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] ^ (uint16_t)r->d[2])); /* 0x01B3B6 eor.w d2, d1 */
    wr16(m, r->a[0], (uint16_t)r->d[1]);                               /* 0x01B3B8 move.w d1, (a0) */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x01B3BA addq.w #$1, d7 */
    if ((int16_t)(uint16_t)r->d[7] < 0x8) goto L_01B3C4;               /* 0x01B3BC..0x01B3C0 cmpi.w #$8, d7 ; blt.b $1b3c4 */
    r->d[7] = 0x0u;                                                    /* 0x01B3C2 moveq #$0, d7 */
L_01B3C4:
    if ((rd8(m, a2 + 0x03u) & 0x08u) != 0u) goto L_01B3EA;             /* 0x01B3C4..0x01B3CA btst.b #$3, $3(a2) ; bne.b $1b3ea */
    if (rd16(m, r->a[4] + 0x0Cu) == 0u) goto L_01B3EA;                 /* 0x01B3CC..0x01B3D0 tst.w $c(a4) ; beq.b $1b3ea */
    if (play_sound(m, r, 0x9Fu, 0x01B3E0u) < 0) return -1;             /* 0x01B3D2..0x01B3E0 jsr $7c16.l, sound 0x9F */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x08u));         /* 0x01B3E4 bset.b #$3, $3(a2) */
L_01B3EA:
    if ((uint16_t)r->d[6] != rd16(m, a2 + 0x62u)) goto L_01B402;       /* 0x01B3EA..0x01B3EE cmp.w $62(a2), d6 ; bne.b $1b402 */
    if (play_sound(m, r, 0x9Eu, 0x01B3FEu) < 0) return -1;             /* 0x01B3F0..0x01B3FE jsr $7c16.l, sound 0x9E */
L_01B402:
    if ((int16_t)rd16(m, a2 + 0x5Au) < 0x67) goto L_01B442;            /* 0x01B402..0x01B408 cmpi.w #$67, $5a(a2) ; blt.b $1b442 */
    if ((int16_t)rd16(m, r->a[3]) < 0) goto L_01B442;                  /* 0x01B40A..0x01B40C tst.w (a3) ; bmi.b $1b442 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x01B40E move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_01B41A;       /* 0x01B412..0x01B416 cmp.w $62(a2), d0 ; bne.b $1b41a */
    r->a[3] += 0x0002u;                                                /* 0x01B418 addq.w #$2, a3 */
L_01B41A:
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01B41A movea.l $aa(a2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x01B41E adda.w #$a, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));                     /* 0x01B422 move.w (a3), d0 */
    if ((int16_t)(uint16_t)r->d[0] <= 0) goto L_01B442;                /* 0x01B424 ble.b $1b442 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x01B426 add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x01B42A move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x01B42C move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x01B430 move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x000Bu); r->a[0] += 2u;                          /* 0x01B434 move.w #$b, (a0)+ */
    r->d[0] = set_word(r->d[0], 0x003Au);                              /* 0x01B438 move.w #$3a, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x01B43C or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x01B440 move.w d0, (a0) */
L_01B442:
    push_long(m, r, r->a[3]);                                          /* 0x01B442 movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x01B44Au);                                        /* 0x01B446 jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_01B44A:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x01B44A movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    goto L_01B370;                                                     /* 0x01B44E bra.w $1b370 */
}
