/* ROM 0x04EE62: step 0..0x9F animation counter at (A2), look up sprite offset from 0x04EE8A, and draw via 0x04F0F8 / Kk_003E3C. */
#include "kk_auto.h"

int Kk_04EE62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3;
    uint16_t d0w, d2w, d3w;

    if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                       /* 0x04EE62..0x04EE68 btst.b #$0,$13a9(a5) ; bne.w $4f0f8 */
        d0w = (uint16_t)(rd16(m, a2) + 1u);                        /* 0x04EE6C..0x04EE6E move.w (a2),d0 ; addq.w #$1,d0 */
        if (d0w < 0x00A0u) {                                       /* 0x04EE70..0x04EE74 cmpi.w #$a0,d0 ; bcs.b $4ee78 */
            r->d[0] = set_word(r->d[0], d0w);
        } else {
            d0w = 0u;                                              /* 0x04EE76 moveq #$0,d0 */
            r->d[0] = 0u;
        }
        wr16(m, a2, d0w);                                          /* 0x04EE78 move.w d0,(a2) */
        d0w >>= 3;                                                 /* 0x04EE7A lsr.w #$3,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a2 + 2u, rd16(m, 0x0004EE8Au + (uint32_t)d0w * 2u)); /* 0x04EE7C move.w $4ee8a(pc,d0.w*2),$2(a2) ; 0x04EE82 nop ; 0x04EE84 nop */
    }

    /* 0x04F0F8 */
    a3 = rd32(m, a2 - 8u);                                         /* 0x04F0F8 movea.l -$8(a2),a3 */
    r->a[3] = a3;
    r->d[4] = (uint32_t)rd16(m, a3 + 2u);                          /* 0x04F0FC..0x04F0FE moveq #$0,d4 ; move.w $2(a3),d4 */

    d2w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a5 - 0x7EC4u));    /* 0x04F110..0x04F114 move.w $4(a2),d2 ; sub.w -$7ec4(a5),d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d0w = (uint16_t)(d2w + 0x0030u);                               /* 0x04F118..0x04F11A move.w d2,d0 ; addi.w #$30,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x01A0u) {                                           /* 0x04F11E..0x04F122 cmpi.w #$1a0,d0 ; bhi.b $4f13c */
        r->a[7] += 4u;                                             /* 0x04F13C rts */
        return 0;
    }

    d3w = (uint16_t)(rd16(m, a2 + 8u) - rd16(m, a5 - 0x7ECCu));    /* 0x04F124..0x04F128 move.w $8(a2),d3 ; sub.w -$7ecc(a5),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[5] = set_word(r->d[5], rd16(m, a3 + 4u));                 /* 0x04F12C move.w $4(a3),d5 */
    d0w = (uint16_t)(rd16(m, a2 + 2u) + rd16(m, a3));              /* 0x04F130..0x04F134 move.w $2(a2),d0 ; add.w (a3),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    return Kk_003E3C(m, r);                                        /* 0x04F136 jmp $3e3c.l */
}
