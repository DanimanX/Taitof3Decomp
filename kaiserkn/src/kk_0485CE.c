/* ROM 0x0485CE: initialize scroll-lock gauge object A2 (handler 0x0485F0) and register in A5+0x6178 via 0x04837E. */
#include "kk_auto.h"

int Kk_0485CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a4;
    uint16_t d0w, d1w, d2w;

    wr32(m, a2 - 0x0Cu, 0x000485F0u);                              /* 0x0485CE move.l #$485f0,-$c(a2) */
    wr16(m, a2 - 4u, 0x0006u);                                     /* 0x0485D6 move.w #$6,-$4(a2) */
    wr8(m, a2 + 1u, 0x03u);                                        /* 0x0485DC move.b #$3,$1(a2) */
    wr8(m, a2, 0u);                                                /* 0x0485E2 clr.b (a2) */
    wr16(m, a2 + 2u, 0u);                                          /* 0x0485E4 clr.w $2(a2) */
    wr16(m, a2 + 4u, 0u);                                          /* 0x0485E8 clr.w $4(a2) */

    /* 0x0485EC bra.w $4837e */
    d2w = (uint16_t)(rd16(m, a5 + 0x6188u) + 1u);                  /* 0x04837E..0x048382 addq.w #$1,$6188(a5) ; move.w $6188(a5),d2 */
    wr16(m, a5 + 0x6188u, d2w);
    r->d[2] = set_word(r->d[2], d2w);
    wr32(m, a5 + 0x6178u + (uint32_t)((int32_t)(int16_t)d2w * 4), a2); /* 0x048386 move.l a2,$6178(a5,d2.w*4) */

    a4 = rd32(m, a2 - 8u);                                         /* 0x04838C movea.l -$8(a2),a4 */
    r->a[4] = a4;
    d0w = rd16(m, a4);                                             /* 0x048390 move.w (a4),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d1w = rd16(m, a4 + 2u);                                        /* 0x048392 move.w $2(a4),d1 */
    r->d[1] = set_word(r->d[1], d1w);

    if (d0w <= rd16(m, a5 + 0x615Eu)) {                            /* 0x048396..0x04839A cmp.w $615e(a5),d0 ; bhi.b $483ac */
        wr16(m, a5 + 0x618Au, d2w);                                /* 0x04839C move.w d2,$618a(a5) */
        d2w = (uint16_t)(d2w + 1u);                                /* 0x0483A0 addq.w #$1,d2 */
        r->d[2] = set_word(r->d[2], d2w);
        wr16(m, a5 + 0x618Cu, d2w);                                /* 0x0483A2 move.w d2,$618c(a5) */
        wr16(m, a5 + 0x6156u, d0w);                                /* 0x0483A6 move.w d0,$6156(a5) */
        r->a[7] += 4u;                                             /* 0x0483AA rts */
        return 0;
    }

    if (d1w <= rd16(m, a5 + 0x6158u)) {                            /* 0x0483AC..0x0483B0 cmp.w $6158(a5),d1 ; bhi.b $483b6 */
        wr16(m, a5 + 0x6158u, d1w);                                /* 0x0483B2 move.w d1,$6158(a5) */
    }
    r->a[7] += 4u;                                                 /* 0x0483B6 rts */
    return 0;
}
