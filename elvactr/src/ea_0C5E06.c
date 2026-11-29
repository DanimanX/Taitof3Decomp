/* ROM 0x0C5E06: refresh one 4-row block of the scrolling panorama.  A4 points
 * at a 10-byte descriptor {word tag, long src, long last-src}; A3 is the
 * 0x200-byte destination in playfield RAM and A2 the tile-code cursor.
 *
 *   0C5E06  tst.l 2(a4) ; bmi 0C5DDC      (src invalid: nothing to do)
 *   0C5E0C  tst.w (a4)  ; bmi 0C5F72      (tag invalid: clear + poison)
 *   0C5E12  d0 = 2(a4) ; cmp.l 6(a4),d0 ; beq 0C5DDC  (unchanged since last)
 *   0C5E1C  move.l d0,6(a4) ; 128x move.l (a1)+,(a3)+
 *   0C5F22  d7 |= (a4) ; four rows of four ascending tile codes to (a2)+,
 *           rows 0x78 bytes apart
 *   0C5F70  rts
 *
 * The invalid-tag path (0C5F72) writes -1 into both long fields and clears the
 * 0x200 destination bytes.  Callers: 0x0C5DDE sets A4=A5+0x1C8A / A5+0x1C94,
 * A3=0x61EC00 / 0x61EE00, A2=0x61C082 / 0x61C0C6, D7=0x60 / 0x70, and
 * 0x0BEB9A fills tag/src from the 8-byte table at 0x0BEC8A. */
#include "ea_auto.h"

int Ea_0C5E06(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a2 = r->a[2], a3 = r->a[3], a1;
    uint32_t d0, d7 = r->d[7];
    unsigned i, row;

    /* 0x0C5E06 tst.l $2(a4) ; bmi.b $0C5DDC (bare rts) */
    if ((int32_t)rd32(m, a4 + 2u) < 0) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0C5E0C tst.w (a4) ; bmi.w $0C5F72: invalid block */
    if ((int16_t)rd16(m, a4) < 0) {
        wr32(m, a4 + 2u, 0xFFFFFFFFu);              /* 0x0C5F72 */
        wr32(m, a4 + 6u, 0xFFFFFFFFu);              /* 0x0C5F7A */
        for (i = 0; i < 128u; i++) {                /* 0x0C5F82..0x0C6080 */
            wr32(m, a3, 0u);
            a3 += 4u;
        }
        r->a[3] = a3;
        r->a[7] += 4u;                              /* 0x0C6082 rts */
        return 0;
    }

    /* 0x0C5E12 d0 = $2(a4) ; cmp.l $6(a4),d0 ; beq.b $0C5DDC (bare rts) */
    d0 = rd32(m, a4 + 2u);
    if (d0 == rd32(m, a4 + 6u)) {
        r->d[0] = d0;
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, a4 + 6u, d0);                           /* 0x0C5E1C move.l d0,$6(a4) */

    /* 0x0C5E20 movea.l d0,a1 ; 128x move.l (a1)+,(a3)+ = 0x200 bytes */
    a1 = d0;
    for (i = 0; i < 128u; i++) {                    /* 0x0C5E22..0x0C5F20 */
        wr32(m, a3, rd32(m, a1));
        a1 += 4u;
        a3 += 4u;
    }

    /* 0x0C5F22 or.w (a4),d7: only D7's low word is touched */
    d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 | rd16(m, a4));

    /* 0x0C5F24..0x0C5F6E: 4 rows of 4 consecutive tile codes, each row starting
     * 0x78 bytes after the previous one (lea $78(a2),a2 x3). */
    for (row = 0; row < 4u; row++) {
        for (i = 0; i < 4u; i++) {
            wr16(m, a2, (uint16_t)d7);              /* move.w d7,(a2)+ */
            a2 += 2u;
            d7 = (d7 & 0xFFFF0000u) |
                 (uint16_t)((uint16_t)d7 + 1u);     /* addq.w #1,d7 */
        }
        if (row < 3u)
            a2 += 0x78u;                            /* 0x0C5F34/48/5C */
    }

    r->d[0] = d0;
    r->d[7] = d7;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;                                  /* 0x0C5F70 rts */
    return 0;
}
