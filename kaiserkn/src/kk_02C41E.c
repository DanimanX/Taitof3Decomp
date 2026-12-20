/* ROM 0x02C41E: AI range/state handler: roll Kk_02AE04 (else 0x02C068), reset SP from A2+0x120,
 * handle negative D7 via Kk_001FFA and 0x02A8A2/0x02A9E0, or check D2/Kk_02ACB4/D6 and dispatch
 * to Kk_02A902, Kk_02A96A, or 0x02C068. */
#include "kk_auto.h"

/* ROM 0x02A8A2: yield one frame via 0x000A86. */
static int sKk_02A8A2_yield(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

/* ROM 0x02A9E0: wait while A2+0x5A == 0x47, else store D0.w into A2+0x58 and yield via 0x02A8A2. */
static int sKk_02A9E0_yield(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    push_long(m, r, r->d[0]);                                      /* 0x02A9E0 move.l d0, -(a7) */
    if (rd16(m, a2 + 0x5Au) == 0x0047u) {                          /* 0x02A9E2..0x02A9E8 */
        /* 0x02A9EA (no capture reaches it yet, not counted) */
        push_long(m, r, 0x0002A9EEu);
        return sKk_02A8A2_yield(m, r);
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x02A9F0 move.l (a7)+, d0 */
    r->a[7] += 4u;
    wr16(m, a2 + 0x58u, (uint16_t)r->d[0]);                        /* 0x02A9F2 move.w d0, $58(a2) */
    push_long(m, r, 0x0002A9FAu);                                  /* 0x02A9F6 jsr $2a8a2(pc) */
    return sKk_02A8A2_yield(m, r);
}

int Kk_02C41E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w, d2w;

    if (r->pc != 0x0002C41Eu) {
        return -1;
    }

    push_long(m, r, 0x0002C424u);                                  /* 0x02C41E jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02C424 beq.w $2c068 */
        r->pc = 0x0002C068u;
        return 0;
    }

    r->a[7] = rd32(m, a2 + 0x0120u);                               /* 0x02C428 movea.l $120(a2), a7 */

    if ((int32_t)r->d[7] < 0) {                                    /* 0x02C42C..0x02C42E tst.l d7 ; bmi.w $2c49c */
        push_long(m, r, 0x0002C4A0u);                              /* 0x02C49C jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                     /* 0x02C4A0 bmi.b $2c4c6 */
            if ((int16_t)rd16(m, a2 + 8u) < 0x004C) {              /* 0x02C4A2..0x02C4A8 cmpi.w #$4c, $8(a2) ; bge.b $2c4b8 */
                push_long(m, r, 0x0002C4B6u);                      /* 0x02C4B0 jsr $2a8a2.l */
                return sKk_02A8A2_yield(m, r);
            }
            r->d[0] = set_word(r->d[0], 0x002Cu);                  /* 0x02C4B8 move.w #$2c, d0 */
            push_long(m, r, 0x0002C4C2u);                          /* 0x02C4BC jsr $2a9e0.l */
            return sKk_02A9E0_yield(m, r);
        }
        if ((uint16_t)r->d[2] > 0x0050u || (uint16_t)r->d[3] > 0x0030u) { /* 0x02C4CC..0x02C4DE */
            push_long(m, r, 0x0002C4D8u);                          /* 0x02C4D2 jsr $2a8a2.l */
            return sKk_02A8A2_yield(m, r);
        }
        r->d[0] = set_word(r->d[0], 0x0023u);                      /* 0x02C4E0 move.w #$23, d0 */
        push_long(m, r, 0x0002C4EAu);                              /* 0x02C4E4 jsr $2a9e0.l */
        return sKk_02A9E0_yield(m, r);
    }

    d2w = (uint16_t)r->d[2];
    if ((int16_t)d2w < 0 || d2w > 0x004Cu) {                       /* 0x02C432..0x02C43C tst.w d2 ; bmi ; cmpi.w #$4c, d2 ; bhi */
        r->pc = 0x0002C068u;
        return 0;
    }

    push_long(m, r, 0x0002C446u);                                  /* 0x02C440 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w <= 0x00A0 && (int16_t)d0w >= 0) {             /* 0x02C446..0x02C44E cmpi.w #$a0, d0 ; bgt $2c452 ; tst.w d0 ; bpl $2c068 */
        /* 0x02C44E (no capture reaches it yet, not counted) */
        r->pc = 0x0002C068u;
        return 0;
    }

    if ((int32_t)r->d[6] < 0) {                                    /* 0x02C452..0x02C454 tst.l d6 ; bmi.b $2c486 */
        push_long(m, r, 0x0002C48Au);                              /* 0x02C486 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] < 0) {                      /* 0x02C48A bmi.w $2c068 */
            r->pc = 0x0002C068u;
            return 0;
        }
        r->d[0] = set_word(r->d[0], 0x0034u);                      /* 0x02C48E move.w #$34, d0 */
        push_long(m, r, 0x0002C498u);                              /* 0x02C492 jsr $2a96a.l */
        r->pc = 0x0002A96Au;
        return Kk_02A96A(m, r);
    }

    if ((r->d[6] & 0x04000000u) != 0u) {                           /* 0x02C456..0x02C45A btst #$1a, d6 ; bne.w $2c068 */
        r->pc = 0x0002C068u;
        return 0;
    }

    if (d2w > 0x0040u) {                                           /* 0x02C45E..0x02C462 cmpi.w #$40, d2 ; bhi.w $2c068 */
        /* 0x02C462 (no capture reaches it yet, not counted) */
        r->pc = 0x0002C068u;
        return 0;
    }

    d0w = (uint16_t)((r->d[0] & 0xFF00u) | 0x00FBu);               /* 0x02C466 move.b #$fb, d0 */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x02C46A..0x02C470 btst.b #0, $c(a2) ; beq */
        d0w = (uint16_t)((d0w & 0xFF00u) | 0x00F7u);               /* 0x02C472 move.b #$f7, d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x02C476 swap d0 */
    r->d[0] = set_word(r->d[0], 0x0018u);                          /* 0x02C478 move.w #$18, d0 */
    push_long(m, r, 0x0002C482u);                                  /* 0x02C47C jsr $2a902.l */
    r->pc = 0x0002A902u;
    return Kk_02A902(m, r);
}
