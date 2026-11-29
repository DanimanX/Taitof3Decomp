/* ROM 0x0CFFC0: object-task init: it steps Ea_001338, seeds the A4 block's
 * animation phase (word +0x10) and frame counter (word +0x0E), then falls
 * straight through into the sprite-frame handler at 0x0CFFD2, whose only rts
 * is at 0x0D003C.
 *
 *   0CFFC0  jsr      $1338.w                 ; timer/seed step -> D0
 *   0CFFC4  add.w    d0, d0
 *   0CFFC6  andi.w   #$1c0, d0
 *   0CFFCA  move.w   d0, $10(a4)
 *   0CFFCE  clr.w    $e(a4)                  ; frame counter = 0
 *   0CFFD2  move.w   $e(a4), d0
 *   0CFFD6  move.l   ([$3e0,PC],d0.w*4),d0   ; PC = 0x0CFFD8; anim table
 *   0CFFDC  nop
 *   0CFFDE  ble.s    $0D003E                 ; null entry -> other branch
 *   0CFFE0  movea.l  d0, a2
 *   0CFFE2  moveq    #$ff, d0 ; moveq #$ff, d1
 *   0CFFE6  sub.w    2(a2), d0 ; sub.w (a2), d1
 *   0CFFEC  lsl.w    #3, d0 ; lsl.w #3, d1
 *   0CFFF0  add.w    $a(a4), d0 ; add.w $c(a4), d1
 *   0CFFF8  sub.w    $1bc4(a5), d0 ; sub.w $1bc6(a5), d1
 *   0D0000  tst.w    $1cf0(a5)               ; free sprite-queue slots?
 *   0D0004  beq.s    $0D002C
 *   0D0006  movea.l  $1d00(a5), a0
 *   0D000A  ... 4 word pushes (0,0,$a,d1,d0,0,0) and the a2 pointer push
 *   0D0024  subq.w   #1, $1cf0(a5)
 *   0D0028  move.l   a0, $1d00(a5)
 *   0D002C  addq.w   #1, $e(a4)
 *   0D0030  clr.w    $18(a4)
 *   0D0034  move.l   #$0cffd2, $4(a4)        ; re-arm this frame handler
 *   0D003C  rts
 *
 * A null table entry takes the branch at 0x0D003E (default anim pointer into
 * +0x12) and continues into the separate routine at 0x0D0052, which is not
 * part of this entry: that path returns -1 (undecompiled). */
#include "ea_auto.h"

int Ea_0CFFC0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4, a5, a0, a2, d0, d1;
    uint16_t w;
    int32_t idx;

    /* 0x0CFFC0 jsr $1338.w */
    push_long(m, r, 0x0CFFC4u);
    Ea_001338(m, r);

    /* 0x0CFFC4 add.w d0,d0 ; 0x0CFFC6 andi.w #$1c0,d0 (high word kept) */
    d0 = r->d[0];
    w = (uint16_t)(((uint16_t)d0 + (uint16_t)d0) & 0x01C0u);
    d0 = (d0 & 0xFFFF0000u) | w;
    r->d[0] = d0;

    a4 = r->a[4];
    a5 = r->a[5];
    wr16(m, a4 + 0x10u, w);                        /* 0x0CFFCA */
    wr16(m, a4 + 0x0Eu, 0u);                       /* 0x0CFFCE clr.w */

    /* 0x0CFFD2 move.w $e(a4),d0 ; 0x0CFFD6 move.l ($3e0,PC,d0.w*4),d0 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0Eu);
    idx = (int16_t)(d0 & 0xFFFFu);                 /* .w index, sign-extended */
    a2 = rd32(m, (uint32_t)(0x0D03B8 + idx * 4));  /* PC 0x0CFFD8 + 0x3E0 */
    d0 = a2;
    r->d[0] = d0;

    if ((int32_t)a2 <= 0) {                        /* 0x0CFFDE ble.s $0D003E */
        /* 0x0D003E moveq #0,d0 ; 0x0D0040 move.b $1e(a4),d0 */
        d0 = (uint32_t)rd8(m, a4 + 0x1Eu);
        r->d[0] = d0;
        /* 0x0D0044 move.l ($4ee,PC,d0.w*4),$12(a4) ; PC = 0x0D0046 */
        idx = (int16_t)(d0 & 0xFFFFu);
        wr32(m, a4 + 0x12u, rd32(m, (uint32_t)(0x0D0534 + idx * 4)));
        /* 0x0D004C nop ; 0x0D004E clr.w $18(a4) */
        wr16(m, a4 + 0x18u, 0u);
        /* falls into 0x0D0052, a routine of its own: not decompiled here */
        return -1;
    }

    /* 0x0CFFE0 movea.l d0,a2 */
    r->a[2] = a2;

    /* 0x0CFFE2 moveq #$ff,d0 ; 0x0CFFE4 moveq #$ff,d1 */
    d0 = 0xFFFFFFFFu;
    d1 = 0xFFFFFFFFu;

    /* 0x0CFFE6 sub.w 2(a2),d0 ; 0x0CFFEA sub.w (a2),d1 */
    d0 = (d0 & 0xFFFF0000u)
       | (uint16_t)((uint16_t)d0 - rd16(m, a2 + 2u));
    d1 = (d1 & 0xFFFF0000u)
       | (uint16_t)((uint16_t)d1 - rd16(m, a2));

    /* 0x0CFFEC lsl.w #3,d0 ; 0x0CFFEE lsl.w #3,d1 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 3);
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 << 3);

    /* 0x0CFFF0 add.w $a(a4),d0 ; 0x0CFFF4 add.w $c(a4),d1 */
    d0 = (d0 & 0xFFFF0000u)
       | (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0Au));
    d1 = (d1 & 0xFFFF0000u)
       | (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0Cu));

    /* 0x0CFFF8 sub.w $1bc4(a5),d0 ; 0x0CFFFC sub.w $1bc6(a5),d1 */
    d0 = (d0 & 0xFFFF0000u)
       | (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u));
    d1 = (d1 & 0xFFFF0000u)
       | (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u));
    r->d[0] = d0;
    r->d[1] = d1;

    a0 = r->a[0];
    if (rd16(m, a5 + 0x1CF0u) != 0u) {             /* 0x0D0000 tst.w ; beq */
        a0 = rd32(m, a5 + 0x1D00u);                /* 0x0D0006 movea.l */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x0D000A move.w #0,-(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x0D000E */
        a0 -= 2u; wr16(m, a0, 0x000Au);            /* 0x0D0012 move.w #$a,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);       /* 0x0D0016 move.w d1,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d0);       /* 0x0D0018 move.w d0,-(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x0D001A */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x0D001E */
        a0 -= 4u; wr32(m, a0, a2);                 /* 0x0D0022 move.l a2,-(a0) */
        w = rd16(m, a5 + 0x1CF0u);                 /* 0x0D0024 subq.w #1 */
        wr16(m, a5 + 0x1CF0u, (uint16_t)(w - 1u));
        wr32(m, a5 + 0x1D00u, a0);                 /* 0x0D0028 move.l a0 */
    }
    r->a[0] = a0;

    /* 0x0D002C addq.w #1,$e(a4) */
    w = rd16(m, a4 + 0x0Eu);
    wr16(m, a4 + 0x0Eu, (uint16_t)(w + 1u));
    wr16(m, a4 + 0x18u, 0u);                       /* 0x0D0030 clr.w $18(a4) */
    wr32(m, a4 + 0x04u, 0x000CFFD2u);              /* 0x0D0034 move.l #$cffd2,$4(a4) */

    r->a[7] += 4u;                                 /* 0x0D003C rts */
    return 0;
}
