/* ROM 0x011D38: fighter airborne grab loop: latch the partner fighter, then animate until landing. */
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

int Kk_011D38(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x011DDAu: goto L_011DDA;
    default: goto L_011D38;
    }
L_011D38:
    if (rd32(m, a2 + 0x08u) == 0u) goto L_011DE2;                      /* 0x011D38..0x011D3C tst.l $8(a2) ; beq.w $11de2 */
    if ((rd8(m, a2 + 0x02u) & 0x08u) != 0u) goto L_011DA2;             /* 0x011D40..0x011D46 btst.b #$3, $2(a2) ; bne.b $11da2 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_011DA2;                  /* 0x011D48..0x011D4C tst.b $6(a4) ; beq.b $11da2 */
    r->a[0] = rd32(m, a2 + 0x2Cu);                                     /* 0x011D4E movea.l $2c(a2), a0 */
    wr32(m, r->a[0] + 0x2Cu, a2);                                      /* 0x011D52 move.l a2, $2c(a0) */
    wr8(m, r->a[0] + 0x01u, 0x80u);                                    /* 0x011D56 move.b #$80, $1(a0) */
    if (rd16(m, a2 + 0x14u) == 0x0006u) goto L_011D6A;                 /* 0x011D5C..0x011D62 cmpi.w #$6, $14(a2) ; beq.b $11d6a */
    wr8(m, r->a[0] + 0x01u, (uint8_t)(rd8(m, r->a[0] + 0x01u) | 0x40u)); /* 0x011D64 bset.b #$6, $1(a0) */
L_011D6A:
    wr16(m, r->a[0] + 0x04u, rd16(m, a2 + 0x04u));                     /* 0x011D6A move.w $4(a2), $4(a0) */
    wr16(m, r->a[0] + 0x08u, rd16(m, a2 + 0x08u));                     /* 0x011D70 move.w $8(a2), $8(a0) */
    wr16(m, r->a[0] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x011D76 move.w $c(a2), $c(a0) */
    wr16(m, r->a[0] + 0x12u, rd16(m, a2 + 0x12u));                     /* 0x011D7C move.w $12(a2), $12(a0) */
    wr16(m, r->a[0] + 0x56u, (uint16_t)r->d[6]);                       /* 0x011D82 move.w d6, $56(a0) */
    wr16(m, r->a[0] + 0x14u, 0x001Bu);                                 /* 0x011D86 move.w #$1b, $14(a0) */
    wr16(m, r->a[0] + 0x1Au, 0u);                                      /* 0x011D8C clr.w $1a(a0) */
    push_long(m, r, r->a[0]);                                          /* 0x011D90 move.l a0, -(a7) */
    push_word(m, r, 0x001Bu);                                          /* 0x011D92 move.w #$1b, -(a7) */
    push_long(m, r, 0x011D9Au);                                        /* 0x011D96 jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x011D9A addq.l #$6, a7 */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x08u));         /* 0x011D9C bset.b #$3, $2(a2) */
L_011DA2:
    if (rd16(m, a2 + 0x40u) != 0u) goto L_011DB8;                      /* 0x011DA2..0x011DA6 tst.w $40(a2) ; bne.b $11db8 */
    if (rd8(m, r->a[4] + 0x06u) != 0x03u) goto L_011DB8;               /* 0x011DA8..0x011DAE cmpi.b #$3, $6(a4) ; bne.b $11db8 */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x011DB0 move.l #$ffffc000, $40(a2) */
L_011DB8:
    if (rd16(m, a2 + 0x62u) != 0x000Bu) goto L_011DD2;                 /* 0x011DB8..0x011DBE cmpi.w #$b, $62(a2) ; bne.b $11dd2 */
    if (play_sound(m, r, 0x92u, 0x011DCEu) < 0) return -1;             /* 0x011DC0..0x011DCE jsr $7c16.l, sound 0x92 */
L_011DD2:
    push_long(m, r, r->d[6]);                                          /* 0x011DD2 movem.l d6, -(a7) */
    push_long(m, r, 0x011DDAu);                                        /* 0x011DD6 jsr $66de.w */
    { int k = frame(m, r); if (k != 0) return k < 0 ? -1 : 0; }
L_011DDA:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x011DDA movem.l (a7)+, d6 */
    r->a[7] += 4u;
    goto L_011D38;                                                     /* 0x011DDE bra.w $11d38 */
L_011DE2:
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xF7u));         /* 0x011DE2..0x011DE8 bclr.b #$3, $2(a2) ; jmp $5a74.w */
    r->pc = 0x005A74u; return 0;
}
