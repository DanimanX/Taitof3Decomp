/* ROM 0x04F104: transform object (A2) screen coordinates relative to camera (A5-0x7EC4/0x7ECC) using descriptor (A2-8) and queue sprite via Kk_003E3C if horizontally visible. */
#include "kk_auto.h"

int Kk_04F104(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3 = rd32(m, a2 - 8u);                                /* 0x04F104 movea.l -$8(a2), a3 */
    uint32_t d4 = (uint32_t)rd16(m, a3 + 2u);                      /* 0x04F108..0x04F10A moveq #$0, d4 ; move.w $2(a3), d4 */
    uint16_t d2w, d0w, d3w, d5w;

    d4 = set_word(d4, (uint16_t)(d4 + 1u));                        /* 0x04F10E addq.w #$1, d4 */
    d2w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a5 - 0x7EC4u));    /* 0x04F110..0x04F114 move.w $4(a2), d2 ; sub.w -$7ec4(a5), d2 */
    d0w = (uint16_t)(d2w + 0x0030u);                               /* 0x04F118..0x04F11A move.w d2, d0 ; addi.w #$30, d0 */

    r->a[3] = a3;
    r->d[4] = d4;
    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = set_word(r->d[0], d0w);

    if (d0w > 0x01A0u) {                                           /* 0x04F11E..0x04F122 cmpi.w #$1a0, d0 ; bhi.b $4f13c */
        r->a[7] += 4u;                                             /* 0x04F13C rts */
        return 0;
    }

    d3w = (uint16_t)(rd16(m, a2 + 8u) - rd16(m, a5 - 0x7ECCu));    /* 0x04F124..0x04F128 move.w $8(a2), d3 ; sub.w -$7ecc(a5), d3 */
    d5w = rd16(m, a3 + 4u);                                        /* 0x04F12C move.w $4(a3), d5 */
    d0w = (uint16_t)(rd16(m, a2 + 2u) + rd16(m, a3));              /* 0x04F130..0x04F134 move.w $2(a2), d0 ; add.w (a3), d0 */

    r->d[3] = set_word(r->d[3], d3w);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[0] = set_word(r->d[0], d0w);
    return Kk_003E3C(m, r);                                        /* 0x04F136 jmp $3e3c.l */
}
