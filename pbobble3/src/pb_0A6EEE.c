/* ROM 0x0A6EEE: map active player input bits to a tile/palette index and update it via Pb_0043CE and Pb_004378. */
#include "pb_auto.h"

int Pb_0A6EEE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t state = rd16(m, 0x0041F772u);
    uint8_t d0b, d1b;
    uint16_t d0w, d1w, d2w;
    uint32_t a1;
    int rc;

    if (mode != 1u) {                               /* 0x0A6EEE..0x0A6EF6 cmpi.w #$1,$41f76c.l ; bne.w $a6fba */
        r->a[7] += 4u;                              /* 0x0A6FBA rts */
        return 0;
    }
    if (state != 1u && state != 2u) {               /* 0x0A6EFA..0x0A6F0C cmpi.w #$1/$2,$41f772.l */
        r->a[7] += 4u;                              /* 0x0A6FBA rts */
        return 0;
    }

    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A6F10..0x0A6F24 */
        d0b = rd8(m, 0x0041F83Cu);                  /* 0x0A6F10 move.b $41f83c.l,d0 */
        d1b = rd8(m, 0x0041F842u);                  /* 0x0A6F16 move.b $41f842.l,d1 */
    } else {
        d0b = rd8(m, 0x0041F83Du);                  /* 0x0A6F26 move.b $41f83d.l,d0 */
        d1b = rd8(m, 0x0041F843u);                  /* 0x0A6F2C move.b $41f843.l,d1 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;

    if ((d1b & 0x04u) != 0u) {                      /* 0x0A6F32..0x0A6F3A */
        d2w = 3u;
    } else if ((d0b & 0x02u) != 0u) {               /* 0x0A6F3C..0x0A6F44 */
        d2w = 2u;
    } else if ((d1b & 0x20u) != 0u) {               /* 0x0A6F46..0x0A6F4E */
        d2w = 1u;
    } else if ((d1b & 0x08u) != 0u) {               /* 0x0A6F50..0x0A6F58 */
        d2w = 1u;
    } else {                                        /* 0x0A6F5A */
        d2w = 0u;
    }
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;

    d0w = rd16(m, 0x0041F814u);                     /* 0x0A6F5E move.w $41f814.l,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    a1 = 0x000A6FBCu;                               /* 0x0A6F64 lea.l $a6fbc.l,a1 */
    a1 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x0A6F6A movea.l (a1,d0.w*4),a1 */
    if (rd16(m, 0x0041F76Cu) == 1u) {               /* 0x0A6F6E..0x0A6F76 */
        if (rd16(m, 0x0041F776u) == 0x1Du) {        /* 0x0A6F78..0x0A6F80 */
            a1 = 0x000A6FE8u;                       /* 0x0A6F98 lea.l $a6fe8.l,a1 */
        }
    } else {
        /* 0x0A6F84..0x0A6F96 (no capture reaches it yet, not counted) */
        if (rd16(m, 0x0041F76Cu) == 3u && rd16(m, 0x0041F776u) == 9u) {
            a1 = 0x000A6FE8u;
        }
    }
    r->a[1] = a1;

    r->d[0] = 0u;                                   /* 0x0A6F9E moveq #$0,d0 */
    d1w = rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d2w * 2u); /* 0x0A6FA0 move.w (a1,d2.w*2),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    push_word(m, r, d1w);                           /* 0x0A6FA4 move.w d1,-(a7) */
    push_long(m, r, 0x000A6FACu);                   /* 0x0A6FA6 jsr $43ce.l */
    rc = Pb_0043CE(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x0A6FAC addq.l #$2,a7 */

    push_word(m, r, (uint16_t)r->d[0]);             /* 0x0A6FAE move.w d0,-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);             /* 0x0A6FB0 move.w d1,-(a7) */
    push_long(m, r, 0x000A6FB8u);                   /* 0x0A6FB2 jsr $4378.l */
    rc = Pb_004378(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x0A6FB8 addq.l #$4,a7 */
    r->a[7] += 4u;                                  /* 0x0A6FBA rts */
    return 0;
}
