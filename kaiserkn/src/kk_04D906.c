/* ROM 0x04D906: initialize stage tile palette handler A2 (next callback 0x04D926) and fill A6+4+1 tile words from A6+8/9 based on A5+0x615E >= A6+6. */
#include "kk_auto.h"

int Kk_04D906(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6, a0;
    uint16_t d0w, d1w, d2w;
    uint8_t d0b, d2b;

    wr16(m, a2 - 4u, 0x0002u);                                     /* 0x04D906 move.w #$2,-$4(a2) */
    wr32(m, a2 - 0x0Cu, 0x0004D926u);                              /* 0x04D90C move.l #$4d926,-$c(a2) */
    a6 = rd32(m, a2 - 8u);                                         /* 0x04D914 movea.l -$8(a2),a6 */
    r->a[6] = a6;
    d0w = rd16(m, a5 + 0x615Eu);                                   /* 0x04D918 move.w $615e(a5),d0 */
    wr16(m, a2, d0w);                                              /* 0x04D91C move.w d0,(a2) */

    d0b = ((int16_t)d0w >= (int16_t)rd16(m, a6 + 6u)) ? 0xFFu : 0x00u; /* 0x04D91E..0x04D922 cmp.w $6(a6),d0 ; sge.b d0 ; 0x04D924 bra.b $4d942 */
    d0w = (uint16_t)(int16_t)(int8_t)d0b;                          /* 0x04D942 ext.w d0 */
    d2b = rd8(m, a6 + 9u + (uint32_t)(int32_t)(int16_t)d0w);       /* 0x04D944 move.b $9(a6,d0.w),d2 */
    d1w = rd16(m, a6 + 4u);                                        /* 0x04D948 move.w $4(a6),d1 */
    a0 = rd32(m, a6);                                              /* 0x04D94C movea.l (a6),a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);       /* 0x04D94E adda.w -$7ef8(a5),a0 */

    d0w = rd16(m, a0);                                             /* 0x04D952 move.w (a0),d0 */
    d0w &= 0xFFF0u;                                                /* 0x04D954 andi.w #$fff0,d0 */
    d2w = (uint16_t)(d2b & 0x0Fu);                                 /* 0x04D958 andi.w #$f,d2 */
    d0w = (uint16_t)(d0w + d2w);                                   /* 0x04D95C add.w d2,d0 */
    do {
        wr16(m, a0, d0w);                                          /* 0x04D95E move.w d0,(a0)+ */
        a0 += 2u;
        d1w = (uint16_t)(d1w - 1u);                                /* 0x04D960 dbra d1,$4d95e */
    } while (d1w != 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x04D964 rts */
    return 0;
}
