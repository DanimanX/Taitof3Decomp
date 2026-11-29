/* ROM 0x14332A: queue one 0x12-byte sprite/effect command (type long
 * 0x00037E16) for the record at A4 when the queue counter A5+0x1CF2 is open.
 * Runs only while A5+0x34FE == 0 (non-zero returns immediately). D0/D1 are
 * built from the record's x/y/size words and the stage origin A5+0x1BC4/
 * A5+0x1BC6, D2 adds the A5+0x1C9E-0x41C view offset; the command is written
 * backwards from the cursor A5+0x1D04 and the cursor + counter are updated.
 * Only the low words of D0/D1/D2 change. */
#include "ea_auto.h"

int Ea_14332A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0;

    if (rd16(m, a5 + 0x34FEu) != 0u) {             /* 0x14332A tst.w $34fe(a5) */
        r->a[7] += 4u;                             /* 0x143332 rts */
        return 0;
    }

    /* 0x143334 move.w $a(a4),d0 ; 0x143338 move.w $e(a4),d1 */
    d0 = set_word(d0, rd16(m, a4 + 0x000Au));
    d1 = set_word(d1, rd16(m, a4 + 0x000Eu));
    /* 0x14333C add.w $12(a4),d0 ; 0x143340 add.w $16(a4),d1 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0012u)));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0016u)));
    /* 0x143344 sub.w $1bc4(a5),d0 ; 0x143348 sub.w $1bc6(a5),d1 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u)));
    /* 0x14334C move.w $1c9e(a5),d2 ; 0x143350 subi.w #$41c,d2 */
    d2 = set_word(d2, (uint16_t)(rd16(m, a5 + 0x1C9Eu) - 0x041Cu));
    /* 0x143354 add.w d2,d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d2));

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    if (rd16(m, a5 + 0x1CF2u) != 0u) {             /* 0x143356 tst.w $1cf2(a5) */
        a0 = rd32(m, a5 + 0x1D04u);                /* 0x14335C movea.l $1d04(a5),a0 */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x143360 clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 1u);                 /* 0x143362 move.w #$1,-(a0) */
        a0 -= 2u; wr16(m, a0, 0x004Cu);            /* 0x143366 move.w #$4c,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);       /* 0x14336A move.w d1,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d0);       /* 0x14336C move.w d0,-(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14336E clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x143370 clr.w -(a0) */
        a0 -= 4u; wr32(m, a0, 0x00037E16u);        /* 0x143372 move.l #$37e16,-(a0) */
        wr16(m, a5 + 0x1CF2u,
             (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u)); /* 0x143378 subq.w #$1,$1cf2(a5) */
        wr32(m, a5 + 0x1D04u, a0);                 /* 0x14337C move.l a0,$1d04(a5) */
        r->a[0] = a0;
    }

    r->a[7] += 4u;                                 /* 0x143380 rts */
    return 0;
}
