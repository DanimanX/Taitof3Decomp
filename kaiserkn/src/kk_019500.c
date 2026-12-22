/* ROM 0x019500: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x0183E2: 0x019500 (move 33), 0x019508 (move 34), 0x019510 (move 35), 0x019518 (move 36), 0x019520 (move 37). */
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

int Kk_019500(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x019508u: goto L_019508;
    case 0x019510u: goto L_019510;
    case 0x019518u: goto L_019518;
    case 0x019520u: goto L_019520;
    case 0x01958Eu: goto L_01958E;
    default: goto L_019500;
    }
L_019500:
    wr16(m, a2 + 0x5Au, 0x0053u);                                      /* 0x019500..0x019506 move.w #$53, $5a(a2) ; bra.b $19526 */
    goto L_019526;
L_019508:
    wr16(m, a2 + 0x5Au, 0x0054u);                                      /* 0x019508..0x01950E move.w #$54, $5a(a2) ; bra.b $19526 */
    goto L_019526;
L_019510:
    wr16(m, a2 + 0x5Au, 0x0055u);                                      /* 0x019510..0x019516 move.w #$55, $5a(a2) ; bra.b $19526 */
    goto L_019526;
L_019518:
    wr16(m, a2 + 0x5Au, 0x0056u);                                      /* 0x019518..0x01951E move.w #$56, $5a(a2) ; bra.b $19526 */
    goto L_019526;
L_019520:
    wr16(m, a2 + 0x5Au, 0x0057u);                                      /* 0x019520 move.w #$57, $5a(a2) */
L_019526:
    push_long(m, r, 0x01952Au);                                        /* 0x019526 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_01952A:
    push_long(m, r, 0x01952Eu);                                        /* 0x01952A jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01952E clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x019532 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x019536 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01953A clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0005u);                                      /* 0x01953E move.w #$5, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x019544 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x019548 clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01954C move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x019552 clr.w $54(a2) */
L_019556:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_019590;                      /* 0x019556..0x01955A tst.w $5e(a2) ; bne.b $19590 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x01955C move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x019560 andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_01958A;                        /* 0x019564 bne.b $1958a */
    if (play_sound(m, r, 0x50u, 0x019574u) < 0) return -1;             /* 0x019566..0x019574 jsr $7c16.l, sound 0x50 */
    if (play_sound(m, r, 0xAFu, 0x019586u) < 0) return -1;             /* 0x019578..0x019586 jsr $7c16.l, sound 0xAF */
L_01958A:
    push_long(m, r, 0x01958Eu);                                        /* 0x01958A jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01958E:
    goto L_019556;                                                     /* 0x01958E bra.b $19556 */
L_019590:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x019590 clr.w $5e(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x5Au));                  /* 0x019594 move.w $5a(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0053u)); /* 0x019598 subi.w #$53, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, 0x0195BFu + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x01959C move.b $195bf(pc, d0.w), d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x0195BAu + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x0195A0 move.b $195ba(pc, d0.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x0195A4 andi.w #$ff, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x00FFu)); /* 0x0195A8 andi.w #$ff, d1 */
    push_long(m, r, 0x0195B0u);                                        /* 0x0195AC jsr $78c0.w */
    if (Kk_0078C0(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] < 0) { r->pc = 0x0195C8u; return 0; } /* 0x0195B0..0x0195B2 tst.w d0 ; bmi.w $195c8 */
    goto L_01952A;                                                     /* 0x0195B6 bra.w $1952a */
}
