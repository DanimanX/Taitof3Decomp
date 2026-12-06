/* ROM 0x0B6050: check active player D7's 8-byte name against the 37 preset
 * strings at 0x0B58BC and dispatch any substring match via 0x0B60B4.
 * Fix: write movem.l d0-d7,-(a7) and keep the running d1 in the register. */
#include "bb_auto.h"

/* ROM 0x0B6180: replace 8-byte name A5+0x6DCC+8*D4 from 0x0B59E4+8*D0. */
static int h_0B6180(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t src = 0x000B59E4u + (uint32_t)((int32_t)(int16_t)r->d[0] * 8);
    uint32_t dst = a5 + 0x6DCCu + (uint32_t)((int32_t)(int16_t)r->d[4] * 8);

    wr32(m, dst, rd32(m, src));                /* 0x0B6180 */
    wr32(m, dst + 4u, rd32(m, src + 4u));      /* 0x0B618A */
    r->a[7] += 4u;                             /* 0x0B6194 rts */
    return 0;
}

/* ROM 0x0B6196: special name match: play sound 0x78 if allowed, set unlock flag,
 * and replace name via 0x0B6180. */
static int h_0B6196(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0;

    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {         /* 0x0B6196-0x0B61A8 */
        wr16(m, a5 - 0x32B4u, 0x0078u);        /* 0x0B61B8 */
        push_word(m, r, 0x0078u);              /* 0x0B61BE */
        push_long(m, r, 0x000B61C8u);          /* 0x0B61C2 jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0B61C8 addq.l #2,a7 */
    } else {
        wr16(m, r->a[7] - 2u, 0x0078u);        /* 0x0B61AA-0x0B61B6 */
    }
    d0 = (uint16_t)(((uint16_t)r->d[0] - 9u) & 7u); /* 0x0B61CA-0x0B61CE */
    wr8(m, a5 + 0x6A9Du + (uint32_t)(int16_t)d0, 1u); /* 0x0B61D2 */
    d0 = (uint16_t)(d0 + 9u);                  /* 0x0B61DA */
    r->d[0] = set_word(r->d[0], d0);
    return h_0B6180(m, r);                     /* 0x0B61DE bra.b 0x0B6180 */
}

/* ROM 0x0B621E: roll RNG via 0x00657A and copy random name from 0x0B5A3C. */
static int h_0B621E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, off;

    push_long(m, r, 0x000B6224u);              /* 0x0B621E jsr 0x00657A */
    if (Bb_00657A(m, r) < 0)
        return -1;
    d0 = rd32(m, a5 - 0x0AFAu) & 0x3Fu;        /* 0x0B6224-0x0B6228 */
    r->d[0] = d0;
    off = (uint32_t)((int32_t)(int16_t)r->d[4] * 8);
    wr32(m, a5 + 0x6DCCu + off, rd32(m, 0x000B5A3Cu + d0 * 8u)); /* 0x0B622E */
    wr32(m, a5 + 0x6DD0u + off, rd32(m, 0x000B5A40u + d0 * 8u)); /* 0x0B6238 */
    r->a[7] += 4u;                             /* 0x0B6242 rts */
    return 0;
}

int Bb_0B6050(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t saved_d[8];
    uint8_t d4b;
    int i;

    for (i = 0; i < 8; i++)                    /* 0x0B6050 movem.l d0-d7,-(a7) */
        saved_d[i] = r->d[i];
    r->a[7] -= 32u;
    for (i = 0; i < 8; i++)
        wr32(m, r->a[7] + 4u * (uint32_t)i, saved_d[i]);
    d4b = rd8(m, a5 + 0x6DC8u + (uint32_t)(int16_t)r->d[7]); /* 0x0B6054 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    if (d4b != 0u) {                           /* 0x0B605A beq.b 0x0B60AE */
        uint16_t d4 = (uint16_t)((d4b & 7u) - 1u); /* 0x0B605C-0x0B6060 */
        uint16_t d0 = 0x0024u;                 /* 0x0B6062 */
        uint16_t limit = (uint16_t)((d4 << 3) + 8u);

        r->d[4] = set_word(r->d[4], d4);
        do {
            uint16_t d6 = (uint16_t)(d4 << 3); /* 0x0B6066-0x0B6068 */
            uint16_t d7 = 6u;                  /* 0x0B606A */

            do {
                uint16_t d5 = d6;              /* 0x0B606E */
                uint16_t d1 = (uint16_t)(d0 << 3); /* 0x0B6070-0x0B6072 */
                uint16_t d2 = 7u;              /* 0x0B6074 */
                int matched = 1;

                do {
                    uint8_t ch;

                    if ((int16_t)d5 > (int16_t)limit) { /* 0x0B607E-0x0B6080 */
                        matched = -1;
                        break;
                    }
                    ch = rd8(m, 0x000B58BCu + (uint32_t)(int16_t)d1); /* 0x0B6082 */
                    if (ch == 0u)              /* 0x0B6088 beq.b 0x0B609A */
                        break;
                    if (ch != rd8(m, a5 + 0x6DCCu + (uint32_t)(int16_t)d5)) { /* 0x0B608A-0x0B6090 */
                        matched = 0;
                        break;
                    }
                    d1 = (uint16_t)(d1 + 1u);  /* 0x0B6092 */
                    d5 = (uint16_t)(d5 + 1u);  /* 0x0B6094 */
                    d2 = (uint16_t)(d2 - 1u);  /* 0x0B6096 dbra */
                } while (d2 != 0xFFFFu);
                if (matched < 0)
                    break;
                if (matched > 0) {
                    uint32_t target = rd32(m, 0x000B60B4u + (uint32_t)(int16_t)d0 * 4u);

                    r->d[0] = set_word(r->d[0], d0);
                    r->d[2] = set_word(r->d[2], d0); /* 0x0B609A */
                    r->d[1] = set_word(r->d[1], d1); /* 0x0B6092: running match pointer */
                    push_long(m, r, 0x000B60A2u); /* 0x0B609C jsr */
                    switch (target) {
                    case 0x000B6180u:
                        if (h_0B6180(m, r) < 0) return -1;
                        break;
                    case 0x000B6196u:
                        if (h_0B6196(m, r) < 0) return -1;
                        break;
                    case 0x000B621Eu:
                        if (h_0B621E(m, r) < 0) return -1;
                        break;
                    default:
                        return -1;
                    }
                    goto done;                 /* 0x0B60A2 bra.b 0x0B60AE */
                }
                d6 = (uint16_t)(d6 + 1u);      /* 0x0B60A4 */
                d7 = (uint16_t)(d7 - 1u);      /* 0x0B60A6 dbra */
            } while (d7 != 0xFFFFu);
            d0 = (uint16_t)(d0 - 1u);          /* 0x0B60AA dbra */
        } while (d0 != 0xFFFFu);
    }
done:
    for (i = 0; i < 8; i++)                    /* 0x0B60AE movem.l (a7)+,d0-d7 */
        r->d[i] = saved_d[i];
    r->a[7] += 32u;                            /* movem.l (a7)+ */
    r->a[7] += 4u;                             /* 0x0B60B2 rts */
    return 0;
}
