/* ROM 0x04F0F8: shared routine (was private in 3 files) */
#include "kk_auto.h"

/* ROM 0x04F0F8: draw falling/flapping object A2 sprite variant via Kk_003E3C. */
int Kk_04F0F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3 = rd32(m, a2 - 8u);                                /* 0x04F0F8 movea.l -$8(a2),a3 */
    uint16_t d2w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a5 - 0x7EC4u)); /* 0x04F110..0x04F114 */
    uint16_t d0w = (uint16_t)(d2w + 0x0030u);                      /* 0x04F118..0x04F11A */
    uint16_t d3w;

    r->a[3] = a3;
    r->d[4] = (uint32_t)rd16(m, a3 + 2u);                          /* 0x04F0FC..0x04F0FE */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x01A0u) {                                           /* 0x04F11E..0x04F122 cmpi.w #$1a0,d0 ; bhi.b $4f13c */
        r->a[7] += 4u;                                             /* 0x04F13C rts */
        return 0;
    }

    d3w = (uint16_t)(rd16(m, a2 + 8u) - rd16(m, a5 - 0x7ECCu));    /* 0x04F124..0x04F128 */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[5] = set_word(r->d[5], rd16(m, a3 + 4u));                 /* 0x04F12C move.w $4(a3),d5 */
    d0w = (uint16_t)(rd16(m, a2 + 2u) + rd16(m, a3));              /* 0x04F130..0x04F134 */
    r->d[0] = set_word(r->d[0], d0w);
    return Kk_003E3C(m, r);                                        /* 0x04F136 jmp $3e3c.l */
}
