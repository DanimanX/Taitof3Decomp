/* ROM 0x0EF1A4: sprite RAM init: clear 0x8000 words from A0 (the caller's
 * 0x600000), load the two page headers (0x0EF20A), the sprite control word
 * (0x0EF230) and the first sprite records (0x0EF1DC), then write the control
 * word to both pages at +0x2A and set the two write pointers
 * (A5-0x7390 = 0x603420, A5-0x738C = 0x60B420).
 *
 * Fixed (full-register check): the two bsr helpers 0x0EF20A and 0x0EF1DC return
 * through their own rts, so their pushed return address is popped after each
 * call (SP was ending 8 low). */
#include "bb_auto.h"

/* ROM 0x0EF20A: copy the 12-long page header (0x0EF246, or 0x0EF276 when the
 * word at A5-0x8000 is set) to 0x600000 and 0x608000. */
static void sprite_headers(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x000EF246u, a1 = 0x00600000u, a2 = 0x00608000u;
    uint16_t d0;

    if (rd16(m, r->a[5] - 0x8000u) != 0u)              /* 0x0EF20E tst.w / 0x0EF212 beq */
        a0 = 0x000EF276u;                              /* 0x0EF214 lea.l */
    d0 = 0x000Bu;                                      /* 0x0EF224 moveq #$b,d0 */
    for (;;) {
        wr32(m, a1, rd32(m, a0));                      /* 0x0EF226 move.l (a0),(a1)+ */
        a1 += 4u;
        wr32(m, a2, rd32(m, a0));                      /* 0x0EF228 move.l (a0)+,(a2)+ */
        a2 += 4u;
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)                             /* 0x0EF22A dbra d0 */
            break;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
}

/* ROM 0x0EF1DC: stamp the 4-long sprite record from 0x0EF2A6 into 0x2E
 * records (16 bytes apart) of both sprite pages. */
static void sprite_records(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00600030u, a1 = 0x00608030u, rec[4];
    uint16_t d0;

    for (unsigned i = 0; i < 4u; ++i) {                /* 0x0EF1E8 movem.l (d16,PC),d1-d4 */
        rec[i] = rd32(m, 0x000EF2A6u + 4u * i);
        r->d[1u + i] = rec[i];
    }
    d0 = 0x002Du;                                      /* 0x0EF1F0 move.w #$2d,d0 */
    for (;;) {
        for (unsigned i = 0; i < 4u; ++i)
            wr32(m, a0 + 4u * i, rec[i]);              /* 0x0EF1F4 movem.l d1-d4,(a0) */
        for (unsigned i = 0; i < 4u; ++i)
            wr32(m, a1 + 4u * i, rec[i]);              /* 0x0EF1F8 movem.l d1-d4,(a1) */
        a0 += 0x10u;                                   /* 0x0EF1FC adda.w #$10,a0 */
        a1 += 0x10u;                                   /* 0x0EF200 adda.w #$10,a1 */
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)                             /* 0x0EF204 dbra d0 */
            break;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    r->a[1] = a1;
}

int Bb_0EF1A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a5 = r->a[5];
    uint32_t d0;
    uint16_t w;

    d0 = (r->d[0] & 0xFFFF0000u) | 0x7FFFu;            /* 0x0EF1A4 move.w #$7fff,d0 */
    for (;;) {
        wr16(m, a0, 0u);                               /* 0x0EF1A8 clr.w (a0)+ */
        a0 += 2u;
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u));
        if ((uint16_t)d0 == 0xFFFFu)                   /* 0x0EF1AA dbra d0 */
            break;
    }
    r->d[0] = d0;
    r->a[0] = a0;

    push_long(m, r, 0x000EF1B2u);                      /* 0x0EF1AE bsr.w 0x0EF20A */
    sprite_headers(m, r);
    r->a[7] += 4u;                                     /* rts of 0x0EF20A */
    push_long(m, r, 0x000EF1B6u);                      /* 0x0EF1B2 bsr.w 0x0EF230 */
    if (Bb_0EF230(m, r) < 0)
        return -1;
    push_long(m, r, 0x000EF1BAu);                      /* 0x0EF1B6 bsr.w 0x0EF1DC */
    sprite_records(m, r);
    r->a[7] += 4u;                                     /* rts of 0x0EF1DC */

    w = rd16(m, a5 - 0x7388u);                         /* 0x0EF1BA */
    wr16(m, 0x0060002Au, w);
    wr16(m, 0x0060802Au, w);                           /* 0x0EF1C2 */
    wr32(m, a5 - 0x7390u, 0x00603420u);                /* 0x0EF1CA */
    wr32(m, a5 - 0x738Cu, 0x0060B420u);                /* 0x0EF1D2 */
    r->a[7] += 4u;                                     /* 0x0EF1DA rts */
    return 0;
}
