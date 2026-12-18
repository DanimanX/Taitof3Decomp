/* ROM 0x02B05A: if A3+0x1A != 0 check range/facing via 0x02B142, else roll non-zero 2-bit PRNG via 0x001FFA, check Kk_02AC2E <= 0x78, and roll PRNG sign to exit to 0x02AE64. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at (A5-0x1E40) and return new word in D0.w. */
static void sKk_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5),d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630,d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553,d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #2,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0,-$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

int Kk_02B05A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w;
    uint8_t d0b;

    for (;;) {
        if (rd16(m, a3 + 0x1Au) != 0u) {                           /* 0x02B05A..0x02B05E tst.w $1a(a3) ; bne.w $2b142 */
            if ((uint16_t)r->d[2] >= 0x0080u) {                    /* 0x02B142..0x02B146 cmpi.w #$80,d2 ; bcc.w $2b03e */
                /* 0x02B03E (no capture reaches it yet, not counted) -> 0x02AB16 -> 0x000A86 */
                return -1;
            }
            d0b = (uint8_t)(rd8(m, a2 + 1u) & 0x03u);              /* 0x02B14A..0x02B14E move.b $1(a2),d0 ; andi.b #$3,d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
            if (d0b != 0u) {                                       /* 0x02B152 bne.w $2ae64 */
                return 0;                                          /* exits to 0x02AE64 (stack untouched) */
            }
            /* 0x02B156 (no capture reaches it yet, not counted) -> 0x02AAB8 -> 0x000A86 */
            return -1;
        }

        push_long(m, r, 0x0002B066u);                              /* 0x02B062 jsr $1ffa.w */
        sKk_001FFA(m, r);
        d0w = (uint16_t)(r->d[0] & 0x0003u);                       /* 0x02B066 andi.w #$3,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                           /* 0x02B06A beq.b $2b05a */
            break;
        }
    }

    d0w = (uint16_t)(d0w << 2);                                    /* 0x02B06C lsl.w #$2,d0 */
    r->d[0] = ((uint32_t)d0w << 16) | 0x0078u;                     /* 0x02B06E..0x02B070 swap d0 ; move.w #$78,d0 */

    push_long(m, r, 0x0002B07Au);                                  /* 0x02B074 jsr $2ac2e.l */
    if (Kk_02AC2E(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02B07A beq.w $2ae64 */
        /* 0x02AE64 (no capture reaches it yet, not counted) */
        return 0;
    }

    push_long(m, r, 0x0002B082u);                                  /* 0x02B07E jsr $1ffa.w */
    sKk_001FFA(m, r);
    if ((int16_t)(uint16_t)r->d[0] < 0) {                          /* 0x02B082 bmi.w $2ae64 */
        return 0;                                                  /* exits to 0x02AE64 (stack untouched) */
    }

    /* 0x02B086..0x02B096 (no capture reaches it yet, not counted) -> 0x02A96A -> 0x000A86 */
    return -1;
}
