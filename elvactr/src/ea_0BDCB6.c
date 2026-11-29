/* ROM 0x0BDCB6: pick a hit box for a map position.  The word args at SP+4,
 * SP+6, SP+8 (Z, Y, X) are clamped against the limits at A5+0x998..0x99E,
 * looked up as word indices in the offset table pointed to by A5+0x988, and
 * the walked entry gives the best threshold D0 and table pointer A0.  Then
 * every pointer in the list at 0x41B81C (count at 0x41B818) is tested against
 * its two boxes and the last match replaces D0/A0.  Both results are handed
 * back through the caller's stack words (word at SP+4, long at SP+6):
 *
 *   0BDCB6  movem.l {D0-D4 A0-A2},-(SP) ; D3 = 0
 *   0BDCBC  D0 = (word SP+4 - A5+0x99A) >> 1 ; if D0 >= A5+0x99E -> defaults
 *   0BDCCE  D2 = clamp((word SP+8 - A5+0x998) >> 2, 0, A5+0x99C-1)
 *   0BDCEA  D1 = clamp((word SP+6 - A5+0x998) >> 2, 0, A5+0x99C-1)
 *   0BDD06  A1 = long A5+0x988 ; walk offsets, keep smallest threshold
 *   0BDD9E  scan the 0x41B81C pointer list, two boxes per object
 *   0BDE70  word D0 -> SP+4 ; long A0 -> SP+6 ; restore ; rts
 *
 * Every register is restored, so only the two stack words and A7 change. */
#include "ea_auto.h"

int Ea_0BDCB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];                 /* 0x408000 */
    uint32_t sp = r->a[7];                 /* entry SP, args at SP+4..SP+9 */
    uint32_t d0v = r->d[0], d1v = r->d[1], d2v = r->d[2];
    uint32_t d3v = r->d[3], d4v = r->d[4];
    uint32_t a0v = r->a[0], a1v = r->a[1], a2v = r->a[2];
    uint16_t d0w, d1w, d2w, d3w, d4w, t, lim;
    uint32_t a0, a1, a2;

    /* 0x0BDCB6 movem.l d0-d4/a0-a2,-(a7): 8 longs, D0 first at (SP) */
    r->a[7] = sp - 32u;
    wr32(m, r->a[7] + 0u, d0v);
    wr32(m, r->a[7] + 4u, d1v);
    wr32(m, r->a[7] + 8u, d2v);
    wr32(m, r->a[7] + 12u, d3v);
    wr32(m, r->a[7] + 16u, d4v);
    wr32(m, r->a[7] + 20u, a0v);
    wr32(m, r->a[7] + 24u, a1v);
    wr32(m, r->a[7] + 28u, a2v);

    /* 0x0BDCBA moveq #0,d3 ; 0x0BDCBC..0x0BDCC4 D0 = (Z - A5+0x99A) >> 1 */
    d0w = (uint16_t)(rd16(m, sp + 4u) - rd16(m, a5 + 0x099Au));
    d0w = (uint16_t)((int16_t)d0w >> 1);            /* asr.w #1 */

    /* 0x0BDCC6 cmp.w A5+0x99E,D0 ; bcc.w 0x0BDE7E (unsigned) */
    if ((uint16_t)d0w >= rd16(m, a5 + 0x099Eu)) {
        /* 0x0BDE7E..0x0BDE88: default result, jump straight to the scan */
        d0w = 0x7FFFu;
        a0 = 0x000BD5AEu;
    } else {
        /* 0x0BDCCE..0x0BDCE8: D2 from arg SP+8 */
        t = (uint16_t)(rd16(m, sp + 8u) - rd16(m, a5 + 0x0998u));
        if ((int16_t)t < 0) {
            d2w = 0u;                               /* 0x0BDCD8 moveq #0,d2 */
        } else {
            d2w = (uint16_t)((int16_t)t >> 2);      /* 0x0BDCDC asr.w #2 */
            lim = rd16(m, a5 + 0x099Cu);
            if ((uint16_t)d2w >= lim) {             /* bcs skips the clamp */
                d2w = (uint16_t)(lim - 1u);         /* 0x0BDCE4..0x0BDCE8 */
            }
        }

        /* 0x0BDCEA..0x0BDD04: D1 from arg SP+6, same clamp */
        t = (uint16_t)(rd16(m, sp + 6u) - rd16(m, a5 + 0x0998u));
        if ((int16_t)t < 0) {
            d1w = 0u;                               /* 0x0BDCF4 moveq #0,d1 */
        } else {
            d1w = (uint16_t)((int16_t)t >> 2);      /* 0x0BDCF8 asr.w #2 */
            lim = rd16(m, a5 + 0x099Cu);
            if ((uint16_t)d1w >= lim) {
                d1w = (uint16_t)(lim - 1u);         /* 0x0BDD00..0x0BDD04 */
            }
        }

        /* 0x0BDD06 movea.l A5+0x988,A1 ; 0x0BDD0A bra.w 0x0BDD62 */
        a1 = rd32(m, a5 + 0x0988u);

        /* 0x0BDD62..0x0BDD6A: two word entries indexed by D1 and D2 */
        d1w = rd16(m, a1 + (uint32_t)((int32_t)(int16_t)d1w * 2));
        d2w = rd16(m, a1 + (uint32_t)((int32_t)(int16_t)d2w * 2));
        d2w = (uint16_t)(d2w - d1w);                /* sub.w d1,d2 */

        d4w = rd16(m, sp + 4u);                     /* 0x0BDD6C */
        d0w = 0x7FFFu;                              /* 0x0BDD70 */
        a0 = 0x000BD5AEu;                           /* 0x0BDD74 */
        d1w = (uint16_t)(0u - d1w);                 /* 0x0BDD7A neg.w d1 */
        d1w = (uint16_t)(d1w - 1u);                 /* 0x0BDD7C subq.w #1 */
        d1w = (uint16_t)(d1w + d1w);                /* 0x0BDD7E add.w d1,d1 */

        /* 0x0BDD80..0x0BDD9A: one row per count, D2.w is the dbra counter */
        for (;;) {
            a2 = a1;
            a2 += (uint32_t)(int32_t)(int16_t)
                  rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d1w);  /* adda.w */
            /* 0x0BDD86 subq.w #4,a2 ; 0x0BDD88 addq.w #4,a2 : net no-op */
            while ((int16_t)d4w > (int16_t)rd16(m, a2)) {  /* 0x0BDD8A bgt */
                a2 += 4u;                               /* 0x0BDD88 */
            }
            t = rd16(m, a2);                            /* 0x0BDD8E */
            if ((int16_t)d0w > (int16_t)t) {            /* ble skips */
                d0w = t;                                /* 0x0BDD92 move.w (a2)+,d0 */
                a2 += 2u;
                a0 = a2;                                /* 0x0BDD94 lea (a2),a0 */
                a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a2); /* 0x0BDD96 */
            }
            d1w = (uint16_t)(d1w - 2u);                 /* 0x0BDD98 */
            d2w = (uint16_t)(d2w - 1u);                 /* 0x0BDD9A dbra d2 */
            if (d2w == 0xFFFFu) {
                break;
            }
        }
    }

    /* 0x0BDD9E tst.w 0x41B818 ; bmi.w 0x0BDE70: negative count = no scan */
    if ((int16_t)rd16(m, 0x0041B818u) >= 0) {
        a2 = 0x0041B81Cu;                           /* 0x0BDDA8 lea */
        d1w = rd16(m, sp + 6u);                     /* 0x0BDDAE */
        d2w = rd16(m, sp + 8u);                     /* 0x0BDDB2 */
        d4w = rd16(m, sp + 4u);                     /* 0x0BDDB6 */
        /* 0x0BDDBA tst.w d3 ; beq 0x0BDE1E -- D3 was set to 0 at entry */
        d3w = rd16(m, 0x0041B818u);                 /* 0x0BDE1E */
        for (;;) {
            a1 = rd32(m, a2);                       /* 0x0BDE24 movea.l (a2)+,a1 */
            a2 += 4u;

            /* first box of the object: (0x24 Z-range, 0x26 Y-range, 0x2C X) */
            if (rd32(m, a1 + 0x24u) != 0u &&               /* tst.l 0x24 ; beq */
                (int16_t)d2w >= (int16_t)rd16(m, a1 + 0x24u) &&  /* blt */
                (int16_t)d1w <= (int16_t)rd16(m, a1 + 0x26u) &&  /* bgt */
                (int16_t)d0w >  (int16_t)rd16(m, a1 + 0x2Cu) &&  /* ble */
                (int16_t)d4w <= (int16_t)rd16(m, a1 + 0x2Cu)) {  /* bgt */
                d0w = rd16(m, a1 + 0x2Cu);          /* 0x0BDE44 */
                a0 = a1 + 0x24u;                    /* 0x0BDE48 lea 0x24(a1),a0 */
            }

            /* second box: (0x34, 0x36, 0x3C) */
            if ((int16_t)d2w >= (int16_t)rd16(m, a1 + 0x34u) &&  /* 0x0BDE4C blt */
                (int16_t)d1w <= (int16_t)rd16(m, a1 + 0x36u) &&  /* 0x0BDE52 bgt */
                (int16_t)d0w >  (int16_t)rd16(m, a1 + 0x3Cu) &&  /* 0x0BDE58 ble */
                (int16_t)d4w <= (int16_t)rd16(m, a1 + 0x3Cu)) {  /* 0x0BDE5E bgt */
                d0w = rd16(m, a1 + 0x3Cu);          /* 0x0BDE64 */
                a0 = a1 + 0x34u;                    /* 0x0BDE68 lea 0x34(a1),a0 */
            }

            d3w = (uint16_t)(d3w - 1u);             /* 0x0BDE6C dbra d3 */
            if (d3w == 0xFFFFu) {
                break;
            }
        }
    }

    /* 0x0BDE70: move.w D0,SP+4 ; move.l A0,SP+6 ; movem.l (a7)+ ; rts */
    wr16(m, sp + 4u, d0w);
    wr32(m, sp + 6u, a0);

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[7] = sp + 4u;                              /* the rts pops the return address */
    return 0;
}
