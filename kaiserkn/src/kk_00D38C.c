/* ROM 0x00D38C: reset fighter velocity/state fields on A2, exit to A2+0x78 when A2+0x5E is set, else loop Kk_0066DE (handling yield at 0x000A86, Kk_02AE04, Kk_006A32, A4 table reload with +4 when A2+0x67 bit 1 clear, and periodic Kk_000CC4 spawn). */
#include "kk_auto.h"

/* 0x03C558 keeps D0 as a long; Kk_0066DE's static copy truncates it to a word, so redo the high
 * halves of the hitbox entries and of D0 (same fix as kk_00D7BC / kk_014F62). */
static void s_fix_03c558_00D38C(const f3mem_t *m, f3regs_t *r, uint32_t hi)
{
    uint32_t a2 = r->a[2], hb, e, n, i;
    if (rd8(m, a2) & 0x04u) return;                                /* 0x0068DE: not called */
    hb = rd32(m, r->a[4] + 8u);
    if (hb == 0u) return;                                          /* 0x03C56C */
    if (!(rd8(m, a2 + 0x0Cu) & 0x01u)) {                           /* 0x03C5A8..0x03C5BC */
        n = (uint32_t)rd16(m, hb) + 1u;
        e = rd32(m, r->a[5] + 0x40F8u) - n * 8u;
        for (i = 0; i < n; i++) {
            uint16_t x = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, hb + 2u + i * 8u) - rd16(m, hb + 4u + i * 8u));
            wr16(m, e + i * 8u, x);
            hi = (uint32_t)x << 16;
        }
        r->d[0] = (r->d[0] & 0x0000FFFFu) | hi;
    }
}

int Kk_00D38C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t sp;
    uint32_t hi;
    uint16_t d0w;

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x80u));          /* 0x00D38C bclr.b #$7, $3(a2) */
    wr32(m, a2 + 0x08u, 0u);                                       /* 0x00D392 clr.l $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x00D396 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x00D39A clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x00D39E clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x00D3A2 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x00D3A6 clr.w $62(a2) */
    wr16(m, a2 + 0x9Eu, 0u);                                       /* 0x00D3AA clr.w $9e(a2) */
    wr16(m, a2 + 0xB6u, 0u);                                       /* 0x00D3AE clr.w $b6(a2) */

    for (;;) {
        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x00D3B2..0x00D3B6 tst.w $5e(a2) ; beq.b $d3c8 */
        L_D3B8:
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x00D3B8 clr.w $5e(a2) */
            wr16(m, a2 + 0xA6u, 0x0014u);                          /* 0x00D3BC move.w #$14, $a6(a2) */
            r->a[0] = rd32(m, a2 + 0x78u);                         /* 0x00D3C2 movea.l $78(a2), a0 */
            r->pc = 0x0000D3C6u;
            return 0;                                              /* 0x00D3C6 jmp (a0) */
        }

        sp = r->a[7];
        hi = r->d[0] & 0xFFFF0000u;
        push_long(m, r, 0x0000D3CCu);                              /* 0x00D3C8 jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            if (r->a[7] != sp - 4u) {
                return -1;
            }
            s_fix_03c558_00D38C(m, r, hi);
            push_word(m, r, 1u);                                   /* 0x006902 move.w #$1, -(a7) */
            push_long(m, r, 0x0000690Au);                          /* 0x006906 jsr $a86.w */
            r->pc = 0x00000A86u;
            return 0;
        }

        /* 0x00D3CC..0x00D430 (no capture reaches it yet, not counted) */
        if (rd8(m, r->a[4] + 6u) != 0u) {                          /* 0x00D3CC..0x00D3D0 tst.b $6(a4) ; beq.b $d3fe */
            if ((rd8(m, a2 + 2u) & 0x80u) != 0u) {                 /* 0x00D3D2..0x00D3D8 btst.b #$7, $2(a2) ; beq.b $d3e2 */
                push_long(m, r, 0x0000D3E0u);                      /* 0x00D3DA jsr $2ae04.l */
                if (Kk_02AE04(m, r) < 0) {
                    return -1;
                }
                if ((r->sr & 4u) == 0u) {                          /* 0x00D3E0 bne.b $d3b8 */
                    goto L_D3B8;
                }
            }
            push_long(m, r, 0x0000D3E6u);                          /* 0x00D3E2 jsr $6a32.w */
            if (Kk_006A32(m, r) < 0) {
                return -1;
            }
            if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                 /* 0x00D3E6..0x00D3EC btst.b #$5, $1(a2) ; beq.b $d3fe */
                wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u)); /* 0x00D3EE bclr.b #$5, $1(a2) */
                wr16(m, a2 + 0xA6u, 0u);                           /* 0x00D3F4 clr.w $a6(a2) */
                r->a[0] = rd32(m, a2 + 0x78u);                     /* 0x00D3F8 movea.l $78(a2), a0 */
                r->pc = 0x0000D3FCu;
                return 0;                                          /* 0x00D3FC jmp (a0) */
            }
        }

        d0w = (uint16_t)(rd16(m, a2 + 0x1Au) - 1u);                /* 0x00D3FE..0x00D402 move.w $1a(a2), d0 ; subq.w #$1, d0 */
        if ((rd8(m, a2 + 0x67u) & 0x02u) == 0u) {                  /* 0x00D404..0x00D40A btst.b #$1, $67(a2) ; bne.b $d40e */
            d0w = (uint16_t)(d0w + 4u);                            /* 0x00D40C addq.w #$4, d0 */
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->a[4] = rd32(m, a2 + 0x28u);                             /* 0x00D40E movea.l $28(a2), a4 */
        r->a[4] = rd32(m, r->a[4] + (uint32_t)(int16_t)d0w * 4u);  /* 0x00D412 movea.l (a4, d0.w * 4), a4 */
        d0w = (uint16_t)(rd16(m, a2 + 0x62u) & 7u);                /* 0x00D416..0x00D41A move.w $62(a2), d0 ; andi.w #$7, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {                                           /* 0x00D41E bne.b $d3b2 */
            d0w = rd16(m, a2 + 4u);                                /* 0x00D420 move.w $4(a2), d0 */
            r->d[0] = set_word(r->d[0], d0w);
            push_long(m, r, r->d[0]);                              /* 0x00D424 move.l d0, -(a7) */
            push_word(m, r, 0x0026u);                              /* 0x00D426 move.w #$26, -(a7) */
            push_long(m, r, 0x0000D42Eu);                          /* 0x00D42A jsr $cc4.w */
            if (Kk_000CC4(m, r) < 0) {
                return -1;
            }
            r->a[7] += 6u;                                         /* 0x00D42E addq.l #$6, a7 */
        }
    }
}
