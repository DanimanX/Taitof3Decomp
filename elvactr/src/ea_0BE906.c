/* ROM 0x0BE906: per-frame input latch for the object at A4. 0x0C2872 builds
 * the raw port word (with the low byte inverted) into D7, D6 counts the two
 * "shift" bits (0x400/0x800) and each sets D6 = 1 and queues sound command
 * 0xB2 through 0x002F3A; D6 then steps the A4+0x4E selector, which is clamped
 * to {0..2} (the 0xBF338 pair, wrapping at both ends) and stepped past the
 * A3+0x4E value when A3 is active, using the 0xBF33A limit of 2. A timeout at A4+0x4C turns
 * the object off unless bit 12 asks for the exit (A5+0x1BEE / stage 5). */
#include "ea_auto.h"

int Ea_0BE906(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d6;

    push_long(m, r, 0x0BE90Cu);                     /* 0x0BE906 jsr $c2872 */
    (void)Ea_0C2872(m, r);
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]); /* 0x0BE90C move.w d0,d7 */
    r->d[6] = 0u;                                   /* 0x0BE90E moveq #$0,d6 */
    if ((r->d[7] >> 10) & 1u) {                     /* 0x0BE910 btst.b #$a */
        r->d[6] = 1u;                               /* 0x0BE916 moveq #$1,d6 */
        push_word(m, r, 0x00B2u);                   /* 0x0BE918 move.w #$b2,-(a7) */
        push_long(m, r, 0x0BE922u);                 /* 0x0BE91C jsr $2f3a */
        (void)Ea_002F3A(m, r);
        r->a[7] += 2u;                              /* 0x0BE922 addq.l #$2,a7 */
    }
    if ((r->d[7] >> 11) & 1u) {                     /* 0x0BE924 btst.b #$b */
        r->d[6] = 1u;                               /* 0x0BE92A */
        push_word(m, r, 0x00B2u);                   /* 0x0BE92C */
        push_long(m, r, 0x0BE936u);                 /* 0x0BE930 */
        (void)Ea_002F3A(m, r);
        r->a[7] += 2u;                              /* 0x0BE936 */
    }
    d6 = (uint16_t)r->d[6];
    /* 0x0BE938 add.w d6,$4e(a4) */
    wr16(m, a4 + 0x4Eu, (uint16_t)(rd16(m, a4 + 0x4Eu) + d6));
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x4Eu));   /* 0x0BE93C */
    /* 0x0BE940 cmp2.w $bf338 (0..2),d0 ; 0x0BE946 bcc.b: in bounds */
    {
        int16_t lo = (int16_t)rd16(m, 0xBF338u), hi = (int16_t)rd16(m, 0xBF33Au);
        int16_t s = (int16_t)r->d[0];
        if ((lo <= hi) ? (s >= lo && s <= hi) : (s >= lo || s <= hi))
            goto L_BE958;
    }
    if ((int16_t)r->d[0] < 0)                       /* 0x0BE948 tst/bmi */
        wr16(m, a4 + 0x4Eu, 0x0002u);               /* 0x0BE952 */
    else
        wr16(m, a4 + 0x4Eu, 0u);                    /* 0x0BE94C clr.w */

L_BE958:
    if (rd16(m, r->a[3]) == 0u)                     /* 0x0BE958 beq */
        goto L_BE98A;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x4Eu));   /* 0x0BE95C */
    if ((uint16_t)r->d[0] != rd16(m, r->a[3] + 0x4Eu))  /* 0x0BE960 bne */
        goto L_BE98A;
    if ((int16_t)r->d[6] < 0)                       /* 0x0BE966 bmi */
        goto L_BE97E;
    wr16(m, a4 + 0x4Eu, (uint16_t)(rd16(m, a4 + 0x4Eu) + 1u));  /* 0x0BE96A */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x4Eu));   /* 0x0BE96E */
    if ((uint16_t)r->d[0] <= rd16(m, 0xBF33Au))     /* 0x0BE972 bls */
        goto L_BE98A;
    wr16(m, a4 + 0x4Eu, 0u);                        /* 0x0BE978 clr.w */
    goto L_BE98A;

L_BE97E:
    wr16(m, a4 + 0x4Eu, (uint16_t)(rd16(m, a4 + 0x4Eu) - 1u));  /* 0x0BE97E */
    if ((int16_t)rd16(m, a4 + 0x4Eu) >= 0)          /* 0x0BE982 bpl */
        goto L_BE98A;
    wr16(m, a4 + 0x4Eu, rd16(m, 0xBF33Au));         /* 0x0BE984 */

L_BE98A:
    if ((r->d[7] >> 12) & 1u)                       /* 0x0BE98A btst.b #$c */
        goto L_BE9A6;
    if (rd16(m, a5 + 0x1BEEu) != 0u) {              /* 0x0BE990 beq */
        if ((int16_t)rd16(m, a5 - 0x6104u) == 5)    /* 0x0BE996 beq */
            goto L_BE9A6;
        goto L_BE9AA;                               /* 0x0BE99E bra */
    }
    wr16(m, a4 + 0x4Cu, (uint16_t)(rd16(m, a4 + 0x4Cu) - 1u));  /* 0x0BE9A0 */
    if ((int16_t)rd16(m, a4 + 0x4Cu) >= 0)          /* 0x0BE9A4 bpl */
        goto L_BE9AA;
L_BE9A6:
    wr16(m, a4, 0xFFFFu);                           /* 0x0BE9A6 move.w #$ffff,(a4) */
L_BE9AA:
    r->a[7] += 4u;                                  /* 0x0BE9AA rts */
    return 0;
}
