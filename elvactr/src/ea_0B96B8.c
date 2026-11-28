/* ROM 0x0B96B8: reset the 16-slot object table used by the level-3 machinery.
 * Clears the 16 entries of 0x20 bytes at A5-0xA6A, rebuilds the free-list head
 * A5-0xA6E walking the same slots through the A5-0xABC pointer array, seeds
 * A5-0x866 from the 6-entry ROM table at 0x0B9734 indexed by the stage word at
 * A5-0x6104, and clears the whole step state (A5-0x86A .. A5-0x852, -0x85E,
 * -0xA70, ...) while copying the three velocity longs A5-0x84E/-0x84A/-0x846
 * into A5-0xA7C/-0xA78/-0xA74.
 *
 *   0B96B8  a0 = A5-0xA6A ; d0 = $F
 *   0B96C0  clr.l (a0) ; a0 += $20 ; dbra d0
 *   0B96CA  a0 = A5-0xA6A ; a1 = A5-0xABC ; A5-0xA6E = a1 ; d0 = $F
 *   0B96D8  (a1)+ = a0 ; a0 += $20 ; dbra d0
 *   0B96E2  d0 = $FFFF & (A5-0x6104) ; A5-0x866 = (0x0B9734,d0.w*4)
 *   0B96F0  A5-0x868 = $78 ; ... clear block ...
 *   0B9720  A5-0xA7C = A5-0x84E ; A5-0xA78 = A5-0x84A ; A5-0xA74 = A5-0x846
 *   0B9732  rts */
#include "ea_auto.h"

int Ea_0B96B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint32_t d0;

    a0 = a5 - 0x0A6Au;                            /* 0x0B96B8 lea -$a6a(a5),a0 */
    d0 = 0x0000000Fu;                             /* 0x0B96BC move.w #$f,d0 */
    do {                                          /* 0x0B96C0 clr.l (a0) */
        wr32(m, a0, 0u);
        a0 += 0x20u;                              /* 0x0B96C2 lea $20(a0),a0 */
        d0 = (uint16_t)(d0 - 1u);                 /* 0x0B96C6 dbra d0 */
    } while ((uint16_t)d0 != 0xFFFFu);

    a0 = a5 - 0x0A6Au;                            /* 0x0B96CA */
    a1 = a5 - 0x0ABCu;                            /* 0x0B96CE */
    wr32(m, a5 - 0x0A6Eu, a1);                    /* 0x0B96D2 move.l a1,-$a6e(a5) */
    d0 = 0x0000000Fu;                             /* 0x0B96D6 moveq #$f,d0 */
    do {
        wr32(m, a1, a0);                          /* 0x0B96D8 move.l a0,(a1)+ */
        a1 += 4u;
        a0 += 0x20u;                              /* 0x0B96DA lea $20(a0),a0 */
        d0 = (uint16_t)(d0 - 1u);                 /* 0x0B96DE dbra d0 */
    } while ((uint16_t)d0 != 0xFFFFu);

    d0 = rd16(m, a5 - 0x6104u);                   /* 0x0B96E2 move.w -$6104(a5),d0 */
    wr32(m, a5 - 0x0866u,                         /* 0x0B96E6 move.l (tbl,pc,d0.w),-866(a5) */
         rd32(m, 0x0B9734u + 4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0));

    wr16(m, a5 - 0x0868u, 0x0078u);               /* 0x0B96F0 move.w #$78 */
    wr16(m, a5 - 0x085Au, 0u);                    /* 0x0B96F6 clr.w */
    wr16(m, a5 - 0x0858u, 0u);                    /* 0x0B96FA */
    wr16(m, a5 - 0x0854u, 0u);                    /* 0x0B96FE */
    wr16(m, a5 - 0x0852u, 0u);                    /* 0x0B9702 */
    wr16(m, a5 - 0x086Au, 0u);                    /* 0x0B9706 */
    wr16(m, a5 - 0x085Cu, 0u);                    /* 0x0B970A */
    wr16(m, a5 - 0x0860u, 0u);                    /* 0x0B970E */
    wr16(m, a5 - 0x0862u, 0xFFFFu);               /* 0x0B9712 move.w #$ffff */
    wr16(m, a5 - 0x085Eu, 0u);                    /* 0x0B9718 clr.w */
    wr16(m, a5 - 0x0A70u, 0u);                    /* 0x0B971C clr.w */

    wr32(m, a5 - 0x0A7Cu, rd32(m, a5 - 0x084Eu)); /* 0x0B9720 move.l -$84e(a5),-$a7c(a5) */
    wr32(m, a5 - 0x0A78u, rd32(m, a5 - 0x084Au)); /* 0x0B9726 */
    wr32(m, a5 - 0x0A74u, rd32(m, a5 - 0x0846u)); /* 0x0B972C */

    r->d[0] = d0;                                 /* index word left in D0 */
    r->a[0] = a0;                                 /* A0 = A5-0x86A after the walk */
    r->a[1] = a1;                                 /* A1 = A5-0xA7C after the walk */
    r->a[7] += 4u;                                /* 0x0B9732 rts */
    return 0;
}
