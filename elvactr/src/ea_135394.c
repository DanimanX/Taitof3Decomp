/* ROM 0x135394: reset the playfield "text plane" for the next scene. Programs
 * the two A5+0x3626/+0x3628 counters, writes the 0x1008 tile word to either
 * 0x62B430 (forwards) or 0x62B5D0 (backwards, when A5-0x7EC2 is set), clears
 * the 32 three-word records at 0x416180 through 0x000D38, then loads the three
 * per-stage tables: A5+0x36E0/A5+0x36E4 from the 8-byte pairs at 0x13540E and
 * A5+0x3702 from the long table at 0x13544E, indexed by (A5-0x6104) & 7.
 *
 *   135394  $3626(a5) = 9 ; $3628(a5) = $3C
 *   1353A0  tst.w -$7ec2(a5) ; bne 1353C0
 *   1353A8  a0 = $62B430 ; d0 = 0 ; d1 = $1008 ; (a0)+ = d1 ; dbra d0
 *   1353C0  a0 = $62B5D0 ; d0 = 0 ; d1 = $1008 ; -(a0) = d1 ; dbra d0
 *   1353D4  jsr $0D38
 *   1353DA  clr.w $3628(a5) ; clr.w $371c(a5) ; clr.w $371e(a5)
 *   1353E6  d0 = -$6104(a5) & 7
 *   1353EE  $36e0(a5) = (0x13540E,d0.w*8) ; $36e4(a5) = (0x135412,d0.w*8)
 *   135402  $3702(a5) = (0x13544E,d0.w*4)
 *   13540C  rts */
#include "ea_auto.h"

/* .w writes to a data register leave the upper half alone (as the captures of
 * this routine show for D0/D1). */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* 0x000D38: clear the first word of the 32 six-byte records at 0x416180.
 * Saves D0/A0 around the loop, so only memory changes. */
static void Sub_000D38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00416180u;                    /* 0x000D3C lea $416180.l,a0 */
    uint32_t d0 = 0x0000001Fu;                    /* 0x000D42 moveq #$1f,d0 */
    do {
        wr16(m, a0, 0u);                          /* 0x000D44 clr.w (a0) */
        a0 += 6u;                                 /* 0x000D46 lea $6(a0),a0 */
        d0 = (uint16_t)(d0 - 1u);                 /* 0x000D4A dbra d0 */
    } while ((uint16_t)d0 != 0xFFFFu);
    r->a[7] += 4u;                                /* 0x000D52 rts */
}

int Ea_135394(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, d0, d1;

    wr16(m, a5 + 0x3626u, 0x0009u);               /* 0x135394 move.w #$9 */
    wr16(m, a5 + 0x3628u, 0x003Cu);               /* 0x13539A move.w #$3c */

    d0 = 0u;                                      /* 0x1353AE move.w #$0,d0 */
    d1 = 0x1008u;                                 /* 0x1353B2 move.w #$1008,d1 */
    if (rd16(m, a5 - 0x7EC2u) == 0u) {            /* 0x1353A0 tst.w/bne.w */
        a0 = 0x0062B430u;                         /* 0x1353A8 lea $62b430.l,a0 */
        do {
            wr16(m, a0, (uint16_t)d1);             /* 0x1353B6 move.w d1,(a0)+ */
            a0 += 2u;
            d0 = (uint16_t)(d0 - 1u);             /* 0x1353B8 dbra d0 */
        } while ((uint16_t)d0 != 0xFFFFu);
    } else {
        a0 = 0x0062B5D0u;                         /* 0x1353C0 lea $62b5d0.l,a0 */
        do {
            a0 -= 2u;                             /* 0x1353CE move.w d1,-(a0) */
            wr16(m, a0, (uint16_t)d1);
            d0 = (uint16_t)(d0 - 1u);             /* 0x1353D0 dbra d0 */
        } while ((uint16_t)d0 != 0xFFFFu);
    }
    r->d[0] = wset(r->d[0], (uint16_t)d0);         /* D0 = $FFFF after the dbra */
    r->d[1] = wset(r->d[1], (uint16_t)d1);
    r->a[0] = a0;

    push_long(m, r, 0x1353DAu);                   /* 0x1353D4 jsr $0D38 */
    Sub_000D38(m, r);

    wr16(m, a5 + 0x3628u, 0u);                    /* 0x1353DA clr.w */
    wr16(m, a5 + 0x371Cu, 0u);                    /* 0x1353DE clr.w */
    wr16(m, a5 + 0x371Eu, 0u);                    /* 0x1353E2 clr.w */

    d0 = wset(r->d[0], rd16(m, a5 - 0x6104u));    /* 0x1353E6 move.w -$6104(a5),d0 */
    d0 = wset(d0, (uint16_t)(d0 & 7u));           /* 0x1353EA andi.w #7 */
    r->d[0] = d0;

    {   /* 0x1353EE / 0x1353F8 / 0x135402: the three per-stage tables */
        uint32_t idx = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
        wr32(m, a5 + 0x36E0u, rd32(m, 0x13540Eu + 8u * idx));
        wr32(m, a5 + 0x36E4u, rd32(m, 0x135412u + 8u * idx));
        wr32(m, a5 + 0x3702u, rd32(m, 0x13544Eu + 4u * idx));
    }

    r->a[7] += 4u;                                /* 0x13540C rts */
    return 0;
}
