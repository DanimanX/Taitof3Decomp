/* ROM 0x0AB9D8: update all 72 items at A5-0x55B8 (0x40 apart), update HUD/score
 * via 0x0A98E8 if A5+0x1E2 != A5+0xF8, and call 0x0B2E60. */
#include "bb_auto.h"

/* ROM 0x0AC80C: item state 5: count down word timer +0x26 and return. */
static int h_0AC80C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t t = rd16(m, a4 + 0x26u);

    wr16(m, a4 + 0x26u, (uint16_t)(t - 1u));    /* 0x0AC80C subq.w #1,$26(a4) */
    if (t == 0u) {                             /* 0x0AC810 (no capture reaches it yet, not counted) */
        return -1;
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

int Bb_0AB9D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = a5 - 0x55B8u;   /* 0x0AB9D8 */
    int i;
    uint16_t d0;

    for (i = 0x47; i >= 0; i--) {              /* 0x0AB9DC move.w #$47,d7 ... dbra */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)i;
        r->a[4] = a4;
        if (rd8(m, a4) & 0x80u) {              /* 0x0AB9E0 btst #7,(a4) ; beq */
            wr32(m, a4 + 0x1Au, rd32(m, a4 + 0x06u)); /* 0x0AB9E6 */
            wr32(m, a4 + 0x1Eu, rd32(m, a4 + 0x0Au)); /* 0x0AB9EC */
            d0 = rd8(m, a4 + 0x24u);           /* 0x0AB9F2-0x0AB9F6 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            push_long(m, r, 0x000ABA00u);      /* 0x0AB9FA jsr ([$ab4d0,pc,d0.w*4]) */
            switch (d0) {
            case 0x05u:
                if (h_0AC80C(m, r) < 0) return -1;
                break;
            case 0x15u:
                /* 0x0ACA3C (no capture reaches it yet, not counted) */
                if (Bb_0ACA3C(m, r) < 0) return -1;
                break;
            case 0x0Eu:
            case 0x17u:
                /* 0x0ACB0E (no capture reaches it yet, not counted) */
                if (Bb_0ACB0E(m, r) < 0) return -1;
                break;
            case 0x2Eu:
                /* 0x0AD974 (no capture reaches it yet, not counted) */
                if (Bb_0AD974(m, r) < 0) return -1;
                break;
            case 0x2Fu:
                /* 0x0AD99C (no capture reaches it yet, not counted) */
                if (Bb_0AD99C(m, r) < 0) return -1;
                break;
            case 0x30u:
                /* 0x0AD9AA (no capture reaches it yet, not counted) */
                if (Bb_0AD9AA(m, r) < 0) return -1;
                break;
            default:
                return -1;
            }
        }
        a4 += 0x40u;                           /* 0x0ABA00 */
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu;
    r->a[4] = a4;
    d0 = rd16(m, a5 + 0x1E2u);                 /* 0x0ABA0A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 != rd16(m, a5 + 0x0F8u)) {          /* 0x0ABA0E-0x0ABA12 */
        push_long(m, r, 0x000ABA1Au);          /* 0x0ABA14 jsr 0x0A98E8 */
        if (Bb_0A98E8(m, r) < 0) return -1;
    }
    push_long(m, r, 0x000ABA20u);              /* 0x0ABA1A jsr 0x0B2E60 */
    if (Bb_0B2E60(m, r) < 0) return -1;
    r->a[7] += 4u;                             /* 0x0ABA20 rts */
    return 0;
}
