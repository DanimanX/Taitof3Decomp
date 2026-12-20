/* ROM 0x012438: thunk to the crouch/jump decision state at 0x005768; leaves through jmp ($78(A2)). */
#include "kk_auto.h"

/* 0x03C558 keeps D0 as a long (swap ; move.l d0,(a1)+). Kk_0066DE's static copy truncates it to
 * a word, so redo the high halves of the hitbox entries and of D0. hi = D0's high word before. */
static void s_fix_03c558(const f3mem_t *m, f3regs_t *r, uint32_t hi)
{
    uint32_t a2 = r->a[2], hb, e, n, i;
    if (rd8(m, a2) & 0x04u) return;                     /* 0x0068DE: not called */
    hb = rd32(m, r->a[4] + 8u);
    if (hb == 0u) return;                               /* 0x03C56C */
    if (!(rd8(m, a2 + 0x0Cu) & 0x01u)) {                /* 0x03C5A8..0x03C5BC */
        n = (uint32_t)rd16(m, hb) + 1u;
        e = rd32(m, r->a[5] + 0x40F8u) - n * 8u;
        for (i = 0; i < n; i++) {
            uint16_t x = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, hb + 2u + i * 8u) - rd16(m, hb + 4u + i * 8u));
            wr16(m, e + i * 8u, x);
            hi = (uint32_t)x << 16;
        }
    }
    r->d[0] = hi | (r->d[0] & 0xFFFFu);
}

/* jsr $66de yields at 0x006906 (move.w #1,-(a7) ; jsr $a86), ending the segment there;
 * SP still at the callee level tells the yield apart from a failing sub-call. */
#define CALL(fn, ret) do { uint32_t sp_ = r->a[7], hi_ = r->d[0] & 0xFFFF0000u; push_long(m, r, (ret)); \
    if (fn(m, r) < 0) { if (fn != Kk_0066DE || r->a[7] != sp_ - 4u) return -1; \
        s_fix_03c558(m, r, hi_); \
        push_word(m, r, 1u); push_long(m, r, 0x0000690Au); r->pc = 0x000A86u; return 0; } } while (0)

static int s_exit(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[2] + 0x78u);                 /* movea.l $78(a2),a0 ; jmp (a0) */
    r->pc = r->a[0];
    return 0;
}

static void s_clr_vel(const f3mem_t *m, uint32_t a2)
{
    wr32(m, a2 + 0x34u, 0u);
    wr32(m, a2 + 0x38u, 0u);
    wr32(m, a2 + 0x3Cu, 0u);
    wr32(m, a2 + 0x40u, 0u);
}

/* 0x005FA4 */
static int s_5fa4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    CALL(Kk_0066D0, 0x00005FA8u);                       /* 0x005FA4 */
    s_clr_vel(m, a2);
    wr16(m, a2 + 0x98u, 0u);
    wr16(m, a2 + 0x9Au, 0u);
    wr16(m, a2 + 0x9Eu, 0u);
    wr16(m, a2 + 0xA0u, 0u);
    wr16(m, a2 + 0xA2u, 0u);
    wr16(m, a2 + 0x62u, 0u);
    wr16(m, a2 + 0x10u, 0x000Au);
    CALL(Kk_0076F0, 0x00005FDAu);                       /* 0x005FD6 */
    wr16(m, a2 + 0x5Au, 0x000Bu);
    if (!(rd8(m, a2 + 0x67u) & 0x02u))                  /* 0x005FE0 */
        wr16(m, a2 + 0x5Au, 0x000Du);
    CALL(Kk_0066D0, 0x00005FF2u);
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x9Cu));
    CALL(Kk_0066DE, 0x00005FFCu);
    wr16(m, a2 + 0x9Cu, rd16(m, a2 + 0x62u));
    return s_exit(m, r);                                /* 0x006002 */
}

/* 0x006016 */
static int s_6016(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x5Au, 0x000Eu);                       /* 0x006016 */
    CALL(Kk_0066D0, 0x00006020u);
    wr16(m, a2 + 0x10u, 0x000Au);
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x9Eu));
    CALL(Kk_0066DE, 0x00006030u);                       /* 0x00602C */
    wr16(m, a2 + 0x9Eu, rd16(m, a2 + 0x62u));
    if (rd16(m, a2 + 0x5Eu) != 0u) {                    /* 0x006036 */
        wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x10u));
        wr16(m, a2 + 0x5Eu, 0u);
        if (!(rd8(m, a2 + 0x67u) & 0x02u))
            wr16(m, a2 + 0x9Au, 0x0032u);
    }
    return s_exit(m, r);                                /* 0x006054 */
}

/* 0x005A1A */
static int s_5a1a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x5Au, 0x000Au);                       /* 0x005A1A */
    CALL(Kk_0066D0, 0x00005A24u);                       /* 0x005A20 */
    if (rd16(m, a2 + 0xA0u) == 0u) {                    /* 0x005A24 */
        uint16_t w = (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u);
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a2 + 0x0Cu, w);
        wr16(m, a2 + 0x10u, 0x000Au);
    }
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA0u));           /* 0x005A3C */
    CALL(Kk_0066DE, 0x00005A46u);
    wr16(m, a2 + 0xA0u, rd16(m, a2 + 0x62u));
    if (rd16(m, a2 + 0x5Eu) != 0u) {                    /* 0x005A4C */
        wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x08u));
        wr16(m, a2 + 0x5Eu, 0u);
        if (rd8(m, a2) & 0x40u)
            wr16(m, a2 + 0x9Au, 0x0032u);
    }
    return s_exit(m, r);                                /* 0x005A6A */
}

int Kk_012438(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    int decide = 0;

    /* 0x012438 jmp $5768.w */
    if (rd8(m, a2) & 0x08u)                             /* 0x005768 */
        return s_5a1a(m, r);
    if (!(rd8(m, a5 + 0x3161u) & 0x20u)) {              /* 0x005772 */
        uint8_t b = (uint8_t)(~rd8(m, a2 + 0x67u) & 0x0Fu); /* 0x00577C..0x005782 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b != 2u)                                    /* 0x005786 */
            decide = (rd8(m, a2 + 0x0Cu) & 0x01u) ? (b & 0x04u) != 0u  /* 0x00578C */
                                                  : (b & 0x08u) != 0u; /* 0x00579C */
    }

    if (decide) {
        if (rd8(m, a2) & 0x10u) {                       /* 0x0057A2 */
            if (rd8(m, rd32(m, a2 + 0x6Cu)) & 0x20u)    /* 0x0057AA */
                return s_5fa4(m, r);
            CALL(Kk_00774E, 0x000057BCu);
            if ((int16_t)r->d[0] <= 0x00C0)             /* 0x0057BC */
                return s_5fa4(m, r);
            return s_6016(m, r);
        }
        CALL(Kk_00774E, 0x000057CCu);                   /* 0x0057C8 */
        if ((int16_t)r->d[0] <= 0x00C0)
            return s_5fa4(m, r);
        CALL(Kk_007722, 0x000057DAu);                   /* 0x0057D6 */
        if ((int16_t)r->d[0] <= 0x00C0 &&
            (rd8(m, rd32(m, a2 + 0x6Cu)) & 0x20u))      /* 0x0057E0 */
            return s_5fa4(m, r);
    } else if (rd8(m, a2) & 0x10u) {                    /* 0x0057F0 */
        return s_6016(m, r);
    }

    wr16(m, a2 + 0x5Au, 0x0003u);                       /* 0x0057FC */
    CALL(Kk_0066D0, 0x00005806u);
    s_clr_vel(m, a2);                                   /* 0x005806 */
    wr16(m, a2 + 0x96u, 0u);
    wr16(m, a2 + 0x98u, 0u);
    wr16(m, a2 + 0x9Cu, 0u);
    wr16(m, a2 + 0xA0u, 0u);
    wr16(m, a2 + 0xA2u, 0u);
    wr16(m, a2 + 0xA4u, 0u);
    wr16(m, a2 + 0x10u, 0x000Au);                       /* 0x00582E */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x9Au));
    CALL(Kk_0066DE, 0x00005844u);                       /* 0x005840 */
    wr16(m, a2 + 0x9Au, rd16(m, a2 + 0x62u));
    CALL(Kk_00765C, 0x0000584Eu);                       /* 0x00584A */
    return s_exit(m, r);
}
