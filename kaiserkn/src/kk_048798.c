/* ROM 0x048798: scale screen X (D2.w) by parallax factor A5+0x5694[D1.w], offset Y (D3.w) by D1.w, draw via 0x04DBB6, and restore D2/D3.w. */
#include "kk_auto.h"

int Kk_048798(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    int32_t prod;
    uint32_t d2;
    uint32_t tmp;
    int rc;

    r->a[3] = (uint32_t)(int32_t)(int16_t)d2w;                     /* 0x048798 movea.w d2,a3 */
    r->a[6] = (uint32_t)(int32_t)(int16_t)d3w;                     /* 0x04879A movea.w d3,a6 */
    r->d[3] = set_word(r->d[3], (uint16_t)(d3w + d1w));            /* 0x04879C add.w d1,d3 */

    prod = (int32_t)(int16_t)d2w * (int32_t)(int16_t)rd16(m, r->a[5] + 0x5694u + (int32_t)(int16_t)d1w * 2); /* 0x04879E muls.w $5694(a5,d1.w*2),d2 */
    prod <<= 4;                                                    /* 0x0487A4 asl.l #$4,d2 */
    d2 = ((uint32_t)prod >> 16) | ((uint32_t)prod << 16);          /* 0x0487A6 swap d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)r->d[6])); /* 0x0487A8 add.w d6,d2 */
    r->d[2] = d2;

    push_long(m, r, 0x000487B0u);                                  /* 0x0487AA jsr $4dbb6.l */
    rc = Kk_04DBB6(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[3] = set_word(r->d[3], (uint16_t)r->a[6]);                /* 0x0487B0 move.w a6,d3 */
    tmp = r->d[2];                                                 /* 0x0487B2 exg.l d2,a3 */
    r->d[2] = r->a[3];
    r->a[3] = tmp;
    r->a[7] += 4u;                                                 /* 0x0487B4 rts */
    return 0;
}
