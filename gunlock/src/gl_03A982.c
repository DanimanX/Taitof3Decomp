/* ROM 0x03A982: step D0 halfway toward the signed word value (D2<<8)+0x80, clamped to at most D1 units */
#include "gl_auto.h"

int Gl_03A982(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint16_t w;

    (void)m;                                   /* pure register routine */

    /* 0x03A982  lsl.w #$8,d2   (low word only) */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 << 8);
    /* 0x03A984  addi.w #$80,d2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 + 0x0080u);

    /* 0x03A988  move.w d2,d3 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)d2;
    /* 0x03A98A  sub.w d0,d3 */
    w = (uint16_t)(d3 - d0);
    d3 = (d3 & 0xFFFF0000u) | w;

    if ((int16_t)w >= 0) {                     /* 0x03A98C bpl.b 0x03A9A0 */
        /* 0x03A9A0  asr.w #1,d3 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((int16_t)(d3 & 0xFFFFu) >> 1);
        /* 0x03A9A2  cmp.w d1,d3 ; 0x03A9A4 bls.b 0x03A9AA (unsigned <=) */
        if ((uint16_t)d3 <= (uint16_t)d1) {
            /* 0x03A9AA  add.w d3,d0 */
            r->d[0] = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + (d3 & 0xFFFFu));
        } else {
            /* 0x03A9A6  add.w d1,d0 */
            r->d[0] = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + d1);
        }
    } else {                                   /* 0x03A98E */
        /* 0x03A98E  move.w d0,d3 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)d0;
        /* 0x03A990  sub.w d2,d3 */
        w = (uint16_t)(d3 - d2);
        d3 = (d3 & 0xFFFF0000u) | w;
        /* 0x03A992  asr.w #1,d3 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((int16_t)(d3 & 0xFFFFu) >> 1);
        /* 0x03A994  cmp.w d1,d3 ; 0x03A996 bls.b 0x03A99C (unsigned <=) */
        if ((uint16_t)d3 <= (uint16_t)d1) {
            /* 0x03A99C  sub.w d3,d0 */
            r->d[0] = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - (d3 & 0xFFFFu));
        } else {
            /* 0x03A998  sub.w d1,d0 */
            r->d[0] = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - d1);
        }
    }

    r->d[2] = d2;                              /* 0x03A99A/0x03A99E/0x03A9A8/0x03A9AC rts */
    r->d[3] = d3;
    r->a[7] = r->a[7] + 4u;                    /* rts pops the return address */
    return 0;
}
