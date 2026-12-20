/* ROM 0x00FA4E: start fighter move 0x4B (table 0x00EE60 entry 48, D6=2), clear velocities, face
 * opponent, and step 0x0066DE until it yields at 0x006906. */
#include "kk_auto.h"

/* 0x03C558 keeps D0 as a long; Kk_0066DE's static copy truncates it to a word, so redo the high
 * halves of the hitbox entries and of D0 (same fix as kk_00FA3A/kk_00FA44). hi = D0's high word before. */
static void s_fix_03c558(const f3mem_t *m, f3regs_t *r, uint32_t hi)
{
    uint32_t a2 = r->a[2], hb, e, n, i;
    if (rd8(m, a2) & 0x04u) return;                     /* 0x0068DE: not called */
    hb = rd32(m, r->a[4] + 8u);
    if (hb == 0u) return;                               /* 0x03C56C */
    if (!(rd8(m, a2 + 0x0Cu) & 0x01u)) {                /* 0x03C5A8..0x03C5BC */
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

int Kk_00FA4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->d[6] = 2u;                                       /* 0x00FA4E moveq #$2, d6 */
    wr16(m, a2 + 0x5Au, 0x004Bu);                       /* 0x00FA50 move.w #$4b, $5a(a2) */

    push_long(m, r, 0x0000FA6Eu);                       /* 0x00FA56 bra.b $fa6a ; 0x00FA6A jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;

    wr32(m, a2 + 0x34u, 0u);                            /* 0x00FA6E clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                            /* 0x00FA72 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                            /* 0x00FA76 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                            /* 0x00FA7A clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0001u);                       /* 0x00FA7E move.w #$1, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                            /* 0x00FA84 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                            /* 0x00FA88 clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                       /* 0x00FA8C move.w #$b, $10(a2) */

    push_long(m, r, 0x0000FA96u);                       /* 0x00FA92 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;

    for (;;) {
        uint32_t sp, hi;

        if (rd16(m, a2 + 0x5Eu) != 0u) {                /* 0x00FA96..0x00FA9A tst.w $5e(a2) ; bne.w $fb24 */
            /* 0x00FB24 (no capture reaches it yet, not counted) */
            r->pc = 0x0000FB24u;
            return -1;
        }

        if ((rd8(m, a2 + 2u) & 0x08u) == 0u &&          /* 0x00FA9E..0x00FAA4 btst.b #$3, $2(a2) ; bne.b $fafa */
            rd8(m, r->a[4] + 6u) != 0u) {               /* 0x00FAA6..0x00FAAA tst.b $6(a4) ; beq.b $fafa */
            /* 0x00FAAC..0x00FAF4 (no capture reaches it yet, not counted) */
            uint32_t a0 = rd32(m, a2 + 0x2Cu);
            r->a[0] = a0;
            wr32(m, a0 + 0x2Cu, a2);
            wr8(m, a0 + 1u, 0x80u);
            if (rd16(m, a2 + 0x14u) != 6u) {
                wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x40u));
            }
            wr16(m, a0 + 4u, rd16(m, a2 + 4u));
            wr16(m, a0 + 0x0Cu, rd16(m, a2 + 0x0Cu));
            wr16(m, a0 + 0x12u, rd16(m, a2 + 0x12u));
            wr16(m, a0 + 0x56u, (uint16_t)r->d[6]);
            wr16(m, a0 + 0x14u, 0x0019u);
            wr16(m, a0 + 0x1Au, 0u);
            push_long(m, r, a0);
            push_word(m, r, 0x0019u);
            push_long(m, r, 0x0000FAF2u);
            if (Kk_000C3E(m, r) < 0) return -1;
            r->a[7] += 6u;
            wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) | 0x08u));
        }

        if (rd16(m, a2 + 0x62u) == 0x0015u) {           /* 0x00FAFA..0x00FB00 cmpi.w #$15, $62(a2) ; bne.b $fb14 */
            /* 0x00FB02..0x00FB10 (no capture reaches it yet, not counted) */
            push_long(m, r, r->d[0]);
            r->d[0] = set_word(r->d[0], 0x0080u);
            push_long(m, r, 0x0000FB10u);
            if (Kk_007C16(m, r) < 0) return -1;
            r->d[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }

        push_long(m, r, r->d[6]);                       /* 0x00FB14 movem.l d6, -(a7) */
        sp = r->a[7];
        hi = r->d[0] & 0xFFFF0000u;
        push_long(m, r, 0x0000FB1Cu);                   /* 0x00FB18 jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            if (r->a[7] != sp - 4u) return -1;
            s_fix_03c558(m, r, hi);
            push_word(m, r, 1u);                        /* 0x006902 move.w #1, -(a7) */
            push_long(m, r, 0x0000690Au);               /* 0x006906 jsr $a86.w */
            r->pc = 0x000A86u;
            return 0;
        }
        r->d[6] = rd32(m, r->a[7]);                     /* 0x00FB1C movem.l (a7)+, d6 */
        r->a[7] += 4u;                                  /* 0x00FB20 bra.w $fa96 */
    }
}
