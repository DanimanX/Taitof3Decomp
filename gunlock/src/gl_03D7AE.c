/* ROM 0x03D7AE: initialize a multi-segment object in A4 from the 24-bit
 * descriptor pointer at A4+0x40 (top byte selects stride/tile variant), fill
 * A4+0x80 with countdown words, and fall through into 0x03D820. */
#include "gl_auto.h"

int Gl_03D7AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0, d0, d1;
    uint16_t count, i;

    wr16(m, a4 + 0x26u, rd16(m, a4 + 0x0Du));          /* 0x03D7AE move.w $d(a4), $26(a4) */
    a0 = rd32(m, a4 + 0x40u) & 0x00FFFFFFu;            /* 0x03D7B4..0x03D7BE */

    if (rd8(m, a4 + 0x40u) == 0u) {                    /* 0x03D7CC..0x03D7D0 */
        wr16(m, a4 + 0x6Au, 0x000Fu);                  /* 0x03D7C0 */
        wr16(m, a4 + 0x46u, 0x0044u);                  /* 0x03D7C6 */
    } else {
        wr16(m, a4 + 0x6Au, 0x0008u);                  /* 0x03D7D2 */
        wr16(m, a4 + 0x46u, 0x0048u);                  /* 0x03D7D8 */
    }

    d1 = set_word(r->d[1], rd16(m, a4 + 0x6Au));       /* 0x03D7DE move.w $6a(a4), d1 */
    d0 = set_word(a0, rd16(m, a0 + 2u));               /* 0x03D7E2 move.w $2(a0), d0 */
    d0 = (uint32_t)((uint16_t)d0 * (uint16_t)d1);      /* 0x03D7E6 mulu.w d1, d0 */
    d0 = set_word(d0, (uint16_t)d0 >> 1);              /* 0x03D7E8 lsr.w #1, d0 */
    d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));  /* 0x03D7EA neg.w d0 */
    d1 = set_word(d1, (uint16_t)d1 >> 1);              /* 0x03D7EC lsr.w #1, d1 */
    d0 = set_word(d0, (uint16_t)d0 + (uint16_t)d1);    /* 0x03D7EE add.w d1, d0 */
    d0 = set_word(d0, (uint16_t)d0 + rd16(m, a0));     /* 0x03D7F0 add.w (a0), d0 */
    wr16(m, a4 + 0x66u, (uint16_t)d0);                 /* 0x03D7F2 move.w d0, $66(a4) */
    a0 += 2u;                                          /* 0x03D7F6 addq.l #2, a0 */
    count = rd16(m, a0);                               /* 0x03D7F8 move.w (a0)+, $68(a4) */
    a0 += 2u;
    wr16(m, a4 + 0x68u, count);
    wr32(m, a4 + 0x60u, a0);                           /* 0x03D7FC move.l a0, $60(a4) */

    a0 = a4 + 0x0080u;                                 /* 0x03D806 lea.l $80(a4), a0 */
    d0 = 0xFFFFFFFFu;                                  /* 0x03D80A moveq #$ff, d0 */
    i = (uint16_t)(count - 1u);                        /* 0x03D800..0x03D804 */
    for (;;) {
        wr16(m, a0, (uint16_t)d0);                     /* 0x03D80C move.w d0, (a0)+ */
        a0 += 2u;
        d0 = set_word(d0, (uint16_t)d0 - 2u);          /* 0x03D80E subq.w #2, d0 */
        i--;                                           /* 0x03D810 dbra d7, $3d80c */
        if (i == 0xFFFFu)
            break;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[0] = a0;
    wr16(m, a4 + 0x64u, 0u);                           /* 0x03D814 clr.w $64(a4) */
    wr32(m, a4 + 0x04u, 0x0003D820u);                  /* 0x03D818 move.l #$3d820, $4(a4) */
    return Gl_03D820(m, r);                            /* fall through to 0x03D820 */
}
