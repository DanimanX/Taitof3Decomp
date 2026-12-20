/* ROM 0x02EA90: AI fighter action step; pick non-zero PRNG range ((1..3)<<4)|0x40, call Kk_02AC2E, then choose Kk_02A96A (action 0x46) or Kk_02A902 (action 9, flag 0xFB/0xF7) and yield via 0x000A86. */
#include "kk_auto.h"

int Kk_02EA90(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint16_t d0w;
    int rc;

    for (;;) {
        push_long(m, r, 0x0002EA94u);                              /* 0x02EA90 jsr $1ffa.w */
        rc = Kk_001FFA(m, r);
        if (rc < 0) {
            return rc;
        }
        d0w = (uint16_t)(r->d[0] & 0x0003u);                       /* 0x02EA94 andi.w #$3,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                           /* 0x02EA98 beq.b $2ea90 */
            break;
        }
    }

    d0w = (uint16_t)(d0w << 4);                                    /* 0x02EA9A lsl.w #$4,d0 */
    d0 = set_word(r->d[0], d0w);
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x02EA9C swap d0 */
    d0 = set_word(d0, 0x0040u);                                    /* 0x02EA9E move.w #$40,d0 */
    r->d[0] = d0;

    push_long(m, r, 0x0002EAA8u);                                  /* 0x02EAA2 jsr $2ac2e.l */
    rc = Kk_02AC2E(m, r);
    if (rc < 0) {
        return rc;
    }
    if (r->d[0] == 0u) {                                           /* 0x02EAA8 beq.w $2e88c (no capture reaches it yet, not counted) */
        r->pc = 0x0002E88Cu;
        return 0;
    }

    if ((int8_t)rd8(m, a5 + 0x1398u) > 0) {                        /* 0x02EAAC..0x02EAB0 tst.b $1398(a5) ; bgt.b $2eada */
        goto L_02EADA;
    }
    if (rd16(m, a5 + 0x13A6u) == 1u) {                             /* 0x02EAB2..0x02EAB8 cmpi.w #$1,$13a6(a5) ; beq.b $2eada */
        goto L_02EADA;
    }
    if ((int16_t)rd16(m, a2 + 0x60u) > 0x0022) {                   /* 0x02EABA..0x02EAC0 cmpi.w #$22,$60(a2) ; bgt.b $2eada */
        goto L_02EADA;
    }

    push_long(m, r, 0x0002EAC6u);                                  /* 0x02EAC2 jsr $1ffa.w */
    rc = Kk_001FFA(m, r);
    if (rc < 0) {
        return rc;
    }
    d0w = (uint16_t)(r->d[0] & 0x000Fu);                           /* 0x02EAC6 andi.w #$f,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                               /* 0x02EACA bne.b $2eada */
        goto L_02EADA;
    }

    r->d[0] = set_word(r->d[0], 0x0046u);                          /* 0x02EACC move.w #$46,d0 */
    push_long(m, r, 0x0002EAD6u);                                  /* 0x02EAD0 jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);                                        /* yields at 0x000A86 */

L_02EADA:
    d0 = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                          /* 0x02EADA move.b #$fb,d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                      /* 0x02EADE..0x02EAE4 btst.b #$0,$c(a2) ; beq.b $2eaea */
        d0 = (d0 & 0xFFFFFF00u) | 0xF7u;                           /* 0x02EAE6 move.b #$f7,d0 */
    }
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x02EAEA swap d0 */
    d0 = set_word(d0, 0x0009u);                                    /* 0x02EAEC move.w #$9,d0 */
    r->d[0] = d0;
    push_long(m, r, 0x0002EAF6u);                                  /* 0x02EAF0 jsr $2a902.l */
    r->pc = 0x0002A902u;
    return Kk_02A902(m, r);                                        /* yields at 0x000A86 */
}
