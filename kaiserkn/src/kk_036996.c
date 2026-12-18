/* ROM 0x036996: roll non-zero 2-bit PRNG count, check approach range 0x70 via Kk_02AC2E, check Kk_02AE04 and D6 flags (or A3+0x1A / A2+1 guard), and exit to 0x0367D6. */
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

int Kk_036996(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w;
    uint32_t d0l;

    for (;;) {
        if (rd16(m, a3 + 0x001Au) != 0u) {                         /* 0x036996..0x03699A tst.w $1a(a3) ; bne.w $36aa4 */
            if ((uint16_t)r->d[2] >= 0x0080u) {                    /* 0x036AA4..0x036AA8 cmpi.w #$80,d2 ; bcc.w $3697a */
                /* 0x03697A (no capture reaches it yet, not counted) */
                return -1;
            }
            d0w = (uint16_t)(rd8(m, a2 + 1u) & 0x03u);             /* 0x036AAC..0x036AB0 move.b $1(a2),d0 ; andi.b #$3,d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)d0w;
            if (d0w != 0u) {                                       /* 0x036AB4 bne.w $367d6 */
                return 0;                                          /* exits to 0x0367D6 (stack untouched) */
            }
            /* 0x036AB8 (no capture reaches it yet, not counted) -> 0x02AAB8 */
            return -1;
        }

        push_long(m, r, 0x000369A2u);                              /* 0x03699E jsr $1ffa.w */
        sKk_001FFA(m, r);
        d0w = (uint16_t)(r->d[0] & 0x0003u);                       /* 0x0369A2 andi.w #$3,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                           /* 0x0369A6 beq.b $36996 */
            break;
        }
    }

    d0w = (uint16_t)(d0w << 2);                                    /* 0x0369A8 lsl.w #$2,d0 */
    d0l = (r->d[0] & 0xFFFF0000u) | d0w;
    d0l = (d0l << 16) | (d0l >> 16);                               /* 0x0369AA swap d0 */
    r->d[0] = (d0l & 0xFFFF0000u) | 0x0070u;                       /* 0x0369AC move.w #$70,d0 */

    push_long(m, r, 0x000369B6u);                                  /* 0x0369B0 jsr $2ac2e.l */
    if (Kk_02AC2E(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x0369B6 beq.w $367d6 */
        /* 0x0367D6 (no capture reaches it yet, not counted) */
        return 0;
    }

    if ((r->d[6] & (1u << 29)) == 0u) {                            /* 0x0369BA..0x0369BE btst #$1d,d6 ; bne.b $369e0 */
        /* 0x0369C0 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x000369C4u);                              /* 0x0369C0 jsr $1ffa.w */
        sKk_001FFA(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                     /* 0x0369C4 bmi.b $369e0 */
            return -1;                                             /* 0x0369D0 jsr $2a96a.l (yields via 0x000A86) */
        }
    }

    push_long(m, r, 0x000369E6u);                                  /* 0x0369E0 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x0369E6 beq.w $367d6 */
        return 0;                                                  /* exits to 0x0367D6 (stack untouched) */
    }
    if ((r->d[6] & (1u << 29)) == 0u) {                            /* 0x0369EA..0x0369EE btst #$1d,d6 ; beq.w $367d6 */
        /* 0x0367D6 (no capture reaches it yet, not counted) */
        return 0;
    }
    if ((r->d[6] & (1u << 26)) != 0u) {                            /* 0x0369F2..0x0369F6 btst #$1a,d6 ; bne.w $367d6 */
        return 0;                                                  /* exits to 0x0367D6 (stack untouched) */
    }

    /* 0x0369FA (no capture reaches it yet, not counted) -> 0x02A96A -> 0x000A86 */
    return -1;
}
