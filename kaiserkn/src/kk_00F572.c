/* ROM 0x00F572, 0x00F58E, 0x00F5BA: move of the character with the table at 0x00EE64, numbers 0x1D to 0x1F: crouching attacks; the last two
 * slide forward at speed 5 and slow down until the script ends. */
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

int Kk_00F572(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x00F58Eu: goto L_00F58E;
    case 0x00F5BAu: goto L_00F5BA;
    case 0x00F654u: goto L_00F654;
    default: goto L_00F572;
    }
L_00F572:
    if (play_sound(m, r, 0xADu, 0x00F580u) < 0) return -1;             /* 0x00F572..0x00F580 jsr $7c16.l, sound 0xAD */
    wr16(m, a2 + 0x5Au, 0x0030u);                                      /* 0x00F584..0x00F58A move.w #$30, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
L_00F58E:
    if (play_sound(m, r, 0xA4u, 0x00F59Cu) < 0) return -1;             /* 0x00F58E..0x00F59C jsr $7c16.l, sound 0xA4 */
    if (play_sound(m, r, 0x83u, 0x00F5AEu) < 0) return -1;             /* 0x00F5A0..0x00F5AE jsr $7c16.l, sound 0x83 */
    wr16(m, a2 + 0x5Au, 0x0031u);                                      /* 0x00F5B2..0x00F5B8 move.w #$31, $5a(a2) ; bra.b $f5e4 */
    goto L_00F5E4;
L_00F5BA:
    if (play_sound(m, r, 0xA4u, 0x00F5C8u) < 0) return -1;             /* 0x00F5BA..0x00F5C8 jsr $7c16.l, sound 0xA4 */
    if (play_sound(m, r, 0x84u, 0x00F5DAu) < 0) return -1;             /* 0x00F5CC..0x00F5DA jsr $7c16.l, sound 0x84 */
    wr16(m, a2 + 0x5Au, 0x0032u);                                      /* 0x00F5DE move.w #$32, $5a(a2) */
L_00F5E4:
    push_long(m, r, 0x00F5E8u);                                        /* 0x00F5E4 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x00F5ECu);                                        /* 0x00F5E8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0xFFFB0000u);                                  /* 0x00F5EC move.l #$fffb0000, $34(a2) */
    wr32(m, a2 + 0x38u, 0x2000u);                                      /* 0x00F5F4 move.l #$2000, $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x00F5FC clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x00F600 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0003u);                                      /* 0x00F604 move.w #$3, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x00F60A clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x00F60E move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x00F614 clr.w $54(a2) */
    r->d[7] = 0x0u;                                                    /* 0x00F618 moveq #$0, d7 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_00F62A;             /* 0x00F61A..0x00F620 btst.b #$0, $c(a2) ; bne.b $f62a */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x00F622 neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x00F626 neg.l $38(a2) */
L_00F62A:
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x00F62A addq.w #$1, d7 */
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_00F640;                      /* 0x00F62C..0x00F630 tst.w $5e(a2) ; beq.b $f640 */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x00F632 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x00F636 clr.w $5e(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x00F63A movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                   /* 0x00F63E jmp (a0) */
    return 0;
L_00F640:
    if (rd32(m, a2 + 0x38u) == 0u) goto L_00F650;                      /* 0x00F640..0x00F644 tst.l $38(a2) ; beq.b $f650 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_00F650;                      /* 0x00F646..0x00F64A tst.l $34(a2) ; bne.b $f650 */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00F64C clr.l $38(a2) */
L_00F650:
    push_long(m, r, 0x00F654u);                                        /* 0x00F650 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_00F654:
    goto L_00F62A;                                                     /* 0x00F654 bra.b $f62a */
}
