/* ROM 0x017AF8: players' animation: unless A5+0x6CE5 is set, each player in
 * play (state 2) runs its script (0x01B34E); a player with bit 6 set plays
 * the blink/expression sequence *(0x01A9D0 + 4*speed byte A5+0x24E+(+0x7A))
 * by the step +0x5E (0 = keep, 0xFF = end), its tiles from the direction
 * table *(0x01AA08 + 4*(+0x6E + +0x66)); tiles 0x1C-0x1E get colour 0x60.
 * d0-d2/a0-a1/a6 are saved and restored. */
#include "bb_auto.h"

int Bb_017AF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp, a6, a1, a0;
    uint32_t sv[6];
    int p, i;
    uint16_t t;

    if (rd8(m, a5 + 0x6CE5u) != 0u)            /* 0x017AF8 */
        goto out;
    sv[0] = r->d[0]; sv[1] = r->d[1]; sv[2] = r->d[2];
    sv[3] = r->a[0]; sv[4] = r->a[1]; sv[5] = r->a[6];
    r->a[7] -= 24u;                            /* 0x017B00 movem.l d0-d2/a0-a1/a6,-(a7) */
    sp = r->a[7];
    for (i = 0; i < 6; i++)
        wr32(m, sp + 4u * (uint32_t)i, sv[i]);
    a6 = a5 - 0x36B8u;                         /* 0x017B04 */
    a1 = a5 - 0x3280u;                         /* 0x017B08 */
    for (p = 1; p >= 0; p--) {                 /* 0x017B0C move.w #1,d2 ... dbra */
        uint8_t st = rd8(m, a1);

        a1 += 1u;                              /* 0x017B10 cmpi.b #2,(a1)+ */
        if (st == 2u) {
            r->a[7] -= 4u; wr32(m, r->a[7], a6); /* 0x017B16 pea (a6) */
            r->a[6] = a6; r->a[1] = a1;
            push_long(m, r, 0x00017B1Eu);      /* 0x017B18 jsr 0x01B34E */
            Bb_01B34E(m, r);
            r->a[7] += 4u;                     /* 0x017B1E */
            if (rd8(m, a6) & 0x40u) {          /* 0x017B22 */
                uint16_t d0 = rd8(m, a5 + 0x24Eu + (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x7Au)); /* 0x017B28-0x017B32 */
                uint8_t s, v;

                a0 = rd32(m, 0x0001A9D0u + (uint32_t)d0 * 4u); /* 0x017B36 */
                s = rd8(m, a6 + 0x5Eu);        /* 0x017B3C-0x017B3E */
                wr8(m, a6 + 0x5Eu, (uint8_t)(s + 1u)); /* 0x017B42 */
                v = rd8(m, a0 + s);            /* 0x017B46 */
                if (v == 0xFFu) {
                    wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x40u)); /* 0x017B56 */
                } else if (v != 0u) {
                    uint16_t d1 = (uint16_t)(rd16(m, a6 + 0x6Eu) + rd16(m, a6 + 0x66u)); /* 0x017B5C-0x017B60 */

                    a0 = rd32(m, 0x0001AA08u + (uint32_t)(int32_t)(int16_t)d1 * 4u); /* 0x017B64 */
                    wr16(m, a6 + 4u, rd16(m, a0 - 2u + (uint32_t)v * 2u)); /* 0x017B6A */
                }
            }
        }
        t = rd16(m, a6 + 4u);                  /* 0x017B70-0x017B80 */
        if (t == 0x1Cu || t == 0x1Du || t == 0x1Eu)
            wr8(m, a6 + 0x0Eu, 0x60u);         /* 0x017B88 */
        a6 += 0x80u;                           /* 0x017B8E */
    }
    for (i = 0; i < 3; i++) r->d[i] = sv[i];   /* 0x017B96 movem.l (a7)+ */
    r->a[0] = sv[3]; r->a[1] = sv[4]; r->a[6] = sv[5];
    r->a[7] = sp + 24u;
out:
    r->a[7] += 4u;                             /* 0x017B9A rts */
    return 0;
}
