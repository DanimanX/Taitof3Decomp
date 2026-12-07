/* ROM 0x0C03CC: per-object motion dispatcher for one frame: extract the 2-bit
 * motion mode {14:2} of the shared parameter block (P = long at A4+0x9C,
 * field at P+0x20) and jump through the pointer table at 0x0C03E0 into one of
 * four inline handlers that move the object by the block's word/long
 * velocities (+0x22/+0x26) and then apply gravity to the long velocity at
 * A4+0xC6.  Only D0 (and D1 on one path) are left modified; nothing is pushed
 * and no other register changes.
 *
 *   0C03CC  bfextu ([$9c,a4],$20){14:2},d0     ; indirect: rd32(A4+0x9C)+0x20
 *   0C03D6  jmp ([$c03e0,pc,d0.w*4])           ; table 0C03E0:
 *                                               ;  0 -> 0C03F0  1 -> 0C0488
 *                                               ;  2 -> 0C03F6  3 -> 0C0426
 *   0C03F0  handler 0: word-vs-long motion, then 0C0416
 *   0C03F6  handler 2 body (also the fall-through of handler 0)
 *   0C0416  stop long motion when the flag at A4+0x86 is negative
 *   0C0426  handler 3: rebuild long velocities, optional negation, fraction
 *   0C0488  handler 1 (and merge of handler 3): gravity + integrate position
 *   0C04A0  rts
 */
#include "ea_auto.h"

int Ea_0C03CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t p  = rd32(m, a4 + 0x009Cu);   /* shared parameter block pointer */
    uint32_t d0, d1 = r->d[1];   /* D1 is only written on the 0x0C046C path */

    /* 0x0C03CC bfextu ([$9c,a4],$20){14:2},d0: zero-extended 2-bit mode from
     * bits 14-15 (the low two bits of the word) at P+0x20. */
    d0 = rd16(m, p + 0x0020u) & 0x0003u;

    /* 0x0C03D6 jmp ([$c03e0,pc,d0.w*4]): rd32(0x0C03E0 + mode*4) */
    switch (d0) {
    case 0u:                                            /* -> 0x0C03F0 */
        if (rd16(m, a4 + 0x0080u) == 0) {               /* 0x0C03F0 tst.w / beq 0x0C0416 */
            if ((int16_t)rd16(m, a4 + 0x0086u) >= 0) {  /* 0x0C0416 tst.w ; bmi */
                wr32(m, a4 + 0x00C2u, 0u);              /* 0x0C041C clr.l */
                wr32(m, a4 + 0x00C6u, 0u);              /* 0x0C0420 clr.l */
            }
            break;
        }
        /* nonzero: fall through into the 0x0C03F6 body */
        /* FALLTHROUGH */
    case 2u:                                            /* -> 0x0C03F6 */
        /* 0x0C03F6 move.w (P+0x22),d0 */
        d0 = set_word(d0, rd16(m, p + 0x0022u));
        if (rd16(m, a4 + 0x006Au) != 0) {               /* 0x0C03FE tst.w / beq */
            /* 0x0C0404 neg.w d0 */
            d0 = set_word(d0, (uint16_t)(0u - (d0 & 0xFFFFu)));
        }
        /* 0x0C0406 add.w d0,$a0(a4) */
        wr16(m, a4 + 0x00A0u, (uint16_t)(rd16(m, a4 + 0x00A0u) + (d0 & 0xFFFFu)));
        /* 0x0C040A move.w (P+0x26),d0 */
        d0 = set_word(d0, rd16(m, p + 0x0026u));
        /* 0x0C0412 add.w d0,$a4(a4) */
        wr16(m, a4 + 0x00A4u, (uint16_t)(rd16(m, a4 + 0x00A4u) + (d0 & 0xFFFFu)));
        /* 0x0C0416 tst.w $86(a4) ; bmi 0x0C0424 */
        if ((int16_t)rd16(m, a4 + 0x0086u) >= 0) {
            wr32(m, a4 + 0x00C2u, 0u);                  /* 0x0C041C clr.l */
            wr32(m, a4 + 0x00C6u, 0u);                  /* 0x0C0420 clr.l */
        }
        break;

    case 3u:                                            /* -> 0x0C0426 */
        /* 0x0C0426 tst.w $80(a4) ; beq 0x0C0488 */
        if (rd16(m, a4 + 0x0080u) == 0)
            goto gravity;
        /* 0x0C042C tst.w $86(a4) ; bmi 0x0C0488 */
        if ((int16_t)rd16(m, a4 + 0x0086u) < 0)
            goto gravity;
        wr16(m, a4 + 0x00A2u, 0u);                      /* 0x0C0432 clr.w */
        wr16(m, a4 + 0x00A6u, 0u);                      /* 0x0C0436 clr.w */
        /* 0x0C043A / 0x0C0444 move.l (P+0x22),$c2(a4) ; (P+0x26),$c6(a4) */
        wr32(m, a4 + 0x00C2u, rd32(m, p + 0x0022u));
        wr32(m, a4 + 0x00C6u, rd32(m, p + 0x0026u));
        if (rd16(m, a4 + 0x006Au) != 0) {               /* 0x0C044E tst.w / beq */
            /* 0x0C0454 neg.l $c2(a4) */
            wr32(m, a4 + 0x00C2u, 0u - rd32(m, a4 + 0x00C2u));
        }
        /* 0x0C0458 move.l ([$ae,a4],$c),d0 : rd32(rd32(A4+0xAE)+0x0C) */
        d0 = rd32(m, rd32(m, a4 + 0x00AEu) + 0x000Cu);
        d0 &= 0x00000400u;                              /* 0x0C0460 andi.l #$400 */
        if (d0 == 0)                                    /* 0x0C0466 beq */
            goto gravity;
        /* 0x0C0468 / 0x0C046C : keep only the high words of $48/$4A */
        d0 = rd32(m, a4 + 0x0048u);
        d1 = rd32(m, a4 + 0x004Au);
        d0 &= 0xFFFF0000u;                              /* 0x0C0470 clr.w d0 */
        d1 &= 0xFFFF0000u;                              /* 0x0C0472 clr.w d1 */
        wr32(m, a4 + 0x00C2u, rd32(m, a4 + 0x00C2u) + d0); /* 0x0C0474 add.l */
        wr32(m, a4 + 0x00C6u, rd32(m, a4 + 0x00C6u) + d1); /* 0x0C0478 add.l */
        wr32(m, a4 + 0x0042u, 0u);                      /* 0x0C047C clr.l */
        wr16(m, a4 + 0x0048u, 0u);                      /* 0x0C0480 clr.w */
        wr16(m, a4 + 0x004Au, 0u);                      /* 0x0C0484 clr.w */
        /* FALLTHROUGH */

    gravity:                                            /* 0x0C0488 */
    case 1u:                                            /* -> 0x0C0488 */
        /* 0x0C0488 addi.l #$2000,$c6(a4) */
        wr32(m, a4 + 0x00C6u, rd32(m, a4 + 0x00C6u) + 0x00002000u);
        /* 0x0C0490 move.l $c2(a4),d0 ; 0x0C0494 add.l d0,$a0(a4) */
        d0 = rd32(m, a4 + 0x00C2u);
        wr32(m, a4 + 0x00A0u, rd32(m, a4 + 0x00A0u) + d0);
        /* 0x0C0498 move.l $c6(a4),d0 ; 0x0C049C add.l d0,$a4(a4) */
        d0 = rd32(m, a4 + 0x00C6u);
        wr32(m, a4 + 0x00A4u, rd32(m, a4 + 0x00A4u) + d0);
        break;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] = sp + 4u;                                  /* 0x0C04A0 rts */
    return 0;
}
