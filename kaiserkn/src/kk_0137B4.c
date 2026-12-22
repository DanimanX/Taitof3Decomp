/* ROM 0x0137B4: fighter action task segment (set anim 0x68, D7=5, init physics, call 0x0076F0, loop via 0x0066DE yielding at 0x000A86). */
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

/* jsr $66de.w: per-frame wait of the fighters; the usual path leaves through jsr $a86 (yield) and the task
 * goes on at the return address in a later frame. Kk_0066DE returns -1 just before that yield and keeps only the
 * low word of D0 from 0x03C558: redo the high halves here. 1 = yielded, 0 = it came back, -1 = not covered. */
static int frame(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], hi = r->d[0] & 0xFFFF0000u, a2 = r->a[2], hb, e, n, i;

    if (Kk_0066DE(m, r) >= 0) return 0;
    if (r->a[7] != sp) return -1;
    if ((rd8(m, a2) & 0x04u) == 0u && (hb = rd32(m, r->a[4] + 8u)) != 0u) {
        if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) {
            n = (uint32_t)rd16(m, hb) + 1u;
            e = rd32(m, r->a[5] + 0x40F8u) - n * 8u;
            for (i = 0; i < n; i++) {
                uint16_t x = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, hb + 2u + i * 8u) - rd16(m, hb + 4u + i * 8u));
                wr16(m, e + i * 8u, x);
                hi = (uint32_t)x << 16;
            }
        }
        r->d[0] = hi | (r->d[0] & 0xFFFFu);
    }
    push_word(m, r, 1u);
    push_long(m, r, 0x0000690Au);
    r->pc = 0x000A86u;
    return 1;
}

int Kk_0137B4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01384Cu: goto L_01384C;
    default: goto L_0137B4;
    }
L_0137B4:
    wr16(m, a2 + 0x5Au, 0x0068u);                                      /* 0x0137B4 move.w #$68, $5a(a2) */
    r->d[7] = 0x5u;                                                    /* 0x0137BA moveq #$5, d7 */
    push_long(m, r, 0x0137C0u);                                        /* 0x0137BC jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0137C0 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0137C4 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0137C8 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0137CC clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0137D0 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x0137D4 clr.w $9a(a2) */
    wr16(m, a2 + 0x5Cu, 0x0001u);                                      /* 0x0137D8 move.w #$1, $5c(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x0137DE move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x0137E4 clr.w $54(a2) */
    push_long(m, r, 0x0137ECu);                                        /* 0x0137E8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    r->d[6] = 0x0u;                                                    /* 0x0137EC moveq #$0, d6 */
L_0137EE:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_013852;                      /* 0x0137EE..0x0137F2 tst.w $5e(a2) ; bne.b $13852 */
    if ((rd8(m, a2 + 0x03u) & 0x08u) != 0u) goto L_01382E;             /* 0x0137F4..0x0137FA btst.b #$3, $3(a2) ; bne.b $1382e */
    if (rd8(m, r->a[4] + 0x06u) != 0x04u) goto L_01382E;               /* 0x0137FC..0x013802 cmpi.b #$4, $6(a4) ; bne.b $1382e */
    if (play_sound(m, r, 0x0Bu, 0x013812u) < 0) return -1;             /* 0x013804..0x013812 jsr $7c16.l, sound 0x0B */
    if (play_sound(m, r, 0x8Bu, 0x013824u) < 0) return -1;             /* 0x013816..0x013824 jsr $7c16.l, sound 0x8B */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x08u));         /* 0x013828 bset.b #$3, $3(a2) */
L_01382E:
    if ((uint16_t)r->d[6] != 0u) goto L_013844;                        /* 0x01382E..0x013830 tst.w d6 ; bne.b $13844 */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_013844;               /* 0x013832..0x013838 cmpi.b #$1, $6(a4) ; bne.b $13844 */
    wr16(m, rd32(m, a2 + 0x30u) + 0x58u, (uint16_t)r->d[7]);           /* 0x01383A move.w d7, ([$30, a2], $58) */
    r->d[6] = 0xFFFFFFFFu;                                             /* 0x013842 moveq #$ff, d6 */
L_013844:
    push_long(m, r, r->d[6]);                                          /* 0x013844 movem.l d6, -(a7) */
    push_long(m, r, 0x01384Cu);                                        /* 0x013848 jsr $66de.w */
    { int k = frame(m, r); if (k != 0) return k < 0 ? -1 : 0; }
L_01384C:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x01384C movem.l (a7)+, d6 */
    r->a[7] += 4u;
    goto L_0137EE;                                                     /* 0x013850 bra.b $137ee */
L_013852:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xF7u));         /* 0x013852 bclr.b #$3, $3(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x013858 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01385C..0x013860 clr.w $5e(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
}
