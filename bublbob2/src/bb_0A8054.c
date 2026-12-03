/* ROM 0x0A8054: resolve pending vertical check (+0x64 bit 6): enter mode +0x64 bit 1 if at +0x6A, else face A3 and call 0x0A82B6. */
#include "bb_auto.h"

/* ROM 0x0A8800: save current (X, Y) into (+0x68, +0x6A) and set pending check flag. */
static void h_0A8800(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Cu) == 5u) {                    /* 0x0A8800-0x0A8806 */
        wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x40u)); /* 0x0A881C */
        wr16(m, a6 + 0x68u, rd16(m, a6 + 0x06u));      /* 0x0A8822 */
        wr16(m, a6 + 0x6Au, rd16(m, a6 + 0x0Au));      /* 0x0A8828 */
        wr8(m, a6 + 0x6Cu, 0u);                        /* 0x0A882E */
    } else {
        wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) | 0x40u)); /* 0x0A8808 */
        wr16(m, a6 + 0x68u, rd16(m, a6 + 0x06u));      /* 0x0A880E */
        wr16(m, a6 + 0x6Au, rd16(m, a6 + 0x0Au));      /* 0x0A8814 */
    }
    r->a[7] += 4u;                                     /* 0x0A881A / 0x0A8832 rts */
}

/* ROM 0x0A82B6: run the 3-step turn-around oscillation (+0x66/+0x67), then jump via 0x01C132. */
static int h_0A82B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t t;

    if (!(rd8(m, a6 + 0x64u) & 0x01u)) {               /* 0x0A82B6-0x0A82BC */
        wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x01u)); /* 0x0A82BE */
        wr8(m, a6 + 0x66u, 3u);                        /* 0x0A82C4 */
        wr8(m, a6 + 0x67u, 0x0Au);                     /* 0x0A82CA */
    }
    t = (uint8_t)(rd8(m, a6 + 0x67u) - 1u);            /* 0x0A82D0 */
    wr8(m, a6 + 0x67u, t);
    if (t != 0u) {                                     /* 0x0A82D4 */
        r->a[7] += 4u;                                 /* 0x0A82D6 rts */
        return 0;
    }
    wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A82D8 */
    wr8(m, a6 + 0x67u, 0x0Au);                         /* 0x0A82DE */
    t = (uint8_t)(rd8(m, a6 + 0x66u) - 1u);            /* 0x0A82E4 */
    wr8(m, a6 + 0x66u, t);
    if (t != 0u) {                                     /* 0x0A82E8 */
        r->a[7] += 4u;                                 /* 0x0A82EA rts */
        return 0;
    }
    wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) & ~0x01u)); /* 0x0A82EC */
    wr8(m, a6 + 0x66u, 0u);                            /* 0x0A82F2 */
    wr8(m, a6 + 0x67u, 0u);                            /* 0x0A82F6 */
    wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A82FA */
    push_long(m, r, 0x000A8304u);                      /* 0x0A8300 bsr.w $a8800 */
    h_0A8800(m, r);
    push_long(m, r, a6);                               /* 0x0A8304 */
    push_word(m, r, 0u);                               /* 0x0A8306 */
    push_long(m, r, 0x000A8310u);                      /* 0x0A830A */
    if (Bb_01C132(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                     /* 0x0A8310 */
    r->a[7] += 4u;                                     /* 0x0A8314 rts */
    return 0;
}

int Bb_0A8054(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a6 = r->a[6];

    if (!(rd8(m, a6 + 0x64u) & 0x40u)) {               /* 0x0A8054-0x0A805A */
        r->a[7] += 4u;                                 /* 0x0A80C0 rts */
        return 0;
    }
    wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) & ~0x40u)); /* 0x0A805C */
    uint16_t d0 = rd16(m, a6 + 0x0Au);                 /* 0x0A8062 */
    r->d[0] = set_word(r->d[0], d0);
    if (d0 == rd16(m, a6 + 0x6Au)) {                   /* 0x0A8066-0x0A806A */
        if (!(rd8(m, a6 + 0x65u) & 0x08u)) {           /* 0x0A806C-0x0A8072 */
            wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x02u));  /* 0x0A8074 */
            wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x80u)); /* 0x0A807A */
        }
        r->a[7] += 4u;                                 /* 0x0A8080 / 0x0A8082 rts */
        return 0;
    }
    if (rd8(m, a6 + 0x65u) & 0x08u) {                  /* 0x0A808C-0x0A8092 */
        wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x08u)); /* 0x0A8084 */
        r->a[7] += 4u;                                 /* 0x0A808A rts */
        return 0;
    }
    d0 = (uint16_t)(rd16(m, a3 + 0x06u) - rd16(m, a6 + 0x06u)); /* 0x0A8094-0x0A8098 */
    r->d[0] = set_word(r->d[0], d0);
    uint32_t ret_pc;
    if ((int16_t)d0 > 0) {                             /* 0x0A809C bgt */
        wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) & ~0x01u)); /* 0x0A80B0 */
        ret_pc = 0x000A80C0u;
    } else {
        wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) | 0x01u));  /* 0x0A809E */
        ret_pc = 0x000A80AEu;
    }
    wr8(m, a6 + 0x6Cu, 5u);                            /* 0x0A80A4 / 0x0A80B6 */
    push_long(m, r, ret_pc);                           /* 0x0A80AA / 0x0A80BC bsr.w $a82b6 */
    if (h_0A82B6(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x0A80AE / 0x0A80C0 rts */
    return 0;
}
