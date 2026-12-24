/* ROM 0x01E870: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01E0A2: 0x01E870 (move 2B), 0x01E874 (move 2C). */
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

int Kk_01E870(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01E948u: goto L_01E948;
    case 0x01E8BAu: goto L_01E8BA;
    case 0x01E8ECu: goto L_01E8EC;
    case 0x01E924u: goto L_01E924;
    case 0x01E874u: goto L_01E874;
    case 0x01E94Eu: goto L_01E94E;
    default: goto L_01E870;
    }
L_01E870:
    r->pc = 0x00609Cu; return 0;                                       /* 0x01E870 jmp $609c.w */
L_01E874:
    wr16(m, a2 + 0x5Au, 0x0048u);                                      /* 0x01E874 move.w #$48, $5a(a2) */
    push_long(m, r, 0x01E87Eu);                                        /* 0x01E87A jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x01E87E bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x08u, 0x004Cu);                                      /* 0x01E884 move.w #$4c, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01E88A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01E88E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01E892 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01E896 clr.l $40(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01E89A clr.w $54(a2) */
    wr16(m, a2 + 0x5Cu, 0x0006u);                                      /* 0x01E89E move.w #$6, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01E8A4 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01E8A8 move.w #$b, $10(a2) */
L_01E8AE:
    if (rd8(m, r->a[4] + 0x06u) == 0x02u) goto L_01E8BC;               /* 0x01E8AE..0x01E8B4 cmpi.b #$2, $6(a4) ; beq.b $1e8bc */
    push_long(m, r, 0x01E8BAu);                                        /* 0x01E8B6 jsr $1e948(pc) */
    goto L_01E948;
L_01E8BA:
    goto L_01E8AE;                                                     /* 0x01E8BA bra.b $1e8ae */
L_01E8BC:
    if (play_sound(m, r, 0xAEu, 0x01E8CAu) < 0) return -1;             /* 0x01E8BC..0x01E8CA jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x63u, 0x01E8DCu) < 0) return -1;             /* 0x01E8CE..0x01E8DC jsr $7c16.l, sound 0x63 */
L_01E8E0:
    if (rd8(m, r->a[4] + 0x06u) == 0x01u) goto L_01E8EE;               /* 0x01E8E0..0x01E8E6 cmpi.b #$1, $6(a4) ; beq.b $1e8ee */
    push_long(m, r, 0x01E8ECu);                                        /* 0x01E8E8 jsr $1e948(pc) */
    goto L_01E948;
L_01E8EC:
    goto L_01E8E0;                                                     /* 0x01E8EC bra.b $1e8e0 */
L_01E8EE:
    r->d[0] = 0xFFFD0000u;                                             /* 0x01E8EE move.l #$fffd0000, d0 */
    r->d[1] = 0xFFFFFFA8u;                                             /* 0x01E8F4 moveq #$a8, d1 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01E902;             /* 0x01E8F6..0x01E8FC btst.b #$0, $c(a2) ; bne.b $1e902 */
    r->d[0] = 0u - r->d[0];                                            /* 0x01E8FE neg.l d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));   /* 0x01E900 neg.w d1 */
L_01E902:
    wr16(m, a2 + 0x04u, (uint16_t)(rd16(m, a2 + 0x04u) + (uint16_t)r->d[1])); /* 0x01E902 add.w d1, $4(a2) */
    wr32(m, a2 + 0x34u, r->d[0]);                                      /* 0x01E906 move.l d0, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0x60000u);                                     /* 0x01E90A move.l #$60000, $3c(a2) */
    wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                          /* 0x01E912 move.l $50(a2), $40(a2) */
L_01E918:
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_01E926;              /* 0x01E918..0x01E91C tst.l $8(a2) ; ble.w $1e926 */
    push_long(m, r, 0x01E924u);                                        /* 0x01E920 jsr $1e948(pc) */
    goto L_01E948;
L_01E924:
    goto L_01E918;                                                     /* 0x01E924 bra.b $1e918 */
L_01E926:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01E926..0x01E92A clr.w $5c(a2) ; jmp $5a70.w */
    r->pc = 0x005A70u; return 0;
L_01E948:
    push_long(m, r, r->a[1]);                                          /* 0x01E948 move.l a1, -(a7) */
    push_long(m, r, 0x01E94Eu);                                        /* 0x01E94A jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01E94E:
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x01E94E movea.l (a7)+, a1 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x01E950 rts */
    r->a[7] += 4u;
    if (r->pc == 0x01E8BAu) goto L_01E8BA;
    if (r->pc == 0x01E8ECu) goto L_01E8EC;
    if (r->pc == 0x01E924u) goto L_01E924;
    return 0;
}
