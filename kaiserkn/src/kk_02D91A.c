/* ROM 0x02D91A: AI action/approach task body; branches to dispatcher 0x02D4D8 or yields via 0x02A8A2/0x02A902/0x02A9E0/0x02D8D0 -> 0x000A86. */
#include "kk_auto.h"

/* 0x02A8A2 up to its jsr $A86 yield (no capture reaches it yet, not counted). */
static void sKk_02A8A2_yield(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
}

/* 0x02A902 up to its first yield via 0x02A8A2 (no capture reaches it yet, not counted). */
static void sKk_02A902_yield(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, r->d[0]);                                      /* 0x02A902 movem.l d0, -(a7) */
    if (rd16(m, a2 + 0x5Au) == 0x0047u) {                          /* 0x02A906..0x02A90C */
        push_long(m, r, 0x0002A912u);                              /* 0x02A90E jsr $2a8a2(pc) */
        sKk_02A8A2_yield(m, r);
        return;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x02A914 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr16(m, a2 + 0x58u, (uint16_t)r->d[0]);                        /* 0x02A918 move.w d0, $58(a2) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x02A91C swap d0 */
    wr8(m, a2 + 0x67u, (uint8_t)r->d[0]);                          /* 0x02A91E move.b d0, $67(a2) */
    r->d[1] = 7u;                                                  /* 0x02A922..0x02A926 moveq #8, d1 ; subq.w #1, d1 */
    push_long(m, r, 0x0002A92Eu);                                  /* 0x02A92A jsr $2a8a2(pc) */
    sKk_02A8A2_yield(m, r);
}

/* 0x02A9E0 up to its first yield via 0x02A8A2 (no capture reaches it yet, not counted). */
static void sKk_02A9E0_yield(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, r->d[0]);                                      /* 0x02A9E0 move.l d0, -(a7) */
    if (rd16(m, a2 + 0x5Au) == 0x0047u) {                          /* 0x02A9E2..0x02A9E8 */
        push_long(m, r, 0x0002A9EEu);                              /* 0x02A9EA jsr $2a8a2(pc) */
        sKk_02A8A2_yield(m, r);
        return;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x02A9F0 move.l (a7)+, d0 */
    r->a[7] += 4u;
    wr16(m, a2 + 0x58u, (uint16_t)r->d[0]);                        /* 0x02A9F2 move.w d0, $58(a2) */
    push_long(m, r, 0x0002A9FAu);                                  /* 0x02A9F6 jsr $2a8a2(pc) */
    sKk_02A8A2_yield(m, r);
}

/* 0x02D8D0 up to its yield inside Kk_02A96A (no capture reaches it yet, not counted). */
static int sKk_02D8D0_yield(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    r->a[4] = rd32(m, r->a[7]);                                    /* 0x02D8D0 movem.l (a7)+, a4 */
    r->a[7] += 4u;
    for (;;) {
        if ((int8_t)rd8(m, a5 + 0x1398u) <= 0 &&                   /* 0x02D8D4..0x02D8D8 */
            rd16(m, a5 + 0x13A6u) != 1u &&                         /* 0x02D8DA..0x02D8E0 */
            (int16_t)rd16(m, a2 + 0x60u) <= 0x0022) {              /* 0x02D8E2..0x02D8E8 */
            push_long(m, r, 0x0002D8EEu);                          /* 0x02D8EA jsr $1ffa.w */
            if (Kk_001FFA(m, r) < 0) return -1;
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x000Fu)); /* 0x02D8EE andi.w #$f, d0 */
            if ((r->d[0] & 0xFFFFu) == 0u) {                       /* 0x02D8F2 bne.b $2d900 */
                r->d[0] = set_word(r->d[0], 0x0049u);              /* 0x02D8F4 move.w #$49, d0 */
                push_long(m, r, 0x0002D8FEu);                      /* 0x02D8F8 jsr $2a96a.l */
                r->pc = 0x02A96Au;
                return Kk_02A96A(m, r);
            }
        }
        push_long(m, r, 0x0002D904u);                              /* 0x02D900 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) return -1;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x0003u));/* 0x02D904 andi.w #$3, d0 */
        if ((r->d[0] & 0xFFFFu) != 3u) {                           /* 0x02D908..0x02D90C cmpi.w #3, d0 ; beq.b $2d8d4 */
            r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 0x002Eu)); /* 0x02D90E addi.w #$2e, d0 */
            push_long(m, r, 0x0002D918u);                          /* 0x02D912 jsr $2a96a.l */
            r->pc = 0x02A96Au;
            return Kk_02A96A(m, r);
        }
    }
}

int Kk_02D91A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x02D91Au:
        break;
    default:
        return -1;
    }

    push_long(m, r, 0x0002D920u);                                  /* 0x02D91A jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((r->d[0] & 0xFFFFu) == 0u) {                               /* 0x02D920 beq.w $2d4d8 */
        r->pc = 0x0002D4D8u;
        return 0;
    }

    r->a[7] = rd32(m, a2 + 0x120u);                                /* 0x02D924 movea.l $120(a2), a7 */
    if ((int32_t)r->d[7] < 0) {                                    /* 0x02D928..0x02D92A tst.l d7 ; bmi.w $2d988 */
        push_long(m, r, 0x0002D98Cu);                              /* 0x02D988 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) return -1;
        if ((int16_t)(r->d[0] & 0xFFFFu) >= 0) {                   /* 0x02D98C bmi.b $2d9b2 */
            if ((int16_t)rd16(m, a2 + 8u) >= 0x004C) {             /* 0x02D98E..0x02D994 cmpi.w #$4c, $8(a2) ; bge.b $2d9a4 */
                r->d[0] = set_word(r->d[0], 0x002Cu);              /* 0x02D9A4 move.w #$2c, d0 */
                push_long(m, r, 0x0002D9AEu);                      /* 0x02D9A8 jsr $2a9e0.l */
                sKk_02A9E0_yield(m, r);
                return 0;
            }
            if ((int32_t)r->d[7] >= 0) {                           /* 0x02D996..0x02D998 tst.l d7 ; bpl.w $2d4d8 */
                r->pc = 0x0002D4D8u;
                return 0;
            }
            push_long(m, r, 0x0002D9A2u);                          /* 0x02D99C jsr $2a8a2.l */
            sKk_02A8A2_yield(m, r);
            return 0;
        }
        /* 0x02D9B2 */
        if ((int32_t)r->d[7] >= 0) {                               /* 0x02D9B2..0x02D9B4 tst.l d7 ; bpl.w $2d4d8 */
            r->pc = 0x0002D4D8u;
            return 0;
        }
        if ((uint16_t)r->d[2] <= 0x0050u &&                        /* 0x02D9B8..0x02D9BC cmpi.w #$50, d2 ; bls.b $2d9c6 */
            (uint16_t)r->d[3] <= 0x0030u) {                        /* 0x02D9C6..0x02D9CA cmpi.w #$30, d3 ; bhi.b $2d9be */
            r->d[0] = set_word(r->d[0], 0x0023u);                  /* 0x02D9CC move.w #$23, d0 */
            push_long(m, r, 0x0002D9D6u);                          /* 0x02D9D0 jsr $2a9e0.l */
            sKk_02A9E0_yield(m, r);
            return 0;
        }
        push_long(m, r, 0x0002D9C4u);                              /* 0x02D9BE jsr $2a8a2.l */
        sKk_02A8A2_yield(m, r);
        return 0;
    }

    if ((int16_t)(r->d[2] & 0xFFFFu) < 0 ||                        /* 0x02D92E..0x02D930 tst.w d2 ; bmi.w $2d4d8 */
        (uint16_t)r->d[2] > 0x004Cu) {                             /* 0x02D934..0x02D938 cmpi.w #$4c, d2 ; bhi.w $2d4d8 */
        r->pc = 0x0002D4D8u;
        return 0;
    }

    push_long(m, r, 0x0002D942u);                                  /* 0x02D93C jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)(r->d[0] & 0xFFFFu) <= 0x00A0 &&                  /* 0x02D942..0x02D946 cmpi.w #$a0, d0 ; bgt.b $2d94e */
        (int16_t)(r->d[0] & 0xFFFFu) >= 0) {                       /* 0x02D948..0x02D94A tst.w d0 ; bpl.w $2d4d8 */
        r->pc = 0x0002D4D8u;
        return 0;
    }

    if ((int32_t)r->d[6] < 0 ||                                    /* 0x02D94E..0x02D950 tst.l d6 ; bmi.b $2d980 */
        (r->d[6] & (1u << 26)) != 0u) {                            /* 0x02D952..0x02D956 btst #$1a, d6 ; bne.b $2d980 */
        push_long(m, r, 0x0002D984u);                              /* 0x02D980 jsr $2d8d0(pc) */
        return sKk_02D8D0_yield(m, r);
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x02D958 move.b #$f7, d0 */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x02D95C..0x02D962 btst.b #$0, $c(a2) ; beq.b $2d968 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                 /* 0x02D964 move.b #$fb, d0 */
    }
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x02D968 swap d0 */
    r->d[0] = set_word(r->d[0], 0x0017u);                          /* 0x02D96A move.w #$17, d0 */
    push_long(m, r, 0x0002D974u);                                  /* 0x02D96E jsr $2a902.l */
    sKk_02A902_yield(m, r);
    return 0;
}
