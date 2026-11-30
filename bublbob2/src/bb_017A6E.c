/* ROM 0x017A6E: player bodies (records A5-0x36B8, 0x80 apart) while the
 * game runs (A5+0x6CE5 clear): each player in play (state A5-0x3280+p == 2)
 * is shown (bit 2), or blinks with bit 7 of +1 while its invincibility
 * count A5+0x26E+p runs out; its speed +0x4C is 6 (A5+0x1B0) or the speed
 * byte A5+0x266+p, then the physics step 0x01BEAC. During the round-clear
 * pause players in play are just shown. */
#include "bb_auto.h"

int Bb_017A6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = a5 - 0x36B8u;
    uint32_t d2;
    int i;

    if (rd8(m, a5 + 0x6CE5u) != 0u) {          /* 0x017A6E ; bne 0x017ADA */
        if (rd8(m, a5 - 0x3280u) == 2u)        /* 0x017ADA */
            wr8(m, a5 - 0x36B8u, (uint8_t)(rd8(m, a5 - 0x36B8u) | 0x04u)); /* 0x017AE2 */
        if (rd8(m, a5 - 0x327Fu) == 2u)        /* 0x017AE8 */
            wr8(m, a5 - 0x3638u, (uint8_t)(rd8(m, a5 - 0x3638u) | 0x04u)); /* 0x017AF0 */
        goto out;
    }
    r->d[2] = d2 = 0u;                         /* 0x017A7C */
    for (i = 1; i >= 0; i--) {                 /* 0x017A78 move.w #1,d1 ... dbra */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)i;
        r->a[0] = a0;
        if (rd8(m, a5 - 0x3280u + d2) == 2u) { /* 0x017A7E */
            uint16_t sp;

            if (rd8(m, a5 + 0x26Eu + d2) == 0u) /* 0x017A88 */
                wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u)); /* 0x017A90 */
            else {
                uint8_t c;

                wr8(m, a0, (uint8_t)(rd8(m, a0) ^ 0x04u)); /* 0x017A96 bchg */
                wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x80u)); /* 0x017A9A */
                c = (uint8_t)(rd8(m, a5 + 0x26Eu + d2) - 1u);
                wr8(m, a5 + 0x26Eu + d2, c);   /* 0x017AA0 */
                if (c == 0u)
                    wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x80u)); /* 0x017AA8 */
            }
            sp = 6u;                           /* 0x017AAE */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 6u;
            if (rd16(m, a5 + 0x1B0u) == 0u) {  /* 0x017AB2 */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x266u + d2); /* 0x017AB8 */
                sp = (uint16_t)r->d[0];
            }
            wr16(m, a0 + 0x4Cu, sp);           /* 0x017ABE */
            r->a[7] -= 4u; wr32(m, r->a[7], a0); /* 0x017AC2 pea (a0) */
            push_long(m, r, 0x00017ACAu);      /* 0x017AC4 jsr 0x01BEAC */
            if (Bb_01BEAC(m, r) < 0)
                return -1;
            r->a[7] += 4u;                     /* 0x017ACA */
        }
        d2++; r->d[2] = d2;                    /* 0x017ACE addq.l #1,d2 */
        a0 += 0x80u;                           /* 0x017AD0 */
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
out:
    r->a[7] += 4u;                             /* 0x017AF6 rts */
    return 0;
}
