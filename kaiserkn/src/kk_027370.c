/* ROM 0x027370: palette fade task (0x100 bytes of locals): fades palettes 0x3900/0x4800, then 0x3800/0x3880/0x0440, until D7 is 0 */
#include "kk_auto.h"

/* ROM 0x000CFE: deactivate current task slot and exit to scheduler at 0x000A92. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = rd32(m, 0x0040E162u);                            /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, a6 - 2u, 0u);                                          /* 0x000D04 clr.w -$2(a6) */
    r->a[6] = a6;
    r->pc = 0x000A92u;                                             /* 0x000D08 bra.w $a92 */
    return 0;
}

int Kk_027370(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00027370u: goto L_027370;
    case 0x000273A8u: goto L_0273A8;
    case 0x000273BCu: goto L_0273BC;
    case 0x000273F6u: goto L_0273F6;
    default: goto L_027370;                                            /* the older captures start here without a PC */
    }

L_027370:
    push_long(m, r, r->a[6]);                                          /* 0x027370 link.w a6, #$ff00 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x100u;
    r->d[7] = set_word(r->d[7], 0x00E8u);                              /* 0x027374 move.w #$e8, d7 */
L_027378:
    push_long(m, r, 0x0002737Cu);                                      /* 0x027378 jsr $27476(pc) */
    if (Kk_027476(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x3900u);                              /* 0x02737C move.w #$3900, d0 */
    r->a[0] = 0x00028AC2u;                                             /* 0x027380 lea.l $28ac2(pc), a0 */
    r->d[1] = 0x1Fu;                                                   /* 0x027384 moveq #$1f, d1 */
    r->a[1] = r->a[6] - 0x100u;                                        /* 0x027386 lea.l -$100(a6), a1 */
    push_long(m, r, 0x0002738Eu);                                      /* 0x02738A jsr $29fee(pc) */
    if (Kk_029FEE(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x4800u);                              /* 0x02738E move.w #$4800, d0 */
    r->a[0] = 0x00028AC2u;                                             /* 0x027392 lea.l $28ac2(pc), a0 */
    r->d[1] = 0x1Fu;                                                   /* 0x027396 moveq #$1f, d1 */
    r->a[1] = r->a[6] - 0x80u;                                         /* 0x027398 lea.l -$80(a6), a1 */
    push_long(m, r, 0x000273A0u);                                      /* 0x02739C jsr $29fee(pc) */
    if (Kk_029FEE(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x0273A0 move.w #$1, -(a7) */
    push_long(m, r, 0x000273A8u);                                      /* 0x0273A4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0273A8:
    r->a[7] += 2u;                                                     /* 0x0273A8 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x3800u);                              /* 0x0273AA move.w #$3800, d0 */
    r->a[0] = 0x00028C82u;                                             /* 0x0273AE lea.l $28c82(pc), a0 */
    if (rd16(m, 0x001FFFFEu) != 0x0002u) goto L_0273C0;                /* 0x0273B2..0x0273BA cmpi.w #$2, $1ffffe.l ; bne.b $273c0 */
L_0273BC:
    r->a[0] = 0x00028CC2u;                                             /* 0x0273BC lea.l $28cc2(pc), a0 */
L_0273C0:
    r->d[1] = 0x1Fu;                                                   /* 0x0273C0 moveq #$1f, d1 */
    r->a[1] = r->a[6] - 0x100u;                                        /* 0x0273C2 lea.l -$100(a6), a1 */
    push_long(m, r, 0x000273CAu);                                      /* 0x0273C6 jsr $29fee(pc) */
    if (Kk_029FEE(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x3880u);                              /* 0x0273CA move.w #$3880, d0 */
    r->a[0] = 0x00028A42u;                                             /* 0x0273CE lea.l $28a42(pc), a0 */
    r->d[1] = 0xFu;                                                    /* 0x0273D2 moveq #$f, d1 */
    r->a[1] = r->a[6] - 0x80u;                                         /* 0x0273D4 lea.l -$80(a6), a1 */
    push_long(m, r, 0x000273DCu);                                      /* 0x0273D8 jsr $29fee(pc) */
    if (Kk_029FEE(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x0440u);                              /* 0x0273DC move.w #$440, d0 */
    r->a[0] = 0x000289A0u;                                             /* 0x0273E0 lea.l $289a0(pc), a0 */
    r->d[1] = 0xFu;                                                    /* 0x0273E4 moveq #$f, d1 */
    r->a[1] = r->a[6] - 0x40u;                                         /* 0x0273E6 lea.l -$40(a6), a1 */
    push_long(m, r, 0x000273EEu);                                      /* 0x0273EA jsr $29fee(pc) */
    if (Kk_029FEE(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x0273EE move.w #$1, -(a7) */
    push_long(m, r, 0x000273F6u);                                      /* 0x0273F2 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0273F6:
    r->a[7] += 2u;                                                     /* 0x0273F6 addq.l #$2, a7 */
    if ((uint16_t)r->d[7] == 0u) goto L_02740A;                        /* 0x0273F8..0x0273FA tst.w d7 ; beq.b $2740a */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0018u)); /* 0x0273FC..0x027400 subi.w #$18, d7 ; bpl.w $27378 */
    if ((int16_t)r->d[7] >= 0) goto L_027378;
    r->d[7] = 0u;                                                      /* 0x027404 moveq #$0, d7 */
    goto L_027378;                                                     /* 0x027406 bra.w $27378 */
L_02740A:
    push_long(m, r, 0x0002740Eu);                                      /* 0x02740A jsr $cfe.w */
    return sKk_000CFE(m, r);
}
