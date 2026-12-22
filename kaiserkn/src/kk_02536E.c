/* ROM 0x02536E: draw the 13-column gauge of player 1 in tile RAM (0x61CDC6 leftwards, two rows) from the value D3.w; palette 0x9300
 * instead of 0x9100 while energy +0x60 (A3) <= 0x22 and D5 bit 2 is set (flashing). */
#include "kk_auto.h"

int Kk_02536E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0061CDC6u;                                             /* 0x02536E lea.l $61cdc6.l, a0 */
    r->d[2] = set_word(r->d[2], 0x005Eu);                              /* 0x025374 move.w #$5e, d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                    /* 0x025378 move.w d3, d0 */
    {                                                                  /* 0x02537A..0x02537C sub.w d2, d0 ; bge.b $25380 */
        const uint16_t s = (uint16_t)r->d[2], d = (uint16_t)r->d[0];
        r->d[0] = set_word(r->d[0], (uint16_t)(d - s));
        if ((int16_t)d >= (int16_t)s) goto L_025380;
    }
    r->d[0] = 0u;                                                      /* 0x02537E moveq #$0, d0 */
L_025380:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A0u)); /* 0x025380 addi.w #$a0, d0 */
    if ((int16_t)rd16(m, r->a[3] + 0x60u) > 34) goto L_025392;         /* 0x025384..0x02538A cmpi.w #$22, $60(a3) ; bgt.b $25392 */
    if ((r->d[5] & 0x4u) != 0u) goto L_0253A2;                         /* 0x02538C..0x025390 btst.b #$2, d5 ; bne.b $253a2 */
L_025392:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x9100u)); /* 0x025392 ori.w #$9100, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x025396 move.w d0, (a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x025398 addi.w #$10, d0 */
    wr16(m, r->a[0] - 0x80u, (uint16_t)r->d[0]);                       /* 0x02539C move.w d0, -$80(a0) */
    goto L_0253B0;                                                     /* 0x0253A0 bra.b $253b0 */
L_0253A2:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x9300u)); /* 0x0253A2 ori.w #$9300, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x0253A6 move.w d0, (a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x0253A8 addi.w #$10, d0 */
    wr16(m, r->a[0] - 0x80u, (uint16_t)r->d[0]);                       /* 0x0253AC move.w d0, -$80(a0) */
L_0253B0:
    r->a[0] -= 0x2u;                                                   /* 0x0253B0 lea.l -$2(a0), a0 */
    r->d[2] = set_word(r->d[2], 0x0056u);                              /* 0x0253B4 move.w #$56, d2 */
    r->d[7] = 0xAu;                                                    /* 0x0253B8 moveq #$a, d7 */
L_0253BA:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                    /* 0x0253BA move.w d3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[2])); /* 0x0253BC sub.w d2, d0 */
    if ((int16_t)r->d[0] <= 8) goto L_0253C8;                          /* 0x0253BE..0x0253C2 cmpi.w #$8, d0 ; ble.b $253c8 */
    r->d[0] = 8u;                                                      /* 0x0253C4 moveq #$8, d0 */
    goto L_0253CE;                                                     /* 0x0253C6 bra.b $253ce */
L_0253C8:
    if ((int16_t)r->d[0] >= 0) goto L_0253CE;                          /* 0x0253C8..0x0253CA tst.w d0 ; bpl.b $253ce */
    r->d[0] = 0u;                                                      /* 0x0253CC moveq #$0, d0 */
L_0253CE:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0080u)); /* 0x0253CE addi.w #$80, d0 */
    if ((int16_t)rd16(m, r->a[3] + 0x60u) > 34) goto L_0253E0;         /* 0x0253D2..0x0253D8 cmpi.w #$22, $60(a3) ; bgt.b $253e0 */
    if ((r->d[5] & 0x4u) != 0u) goto L_0253F6;                         /* 0x0253DA..0x0253DE btst.b #$2, d5 ; bne.b $253f6 */
L_0253E0:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x9100u)); /* 0x0253E0 ori.w #$9100, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x0253E4 move.w d0, (a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x0253E6 addi.w #$10, d0 */
    wr16(m, r->a[0] - 0x80u, (uint16_t)r->d[0]);                       /* 0x0253EA move.w d0, -$80(a0) */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0008u)); /* 0x0253EE..0x0253F0 subq.w #$8, d2 ; bpl.b $2540a */
    if ((int16_t)r->d[2] >= 0) goto L_02540A;
    r->d[2] = 0u;                                                      /* 0x0253F2 moveq #$0, d2 */
    goto L_02540A;                                                     /* 0x0253F4 bra.b $2540a */
L_0253F6:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x9300u)); /* 0x0253F6 ori.w #$9300, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x0253FA move.w d0, (a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x0253FC addi.w #$10, d0 */
    wr16(m, r->a[0] - 0x80u, (uint16_t)r->d[0]);                       /* 0x025400 move.w d0, -$80(a0) */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0008u)); /* 0x025404..0x025406 subq.w #$8, d2 ; bpl.b $2540a */
    if ((int16_t)r->d[2] >= 0) goto L_02540A;
    r->d[2] = 0u;                                                      /* 0x025408 moveq #$0, d2 */
L_02540A:
    r->a[0] -= 0x2u;                                                   /* 0x02540A lea.l -$2(a0), a0 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x02540E dbra d7, $253ba */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0253BA;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                    /* 0x025412..0x025414 move.w d3, d0 ; bpl.b $2541a */
    if ((int16_t)r->d[0] >= 0) goto L_02541A;
    r->d[0] = 0u;                                                      /* 0x025416 moveq #$0, d0 */
    goto L_025422;                                                     /* 0x025418 bra.b $25422 */
L_02541A:
    if ((int16_t)r->d[0] <= 6) goto L_025422;                          /* 0x02541A..0x02541E cmpi.w #$6, d0 ; ble.b $25422 */
    r->d[0] = 6u;                                                      /* 0x025420 moveq #$6, d0 */
L_025422:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A7u)); /* 0x025422 addi.w #$a7, d0 */
    if ((int16_t)rd16(m, r->a[3] + 0x60u) > 34) goto L_025434;         /* 0x025426..0x02542C cmpi.w #$22, $60(a3) ; bgt.b $25434 */
    if ((r->d[5] & 0x4u) != 0u) goto L_025444;                         /* 0x02542E..0x025432 btst.b #$2, d5 ; bne.b $25444 */
L_025434:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x9100u)); /* 0x025434 ori.w #$9100, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x025438 move.w d0, (a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x02543A addi.w #$10, d0 */
    wr16(m, r->a[0] - 0x80u, (uint16_t)r->d[0]);                       /* 0x02543E move.w d0, -$80(a0) */
    goto L_025452;                                                     /* 0x025442 bra.b $25452 */
L_025444:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x9300u)); /* 0x025444 ori.w #$9300, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x025448 move.w d0, (a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x02544A addi.w #$10, d0 */
    wr16(m, r->a[0] - 0x80u, (uint16_t)r->d[0]);                       /* 0x02544E move.w d0, -$80(a0) */
L_025452:
    r->a[7] += 4u;                                                     /* 0x025452 rts  */
    return 0;
}
