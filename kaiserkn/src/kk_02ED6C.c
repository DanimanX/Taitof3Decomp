/* ROM 0x02ED6C: AI projectile/opponent reaction handler; rolls Kk_02AE04, resets SP from A2+0x120, checks distance/flags/projectile delta (Kk_02ACB4) and PRNG (Kk_001FFA), dispatches to 0x02A902, 0x02ED28, 0x02A8A2, 0x02A9E0, 0x02ECD0, or 0x02E88C. */
#include "kk_auto.h"

int Kk_02ED6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w, d2w;
    uint8_t d0b;

    push_long(m, r, 0x0002ED72u);                                  /* 0x02ED6C jsr $2ae04.l */
    if (Kk_02AE04(m, r) != 0) return -1;
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02ED72 beq.w $2e88c */
        /* 0x02ED72 (no capture reaches it yet, not counted) */
        r->pc = 0x0002E88Cu;
        return 0;
    }

    r->a[7] = rd32(m, a2 + 0x0120u);                               /* 0x02ED76 movea.l $120(a2),a7 */
    if ((r->d[7] & 0x80000000u) != 0u) {                           /* 0x02ED7A..0x02ED7C tst.l d7 ; bmi.w $2edde */
        goto L_02EDDE;
    }

    d2w = (uint16_t)r->d[2];
    if (d2w > 0x005Cu) {                                           /* 0x02ED80..0x02ED84 cmpi.w #$5c,d2 ; bhi.w $2e88c */
        r->pc = 0x0002E88Cu;
        return 0;
    }

    push_long(m, r, 0x0002ED8Eu);                                  /* 0x02ED88 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) != 0) return -1;
    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w <= 0x00A0 && (int16_t)d0w >= 0) {             /* 0x02ED8E..0x02ED96 cmpi.w #$a0,d0 ; bgt.b $2ed9a ; tst.w d0 ; bpl.w $2e88c */
        /* 0x02ED96 (no capture reaches it yet, not counted) */
        r->pc = 0x0002E88Cu;
        return 0;
    }

    if ((r->d[6] & 0x80000000u) == 0u &&                           /* 0x02ED9A..0x02ED9C tst.l d6 ; bmi.b $2edca */
        (r->d[6] & 0x04000000u) == 0u &&                           /* 0x02ED9E..0x02EDA2 btst #$1a,d6 ; bne.b $2edca */
        d2w <= 0x0040u) {                                          /* 0x02EDA4..0x02EDA8 cmpi.w #$40,d2 ; bhi.b $2edca */
        d0b = 0xFBu;                                               /* 0x02EDAA move.b #$fb,d0 */
        if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                     /* 0x02EDAE..0x02EDB4 btst.b #0,$c(a2) ; beq.b $2edba */
            d0b = 0xF7u;                                           /* 0x02EDB6 move.b #$f7,d0 */
        }
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);               /* 0x02EDBA swap d0 */
        r->d[0] = set_word(r->d[0], 0x0009u);                      /* 0x02EDBC move.w #$9,d0 */
        push_long(m, r, 0x0002EDC6u);                              /* 0x02EDC0 jsr $2a902.l */
        r->pc = 0x0002A902u;
        return 0;
    }

    d0b = (uint8_t)(rd8(m, a2 + 1u) & 0x03u);                      /* 0x02EDCA..0x02EDCE move.b $1(a2),d0 ; andi.b #$3,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b != 0u) {                                               /* 0x02EDD2 bne.w $2e88c */
        r->pc = 0x0002E88Cu;
        return 0;
    }
    /* 0x02EDD6 (no capture reaches it yet, not counted) */
    push_long(m, r, 0x0002EDDAu);                                  /* 0x02EDD6 jsr $2ed28(pc) */
    r->pc = 0x0002ED28u;
    return 0;

L_02EDDE:
    push_long(m, r, 0x0002EDE2u);                                  /* 0x02EDDE jsr $1ffa.w */
    if (Kk_001FFA(m, r) != 0) return -1;
    if ((uint16_t)r->d[0] & 0x8000u) {                             /* 0x02EDE2 bmi.b $2ee08 */
        r->pc = 0x0002ECD0u;                                       /* 0x02EE08 bra.w $2ecd0 */
        return 0;
    }
    if ((int16_t)rd16(m, a2 + 8u) < 0x004C) {                      /* 0x02EDE4..0x02EDEA cmpi.w #$4c,$8(a2) ; bge.b $2edfa */
        if ((r->d[7] & 0x80000000u) == 0u) {                       /* 0x02EDEC..0x02EDEE tst.l d7 ; bpl.w $2e88c */
            r->pc = 0x0002E88Cu;
            return 0;
        }
        push_long(m, r, 0x0002EDF8u);                              /* 0x02EDF2 jsr $2a8a2.l */
        r->pc = 0x0002A8A2u;
        return 0;
    }
    /* 0x02EDFA..0x02EDFE (no capture reaches it yet, not counted) */
    r->d[0] = set_word(r->d[0], 0x002Cu);                          /* 0x02EDFA move.w #$2c,d0 */
    push_long(m, r, 0x0002EE04u);                                  /* 0x02EDFE jsr $2a9e0.l */
    r->pc = 0x0002A9E0u;
    return 0;
}
