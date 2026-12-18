/* ROM 0x022156: compute projectile sprite frame (A2+0x18) from descriptor A4 and draw via Kk_003E34 when non-negative. */
#include "kk_auto.h"

int Kk_022156(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint16_t d0w, d1w, d2w, d3w, d5w;
    int rc;

    d0w = rd16(m, a4 + 2u);                                        /* 0x022156 move.w $2(a4), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w < 0) {                                        /* 0x02215A bmi.b $22188 */
        r->a[7] += 4u;                                             /* 0x022188 rts */
        return 0;
    }

    d0w = (uint16_t)(d0w + rd16(m, a2 + 0x16u));                   /* 0x02215C add.w $16(a2), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a2 + 0x18u, d0w);                                      /* 0x022160 move.w d0, $18(a2) */

    d2w = (uint16_t)((r->d[2] & 0xFFFFu) + rd16(m, a2 + 4u));      /* 0x022164 add.w $4(a2), d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = (uint16_t)((r->d[3] & 0xFFFFu) + rd16(m, a2 + 8u));      /* 0x022168 add.w $8(a2), d3 */
    d3w = (uint16_t)(d3w + rd16(m, a2 + 0x58u));                   /* 0x02216C add.w $58(a2), d3 */
    r->d[3] = set_word(r->d[3], d3w);

    r->d[4] = 0x0000000Cu;                                         /* 0x022170..0x022172 moveq #0, d4 ; move.w #$c, d4 */

    d5w = (uint16_t)(rd16(m, a2 + 0x12u) | rd16(m, a2 + 0x0Cu));   /* 0x022176..0x02217A move.w $12(a2), d5 ; or.w $c(a2), d5 */
    d1w = rd16(m, a4 + 4u);                                        /* 0x02217E move.w $4(a4), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d5w ^= d1w;                                                    /* 0x022182 eor.w d1, d5 */
    r->d[5] = set_word(r->d[5], d5w);

    push_long(m, r, 0x00022188u);                                  /* 0x022184 jsr $3e34.w */
    rc = Kk_003E34(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 4u;                                                 /* 0x022188 rts */
    return 0;
}
