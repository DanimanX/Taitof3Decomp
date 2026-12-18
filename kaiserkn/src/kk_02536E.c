/* ROM 0x02536E: draw 13-column player 1 health/meter bar into tile RAM (0x61CDC6..0x61CDAE) from D3.w value, A3+0x60 health, and D5 bit 2 flash flag. */
#include "kk_auto.h"

int Kk_02536E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0061CDC6u;                                     /* 0x02536E lea.l $61cdc6.l,a0 */
    uint32_t a3 = r->a[3];
    uint32_t d0 = r->d[0];
    uint32_t d2 = r->d[2];
    uint32_t d5 = r->d[5];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d0w, d2w, d7w, pal;

    d2w = 0x005Eu;                                                 /* 0x025374 move.w #$5e,d2 */
    d2 = set_word(d2, d2w);
    d0w = (uint16_t)(d3w - d2w);                                   /* 0x025378..0x02537A move.w d3,d0 ; sub.w d2,d0 */
    if ((int16_t)d3w < (int16_t)d2w) {                             /* 0x02537C bge.b $25380 */
        d0 = 0u;                                                   /* 0x02537E moveq #$0,d0 */
        d0w = 0u;
    } else {
        /* 0x025380 (no capture reaches it yet, not counted) */
        d0 = set_word(d0, d0w);
    }
    d0w = (uint16_t)(d0w + 0x00A0u);                               /* 0x025380 addi.w #$a0,d0 */
    pal = ((int16_t)rd16(m, a3 + 0x60u) <= 0x0022 && (d5 & 4u) != 0u)
          ? 0x9300u : 0x9100u;                                     /* 0x025384..0x025390 (0x0253A2 0x9300 path: no capture reaches it yet, not counted) */
    d0w |= pal;                                                    /* 0x025392 ori.w #$9100,d0 */
    wr16(m, a0, d0w);                                              /* 0x025396 move.w d0,(a0) */
    d0w = (uint16_t)(d0w + 0x0010u);                               /* 0x025398 addi.w #$10,d0 */
    wr16(m, a0 - 0x80u, d0w);                                      /* 0x02539C move.w d0,-$80(a0) */
    d0 = set_word(d0, d0w);
    a0 -= 2u;                                                      /* 0x0253B0 lea.l -$2(a0),a0 */

    d2w = 0x0056u;                                                 /* 0x0253B4 move.w #$56,d2 */
    d2 = set_word(d2, d2w);
    d7w = 10u;                                                     /* 0x0253B8 moveq #$a,d7 */
    for (;;) {
        d0w = (uint16_t)(d3w - d2w);                               /* 0x0253BA..0x0253BC move.w d3,d0 ; sub.w d2,d0 */
        if ((int16_t)d0w > 8) {                                    /* 0x0253BE..0x0253C2 cmpi.w #8,d0 ; ble.b $253c8 */
            d0 = 8u;                                               /* 0x0253C4 moveq #$8,d0 */
            d0w = 8u;
        } else if ((int16_t)d0w < 0) {                             /* 0x0253C8..0x0253CA tst.w d0 ; bpl.b $253ce */
            d0 = 0u;                                               /* 0x0253CC moveq #$0,d0 */
            d0w = 0u;
        } else {
            d0 = set_word(d0, d0w);
        }
        d0w = (uint16_t)(d0w + 0x0080u);                           /* 0x0253CE addi.w #$80,d0 */
        pal = ((int16_t)rd16(m, a3 + 0x60u) <= 0x0022 && (d5 & 4u) != 0u)
              ? 0x9300u : 0x9100u;                                 /* 0x0253D2..0x0253DE (0x0253F6 0x9300 path: no capture reaches it yet, not counted) */
        d0w |= pal;                                                /* 0x0253E0 ori.w #$9100,d0 */
        wr16(m, a0, d0w);                                          /* 0x0253E4 move.w d0,(a0) */
        d0w = (uint16_t)(d0w + 0x0010u);                           /* 0x0253E6 addi.w #$10,d0 */
        wr16(m, a0 - 0x80u, d0w);                                  /* 0x0253EA move.w d0,-$80(a0) */
        d0 = set_word(d0, d0w);

        d2w = (uint16_t)(d2w - 8u);                                /* 0x0253EE subq.w #8,d2 */
        if ((int16_t)d2w < 0) {                                    /* 0x0253F0 bpl.b $2540a */
            d2 = 0u;                                               /* 0x0253F2 moveq #$0,d2 */
            d2w = 0u;
        } else {
            d2 = set_word(d2, d2w);
        }
        a0 -= 2u;                                                  /* 0x02540A lea.l -$2(a0),a0 */
        d7w = (uint16_t)(d7w - 1u);                                /* 0x02540E dbra d7,$253ba */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    d0w = d3w;                                                     /* 0x025412 move.w d3,d0 */
    if ((int16_t)d0w < 0) {                                        /* 0x025414 bpl.b $2541a */
        /* 0x025416 (no capture reaches it yet, not counted) */
        d0 = 0u;
        d0w = 0u;
    } else if ((int16_t)d0w > 6) {                                 /* 0x02541A..0x02541E cmpi.w #6,d0 ; ble.b $25422 */
        d0 = 6u;                                                   /* 0x025420 moveq #$6,d0 */
        d0w = 6u;
    } else {
        /* 0x025422 (no capture reaches it yet, not counted) */
        d0 = set_word(d0, d0w);
    }
    d0w = (uint16_t)(d0w + 0x00A7u);                               /* 0x025422 addi.w #$a7,d0 */
    pal = ((int16_t)rd16(m, a3 + 0x60u) <= 0x0022 && (d5 & 4u) != 0u)
          ? 0x9300u : 0x9100u;                                     /* 0x025426..0x025432 (0x025444 0x9300 path: no capture reaches it yet, not counted) */
    d0w |= pal;                                                    /* 0x025434 ori.w #$9100,d0 */
    wr16(m, a0, d0w);                                              /* 0x025438 move.w d0,(a0) */
    d0w = (uint16_t)(d0w + 0x0010u);                               /* 0x02543A addi.w #$10,d0 */
    wr16(m, a0 - 0x80u, d0w);                                      /* 0x02543E move.w d0,-$80(a0) */

    r->d[0] = set_word(d0, d0w);
    r->d[2] = d2;
    r->d[7] = set_word(r->d[7], d7w);
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x025452 rts */
    return 0;
}
