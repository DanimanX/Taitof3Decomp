/* ROM 0x02D22A: AI aggressiveness check via Kk_02AE04 and PRNG sign test; on miss update A2+0x11E from difficulty table at 0x02D49A and exit to 0x02C068. */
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

int Kk_02D22A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, 0x0002D230u);                                  /* 0x02D22A jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02D230 beq.w $2d48a */
        goto exit_cooldown;
    }

    push_long(m, r, 0x0002D238u);                                  /* 0x02D234 jsr $1ffa.w */
    sKk_001FFA(m, r);
    if ((int16_t)(uint16_t)r->d[0] < 0) {                          /* 0x02D238 bmi.w $2d48a */
        goto exit_cooldown;
    }

    /* 0x02D23C (no capture reaches it yet, not counted) -> 0x02A96A / 0x02C3B6 -> 0x02A8A2 -> 0x000A86 */
    return -1;

exit_cooldown:
    d0w = rd16(m, a5 + 0x13BCu);                                   /* 0x02D48A move.w $13bc(a5),d0 */
    d0w = (uint16_t)(d0w + d0w);                                   /* 0x02D48E add.w d0,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, r->a[2] + 0x011Eu,                                     /* 0x02D490 move.w $2d49a(pc,d0.w),$11e(a2) */
         rd16(m, 0x0002D49Au + (uint32_t)(int32_t)(int16_t)d0w));
    return 0;                                                      /* 0x02D496 bra.w $2c068 (stack untouched) */
}
