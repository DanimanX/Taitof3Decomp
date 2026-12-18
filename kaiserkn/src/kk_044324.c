/* ROM 0x044324: update super-meter bar (A6+4) toward player meter (A2+0xEC) capped at 0xC8 and draw bar/MAX sprites via Kk_04419A and Kk_003E3C. */
#include "kk_auto.h"

/* ROM 0x0441B4: set prio 0x0410 in D4, call Kk_003E3C, and swap D4 back. */
static int helper_0441B4(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->d[4] = 0x00000410u;                                         /* 0x0441B4..0x0441B8 clr.w d4 ; swap d4 ; move.w #$410,d4 */
    push_long(m, r, 0x000441C0u);                                  /* 0x0441BC jsr $3e3c.w */
    rc = Kk_003E3C(m, r);
    if (rc < 0) {
        return rc;
    }
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                   /* 0x0441C0 swap d4 */
    r->a[7] += 4u;                                                 /* 0x0441C2 rts */
    return 0;
}

/* ROM 0x0441C4: clamp meter target A2+0xEC to 0xC8, trigger MAX-ready task once via Kk_000CDC, and step bar A6+4 by up to 5. */
static int helper_0441C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a6 = r->a[6];
    uint16_t d6w = rd16(m, a2 + 0xECu);                            /* 0x0441C4 move.w $ec(a2),d6 */
    uint16_t d1w = rd16(m, a6 + 4u);                               /* 0x0441C8 move.w $4(a6),d1 */
    int rc;

    r->d[6] = set_word(r->d[6], d6w);
    r->d[1] = set_word(r->d[1], d1w);

    if (d6w > 0x00C8u) {                                           /* 0x0441CC..0x0441D0 cmpi.w #$c8,d6 ; bls.b $441f6 */
        /* 0x0441D2 (no capture reaches it yet, not counted) */
        d6w = 0x00C8u;
        r->d[6] = set_word(r->d[6], d6w);
        wr16(m, a2 + 0xECu, d6w);
        if (rd8(m, a6 + 0x10u) == 0u) {
            int16_t idx = (int16_t)(r->d[7] & 0xFFFFu);
            wr8(m, a6 + 0x10u, 0xFFu);
            push_long(m, r, rd32(m, (uint32_t)(0x0004421Cu + (int32_t)idx * 4)));
            push_word(m, r, 3u);
            push_long(m, r, 0x000441F4u);
            rc = Kk_000CDC(m, r);
            if (rc < 0) {
                return rc;
            }
            r->a[7] += 6u;
        }
    }

    if (d1w == d6w) {                                              /* 0x0441F6..0x0441F8 cmp.w d6,d1 ; beq.b $4421a */
        r->a[7] += 4u;                                             /* 0x04421A rts */
        return 0;
    }

    if ((int16_t)d1w < (int16_t)d6w) {                             /* 0x0441FA blt.b $4420e */
        /* 0x04420E (no capture reaches it yet, not counted) */
        d1w = (uint16_t)(d1w + 5u);
        if (d1w > d6w) {
            d1w = d6w;
        }
    } else {
        /* 0x0441FC (no capture reaches it yet, not counted) */
        wr8(m, a6 + 0x10u, 0u);
        d1w = (uint16_t)(d1w - 5u);
        if ((int16_t)d1w < (int16_t)d6w) {
            d1w = d6w;
        }
    }

    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a6 + 4u, d1w);                                         /* 0x044208 / 0x044216 move.w d1,$4(a6) */
    r->a[7] += 4u;                                                 /* 0x04420C / 0x04421A rts */
    return 0;
}

int Kk_044324(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d1w;
    int rc;

    wr16(m, a6 + 0x0Eu, (uint16_t)(rd16(m, a6 + 0x0Eu) + 1u));     /* 0x044324 addq.w #1,$e(a6) */
    push_long(m, r, 0x0004432Cu);                                  /* 0x044328 jsr $441c4(pc) */
    rc = helper_0441C4(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 6u);        /* 0x04432C movem.w $6(a6),d0/d2-d3/d5 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 8u);
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 10u);
    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 12u);

    if ((uint16_t)(r->d[6] & 0xFFFFu) != 0x00C8u) {                /* 0x044332..0x044336 cmpi.w #$c8,d6 ; bne.w $44198 */
        r->d[4] &= 0xFFFF0000u;                                    /* 0x044198 clr.w d4 */
        return Kk_04419A(m, r);
    }

    r->d[5] = set_word(r->d[5], 0x0356u);                          /* 0x04433A move.w #$356,d5 */
    push_long(m, r, 0x00044342u);                                  /* 0x04433E jsr $44198(pc) */
    r->d[4] &= 0xFFFF0000u;                                        /* 0x044198 clr.w d4 */
    rc = Kk_04419A(m, r);
    if (rc < 0) {
        return rc;
    }

    d1w = rd16(m, a6 + 0x0Eu) & 0x001Fu;                           /* 0x044342..0x044346 move.w $e(a6),d1 ; andi.w #$1f,d1 */
    r->d[1] = set_word(r->d[1], d1w);
    if (d1w < 8u) {                                                /* 0x04434A..0x04434E cmpi.w #8,d1 ; bcs.b $4435a */
        r->a[7] += 4u;                                             /* 0x04435A rts */
        return 0;
    }

    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a6 + 6u) - 1u)); /* 0x044350..0x044354 move.w $6(a6),d0 ; subq.w #1,d0 */
    return helper_0441B4(m, r);                                    /* 0x044356 bra.w $441b4 */
}
