/* ROM 0x13190C: rewrite the two 16-word scroll-offset strips at 0x628430/
 * 0x628630 (or their mirrored halves 0x6285D0/0x6287D0 when A5-0x7EC2 is
 * set) with one word built from A5+0x34EC, then fill the 0xE8-entry line
 * tables at 0x624430/0x624630 (mirrored: 0x6245D0/0x6247D0) with the
 * 9-bit scanline offsets stepped by 0x10000 and 0x74<<8 per line. */
#include "ea_auto.h"

int Ea_13190C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp0 = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], d7 = r->d[7];
    uint32_t a0, a1;
    int flip = rd16(m, a5 - 0x7EC2u) != 0;   /* 0x131916 tst.w -$7ec2(a5) */

    /* 0x13190C..0x131914: word A5+0x34EC << 8, bit 7 set */
    d0 = set_word(d0, (uint16_t)(rd16(m, a5 + 0x34ECu) << 8));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0080u));

    /* 0x131916..0x131946: one word into the first strip (move.w #0,d1 and
     * dbra: the counter wraps to -1 in one pass, as 0xFFFF) */
    d1 = set_word(d1, 0u);
    d2 = d0;
    if (!flip) {
        a0 = 0x628430u;
        wr16(m, a0, (uint16_t)d2);
        a0 += 2u;
    } else {
        a0 = 0x6285D0u;
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d2);
    }
    d1 = set_word(d1, 0xFFFFu);              /* the dbra result */

    /* 0x131946..0x131976: the same for the second strip */
    d1 = set_word(d1, 0u);
    if (!flip) {
        a0 = 0x628630u;
        wr16(m, a0, (uint16_t)d2);
        a0 += 2u;
    } else {
        a0 = 0x6287D0u;
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d2);
    }
    d1 = set_word(d1, 0xFFFFu);

    /* 0x131976..0x13198E: line step */
    d0 = 0u;                                             /* 0x131976 moveq #$0,d0 */
    d1 = set_word(d1, rd16(m, a5 + 0x34ECu));            /* 0x131978 */
    d1 = (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 0x74); /* 0x13197C muls.w #$74 */
    d1 <<= 8;                                            /* 0x131980 lsl.l #$8 */
    d2 = set_word(d2, rd16(m, a5 + 0x34ECu));            /* 0x131982 */
    d2 = set_word(d2, (uint16_t)~(uint16_t)d2);          /* 0x131986 not.b d2 */
    d2 = d2 & 0x000000FFu;                               /* 0x131988 andi.l #$ff */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 8));    /* 0x13198E lsl.w #$8 */

    /* 0x131990..0x1319F8: 0xE8 entries */
    if (!flip) {
        a0 = 0x624430u;                                  /* 0x131998 */
        a1 = 0x624630u;                                  /* 0x13199E */
        d7 = set_word(d7, 0x00E7u);                      /* 0x1319A4 */
        do {
            d3 = d1 - d0;                                /* 0x1319A8 */
            d3 += 0x8000u;                               /* 0x1319AC */
            d3 = (d3 << 16) | (d3 >> 16);                /* 0x1319B2 swap */
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 & 0x01FFu)); /* 0x1319B4 */
            wr16(m, a0, (uint16_t)d3);                   /* 0x1319B8 */
            a0 += 2u;
            wr16(m, a1, (uint16_t)d3);                   /* 0x1319BA */
            a1 += 2u;
            d0 += 0x00010000u;                           /* 0x1319BC */
            d1 += d2;                                    /* 0x1319C2 */
            d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u));
        } while ((uint16_t)d7 != 0xFFFFu);               /* 0x1319C4 dbra d7 */
    } else {
        a0 = 0x6245D0u;                                  /* 0x1319CA */
        a1 = 0x6247D0u;                                  /* 0x1319D0 */
        d7 = set_word(d7, 0x00E7u);                      /* 0x1319D6 */
        do {
            d3 = d1 - d0;                                /* 0x1319DA */
            d3 += 0x8000u;                               /* 0x1319DE */
            d3 = (d3 << 16) | (d3 >> 16);                /* 0x1319E4 swap */
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 & 0x01FFu)); /* 0x1319E6 */
            a0 -= 2u;
            wr16(m, a0, (uint16_t)d3);                   /* 0x1319EA */
            a1 -= 2u;
            wr16(m, a1, (uint16_t)d3);                   /* 0x1319EC */
            d0 += 0x00010000u;                           /* 0x1319EE */
            d1 += d2;                                    /* 0x1319F4 */
            d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u));
        } while ((uint16_t)d7 != 0xFFFFu);               /* 0x1319F6 dbra d7 */
    }

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->d[3] = d3; r->d[7] = d7;
    r->a[0] = a0; r->a[1] = a1;
    r->a[7] = sp0 + 4u;                                  /* 0x1319C8/0x1319FA rts */
    return 0;
}
