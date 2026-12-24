/* ROM 0x0167DA: initialize attack/move anim 0x55 on fighter A2 with velocity (0x80000, 0x50000), play SFX 0x27, face opponent, wait until A4+6 != 0, then launch projectile SFX 0xAE/0x26 and loop until landing (exiting via 0x000A86 inside Kk_0066DE). */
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

int Kk_0167DA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x016860u: goto L_016860;
    case 0x0167EEu: goto L_0167EE;
    case 0x016802u: goto L_016802;
    case 0x016814u: goto L_016814;   /* bra.b from 0x0167C4 (Kk_0167B2) */
    case 0x01685Au: goto L_01685A;
    case 0x0168E2u: goto L_0168E2;
    default: goto L_0167DA;
    }
L_0167DA:
    r->d[6] = 0x80000u;                                                /* 0x0167DA move.l #$80000, d6 */
    r->d[7] = 0x50000u;                                                /* 0x0167E0 move.l #$50000, d7 */
    wr16(m, a2 + 0x5Au, 0x0055u);                                      /* 0x0167E6..0x0167EC move.w #$55, $5a(a2) ; bra.b $16814 */
    goto L_016814;
L_0167EE:
    r->d[6] = 0x50000u;                                                /* 0x0167EE move.l #$50000, d6 */
    r->d[7] = 0x70000u;                                                /* 0x0167F4 move.l #$70000, d7 */
    wr16(m, a2 + 0x5Au, 0x0056u);                                      /* 0x0167FA..0x016800 move.w #$56, $5a(a2) ; bra.b $16814 */
    goto L_016814;
L_016802:
    r->d[6] = 0x70000u;                                                /* 0x016802 move.l #$70000, d6 */
    r->d[7] = 0x70000u;                                                /* 0x016808 move.l #$70000, d7 */
    wr16(m, a2 + 0x5Au, 0x0057u);                                      /* 0x01680E move.w #$57, $5a(a2) */
L_016814:
    push_long(m, r, 0x016818u);                                        /* 0x016814 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x27u, 0x016826u) < 0) return -1;             /* 0x016818..0x016826 jsr $7c16.l, sound 0x27 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01682A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01682E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x016832 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x016836 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0008u);                                      /* 0x01683A move.w #$8, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x016840 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x016844 clr.w $9a(a2) */
    push_long(m, r, 0x01684Cu);                                        /* 0x016848 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_01684C:
    if (rd8(m, r->a[4] + 0x06u) != 0u) goto L_016860;                  /* 0x01684C..0x016850 tst.b $6(a4) ; bne.b $16860 */
    push_long(m, r, r->d[6]);                                          /* 0x016852 movem.l d6, -(a7) */
    push_long(m, r, 0x01685Au);                                        /* 0x016856 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01685A:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x01685A movem.l (a7)+, d6 */
    r->a[7] += 4u;
    goto L_01684C;                                                     /* 0x01685E bra.b $1684c */
L_016860:
    if (play_sound(m, r, 0xAEu, 0x01686Eu) < 0) return -1;             /* 0x016860..0x01686E jsr $7c16.l, sound 0xAE */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x016872 move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x016876 move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x016878 move.w #$26, -(a7) */
    push_long(m, r, 0x016880u);                                        /* 0x01687C jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x016880 addq.l #$6, a7 */
    wr16(m, a2 + 0x08u, 0x0001u);                                      /* 0x016882 move.w #$1, $8(a2) */
    wr32(m, a2 + 0x34u, r->d[6]);                                      /* 0x016888 move.l d6, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01688C clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, r->d[7]);                                      /* 0x016890 move.l d7, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFF8000u);                                  /* 0x016894 move.l #$ffff8000, $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01689C move.w #$b, $10(a2) */
    wr16(m, a2 + 0x1Eu, 0x0044u);                                      /* 0x0168A2 move.w #$44, $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x0168A8 move.w #$30, $a8(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0168AE clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x0168B2 clr.w $54(a2) */
    r->a[3] = 0x0168E8u;                                               /* 0x0168B6 lea.l $168e8(pc), a3 ; DATA 0x0168E8-0x0168F7: table of vertical speeds, read through A3 at 0x0168D0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_0168C6;             /* 0x0168BA..0x0168C0 btst.b #$0, $c(a2) ; beq.b $168c6 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x0168C2 neg.l $34(a2) */
L_0168C6:
    if (rd32(m, a2 + 0x08u) == 0u) goto L_0168F8;                      /* 0x0168C6..0x0168CA tst.l $8(a2) ; beq.b $168f8 */
    r->d[0] = rd32(m, a2 + 0x3Cu);                                     /* 0x0168CC move.l $3c(a2), d0 */
    if (r->d[0] != rd32(m, r->a[3])) goto L_0168DA;                    /* 0x0168D0..0x0168D2 cmp.l (a3), d0 ; bne.b $168da */
    r->a[4] += 0x1Au;                                                  /* 0x0168D4 lea.l $1a(a4), a4 */
    r->a[3] += 0x4u;                                                   /* 0x0168D8 addq.l #$4, a3 */
L_0168DA:
    push_long(m, r, r->a[3]);                                          /* 0x0168DA movem.l a3, -(a7) */
    push_long(m, r, 0x0168E2u);                                        /* 0x0168DE jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0168E2:
    r->a[3] = rd32(m, r->a[7]);                                        /* 0x0168E2 movem.l (a7)+, a3 */
    r->a[7] += 4u;
    goto L_0168C6;                                                     /* 0x0168E6 bra.b $168c6 */
L_0168F8:
    r->a[4] += 0x1Au;                                                  /* 0x0168F8 lea.l $1a(a4), a4 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x0168FC move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x016900 move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x016902 move.w #$26, -(a7) */
    push_long(m, r, 0x01690Au);                                        /* 0x016906 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01690A addq.l #$6, a7 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01690C clr.l $34(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x016910 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x016914 clr.l $40(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x016918 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                           /* 0x01691E clr.w $a8(a2) */
    r->pc = 0x016922u; return 0;
}
