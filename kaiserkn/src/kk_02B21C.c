/* ROM 0x02B21C: CPU fighter close/air action handler; gates on Kk_02AE04, checks range/flags via Kk_02ACB4 and Kk_001FFA, and starts an action (yielding via 0x02A8A2/0x02A902/0x02A96A/0x02A9E0 -> 0x000A86). */
#include "kk_auto.h"

/* 0x02A8A2 up to its jsr $A86: yield one frame. */
static void sub_02A8A2_yield(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
}

/* 0x02A9E0 up to the first yield inside 0x02A8A2. */
static void sub_02A9E0_yield(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, r->d[0]);                                      /* 0x02A9E0 move.l d0, -(a7) */
    if (rd16(m, a2 + 0x5Au) == 0x0047u) {                          /* 0x02A9E2..0x02A9E8 cmpi.w #$47, $5a(a2) ; bne.b $2a9f0 */
        push_long(m, r, 0x0002A9EEu);                              /* 0x02A9EA jsr $2a8a2(pc) */
        sub_02A8A2_yield(m, r);
        return;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x02A9F0 move.l (a7)+, d0 */
    r->a[7] += 4u;
    wr16(m, a2 + 0x58u, (uint16_t)r->d[0]);                        /* 0x02A9F2 move.w d0, $58(a2) */
    push_long(m, r, 0x0002A9FAu);                                  /* 0x02A9F6 jsr $2a8a2(pc) */
    sub_02A8A2_yield(m, r);
}

int Kk_02B21C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc != 0x02B21Cu) {
        return -1;
    }

    push_long(m, r, 0x0002B222u);                                  /* 0x02B21C jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if (r->d[0] == 0u) {                                           /* 0x02B222 beq.w $2ae64 */
        r->pc = 0x0002AE64u;
        return 0;
    }

    r->a[7] = rd32(m, a2 + 0x120u);                                /* 0x02B226 movea.l $120(a2), a7 */
    if ((int32_t)r->d[7] < 0) {                                    /* 0x02B22A..0x02B22C tst.l d7 ; bmi.w $2b292 */
        push_long(m, r, 0x0002B296u);                              /* 0x02B292 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        if ((int16_t)r->d[0] < 0) {                                /* 0x02B296 bmi.b $2b2bc */
            if ((int32_t)r->d[7] >= 0) {                           /* 0x02B2BC..0x02B2BE tst.l d7 ; bpl.w $2ae64 */
                r->pc = 0x0002AE64u;
                return 0;
            }
            if ((uint16_t)r->d[2] > 0x0050u ||                     /* 0x02B2C2..0x02B2C6 cmpi.w #$50, d2 ; bls.b $2b2d0 */
                (uint16_t)r->d[3] > 0x0030u) {                     /* 0x02B2D0..0x02B2D4 cmpi.w #$30, d3 ; bhi.b $2b2c8 */
                push_long(m, r, 0x0002B2CEu);                      /* 0x02B2C8 jsr $2a8a2.l */
                sub_02A8A2_yield(m, r);
                return 0;
            }
            r->d[0] = set_word(r->d[0], 0x0023u);                  /* 0x02B2D6 move.w #$23, d0 */
            push_long(m, r, 0x0002B2E0u);                          /* 0x02B2DA jsr $2a9e0.l */
            sub_02A9E0_yield(m, r);
            return 0;
        }
        if ((int16_t)rd16(m, a2 + 8u) >= 0x004C) {                 /* 0x02B298..0x02B29E cmpi.w #$4c, $8(a2) ; bge.b $2b2ae */
            r->d[0] = set_word(r->d[0], 0x002Cu);                  /* 0x02B2AE move.w #$2c, d0 */
            push_long(m, r, 0x0002B2B8u);                          /* 0x02B2B2 jsr $2a9e0.l */
            sub_02A9E0_yield(m, r);
            return 0;
        }
        if ((int32_t)r->d[7] >= 0) {                               /* 0x02B2A0..0x02B2A2 tst.l d7 ; bpl.w $2ae64 */
            r->pc = 0x0002AE64u;
            return 0;
        }
        push_long(m, r, 0x0002B2ACu);                              /* 0x02B2A6 jsr $2a8a2.l */
        sub_02A8A2_yield(m, r);
        return 0;
    }

    if ((int16_t)r->d[2] < 0 ||                                    /* 0x02B230..0x02B232 tst.w d2 ; bmi.w $2ae64 */
        (uint16_t)r->d[2] > 0x0058u) {                             /* 0x02B236..0x02B23A cmpi.w #$58, d2 ; bhi.w $2ae64 */
        r->pc = 0x0002AE64u;
        return 0;
    }

    push_long(m, r, 0x0002B244u);                                  /* 0x02B23E jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }
    if ((int16_t)r->d[0] <= 0x00A0 && (int16_t)r->d[0] >= 0) {     /* 0x02B244..0x02B24C */
        r->pc = 0x0002AE64u;
        return 0;
    }
    if ((int32_t)r->d[6] < 0) {                                    /* 0x02B250..0x02B252 tst.l d6 ; bmi.b $2b284 */
        r->d[0] = set_word(r->d[0], 0x0041u);                      /* 0x02B284 move.w #$41, d0 */
        push_long(m, r, 0x0002B28Eu);                              /* 0x02B288 jsr $2a96a.l */
        r->pc = 0x0002A96Au;
        return Kk_02A96A(m, r);
    }
    if ((r->d[6] & (1u << 26)) != 0u ||                            /* 0x02B254..0x02B258 btst #$1a, d6 ; bne.w $2ae64 */
        (uint16_t)r->d[2] > 0x0040u) {                             /* 0x02B25C..0x02B260 cmpi.w #$40, d2 ; bhi.w $2ae64 */
        r->pc = 0x0002AE64u;
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                     /* 0x02B264 move.b #$fb, d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                      /* 0x02B268..0x02B26E btst.b #$0, $c(a2) ; beq.b $2b274 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                 /* 0x02B270 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x02B274 swap d0 */
    r->d[0] = set_word(r->d[0], 0x0008u);                          /* 0x02B276 move.w #$8, d0 */
    push_long(m, r, 0x0002B280u);                                  /* 0x02B27A jsr $2a902.l */
    r->pc = 0x0002A902u;
    return Kk_02A902(m, r);
}
