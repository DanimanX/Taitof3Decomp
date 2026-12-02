/* ROM 0x0AC7C8: item state 0x0D: clear pending player flags via 0x0AA2B0,
 * count down byte timer +0x26 (calling 0x0AF03A on underflow), and run the
 * shared item animation/pickup tail at 0x0AC814. */
#include "bb_auto.h"

/* ROM 0x0AA2B0: check bits 7 and 6 of A5+0x6A61; if set, clear them and clear
 * item (A4) when its word +6 matches 0x0AA278[i] (0x20 / 0x120). */
static void h_0AA2B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4], sp = r->a[7];
    uint32_t sv0 = r->d[0], sv1 = r->d[1];
    int i;

    wr32(m, sp - 8u, sv0); wr32(m, sp - 4u, sv1); /* 0x0AA2B0 movem.l d0-d1,-(a7) */
    r->a[7] = sp - 8u;
    for (i = 1; i >= 0; i--) {                 /* 0x0AA2B4 move.w #1,d0 ... dbra */
        uint8_t mask = (uint8_t)(1u << (i + 6)); /* 0x0AA2B8-0x0AA2BA bit 7, 6 */
        uint8_t v = rd8(m, a5 + 0x6A61u);

        if (v & mask) {                        /* 0x0AA2BC bclr.b d1,$6a61(a5) ; beq */
            /* 0x0AA2C2 (no capture reaches it yet, not counted) */
            wr8(m, a5 + 0x6A61u, (uint8_t)(v & ~mask));
            if (rd16(m, a4 + 6u) == rd16(m, 0x000AA278u + (uint32_t)i * 2u))
                wr32(m, a4, 0u);
        }
    }
    r->d[0] = sv0; r->d[1] = sv1;              /* 0x0AA2D2 movem.l (a7)+ */
    r->a[7] = sp + 4u;                         /* 0x0AA2D6 rts */
}

int Bb_0AC7C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t c;

    push_long(m, r, 0x000AC7CEu);              /* 0x0AC7C8 jsr 0x0AA2B0 */
    h_0AA2B0(m, r);
    c = rd8(m, a4 + 0x26u);
    wr8(m, a4 + 0x26u, (uint8_t)(c - 1u));     /* 0x0AC7CE subq.b #1,$26(a4) */
    if (c == 0u) {                             /* 0x0AC7D2 bcc */
        push_long(m, r, 0x000AC7D8u);          /* 0x0AC7D4 bsr.w 0x0AF03A */
        if (Bb_0AF03A(m, r) < 0) return -1;
    }
    if (rd8(m, a4 + 0x25u) & 0x08u) {          /* 0x0AC814 */
        /* 0x0AC81C (no capture reaches it yet, not counted) */
        r->a[7] -= 4u; wr32(m, r->a[7], a4);
        push_long(m, r, 0x000AC824u);
        if (Bb_0431AE(m, r) < 0) return -1;
        r->a[7] += 4u;
    }
    if (rd8(m, a4 + 0x25u) & 0x01u) {          /* 0x0AC828 bclr #0,$25(a4) */
        /* 0x0AC830 (no capture reaches it yet, not counted) */
        wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) & ~0x01u));
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0AC83A rts */
    return 0;
}
