/* ROM 0x16AC32: load the object's X/Y target words (A4+$4A / A4+$46) from the
 * A5-relative table at -$842(A5) with a Y bias of -8, then follow the object's
 * continuation chain through the literal trampolines 0x003A9A / 0x003AA0 /
 * 0x003AA6 into the per-frame body at 0x003AAC: compute the screen box, emit a
 * sprite record into the A5+0x1CF0 / A5+0x1D00 lists, refresh the four-point box
 * with 0x004856, re-arm the object at 0x003A7A and return.
 *
 *   16AC32  lea.l   -$842(a5),a0        ; table base 0x4077BE
 *   16AC36  moveq   #$f8,d0             ; Y bias -8
 *   16AC38  bra.b   $16ac40
 *   16AC3A  lea.l   $9a(a5),a0          ; alternate entry: 0x40809A, bias +8
 *   16AC3E  moveq   #8,d0
 *   16AC40  move.w  $be(a0),$4a(a4)     ; X target  <- table[0xBE]
 *   16AC46  subq.w  #8,$4a(a4)          ; X -= 8
 *   16AC4A  move.w  $ba(a0),$46(a4)     ; Y target  <- table[0xBA]
 *   16AC50  add.w   d0,$46(a4)          ; Y += bias
 *   16AC54  jmp     $3a9a.w
 *   003A9A  movea.l $10(a4),a0 ; jmp (a0)
 *   003AA0  movea.l $14(a4),a0 ; jmp (a0)
 *   003AA6  movea.l $18(a4),a0 ; jmp (a0)
 *   003AAC  ... frame body ...          ; the object init at 0x003A4A installs
 *                                         $10/$14/$18 = 0x3AA0/0x3AA6/0x3AAC
 *   003B8C  jsr     $4856.l             ; Ea_004856: refresh the A4+4 box
 *   003B92  bra.w   $3a72
 *   003A72  lea.l   $3a7a(pc),a6 ; move.l a6,(a4) ; rts
 *
 * The jmp chain is a tail call, so the rts at 0x003A78 returns to our caller:
 * a[7] = entry SP + 4 and no stack word is written except the jsr frame. */
#include "ea_auto.h"

/* CMP2.W <ea>,Dn: carry set when Dn is outside the signed bound pair at <ea>
 * (lower bound first, upper bound second). */
static int cmp2_w_outside(uint16_t v, uint16_t lower, uint16_t upper)
{
    int16_t s = (int16_t)v;
    return s < (int16_t)lower || s > (int16_t)upper;
}

int Ea_16AC32(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0, a1 = r->a[1], a2 = r->a[2], a6;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint16_t w;

    /* ---- 0x16AC32: seed the object's Y/X targets from the A5 table ---- */
    a0 = a5 - 0x842u;                              /* 0x16AC32 lea.l -$842(a5),a0 */
    d0 = 0xFFFFFFF8u;                              /* 0x16AC36 moveq #$f8,d0 */
    /* 0x16AC38 bra.b 0x16AC40 (skips the +8 variant at 0x16AC3A) */

    wr16(m, a4 + 0x004Au, rd16(m, a0 + 0x00BEu));  /* 0x16AC40 move.w $be(a0),$4a(a4) */
    wr16(m, a4 + 0x004Au,
         (uint16_t)(rd16(m, a4 + 0x004Au) - 8u));  /* 0x16AC46 subq.w #8,$4a(a4) */
    wr16(m, a4 + 0x0046u, rd16(m, a0 + 0x00BAu));  /* 0x16AC4A move.w $ba(a0),$46(a4) */
    wr16(m, a4 + 0x0046u,
         (uint16_t)(rd16(m, a4 + 0x0046u) + (uint16_t)d0)); /* 0x16AC50 add.w d0,$46(a4) */

    /* ---- 0x16AC54 jmp $3a9a.w: walk the object's continuation fields ---- */
    a0 = rd32(m, a4 + 0x0010u);                    /* 0x3A9A movea.l $10(a4),a0 */
    if (a0 == 0x3AA0u)                             /* 0x3AA0 movea.l $14(a4),a0 */
        a0 = rd32(m, a4 + 0x0014u);
    if (a0 == 0x3AA6u)                             /* 0x3AA6 movea.l $18(a4),a0 */
        a0 = rd32(m, a4 + 0x0018u);
    r->a[0] = a0;
    if (a0 != 0x3AACu) {                           /* only 0x3AAC is installed */
        r->a[7] = sp + 4u;                         /* path not translated */
        return -1;
    }

    /* ---- 0x3AAC: frame body ---- */
    wr16(m, a4 + 0x00AEu, 0u);                     /* 0x3AAC clr.w $ae(a4) */
    if (rd16(m, a4 + 0x00B2u) == 0u) {             /* 0x3AB0 tst.w $b2(a4) ; bne.w 0x3B92 */
        if (rd16(m, a4 + 0x00ACu) == 0u)           /* 0x3AB8 tst.w $ac(a4) ; bne.b 0x3AC4 */
            w = rd16(m, a4 + 0x0070u);             /* 0x3ABE move.w $70(a4),d0 */
        else
            w = rd16(m, a4 + 0x0072u);             /* 0x3AC4 move.w $72(a4),d0 */
        d0 = (d0 & 0xFFFF0000u) | w;
        wr16(m, a4 + 0x0098u, w);                  /* 0x3AC8 move.w d0,$98(a4) */
        w = (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0076u));
        d0 = (d0 & 0xFFFF0000u) | w;               /* 0x3ACC add.w $76(a4),d0 */
        wr16(m, a4 + 0x009Au, w);                  /* 0x3AD0 move.w d0,$9a(a4) */
        w = rd16(m, a4 + 0x0074u);
        d0 = (d0 & 0xFFFF0000u) | w;               /* 0x3AD4 move.w $74(a4),d0 */
        wr16(m, a4 + 0x009Eu, w);                  /* 0x3AD8 move.w d0,$9e(a4) */
        w = (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x0078u));
        d0 = (d0 & 0xFFFF0000u) | w;               /* 0x3ADC sub.w $78(a4),d0 */
        wr16(m, a4 + 0x009Cu, w);                  /* 0x3AE0 move.w d0,$9c(a4) */

        /* screen position: object target + per-object delta - camera */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0046u); /* 0x3AE4 */
        d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x004Au); /* 0x3AE8 */
        d0 = (d0 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0052u)); /* 0x3AEC */
        d1 = (d1 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0054u)); /* 0x3AF0 */
        d0 = (d0 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)); /* 0x3AF4 */
        d1 = (d1 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u)); /* 0x3AF8 */

        a1 = rd32(m, a4 + 0x0008u);                /* 0x3AFC movea.l $8(a4),a1 */
        d3 = (d3 & 0xFFFF0000u) | rd16(m, a1 + 0u); /* 0x3B00 move.w (a1),d3 */
        d2 = (d2 & 0xFFFF0000u) | rd16(m, a1 + 2u); /* 0x3B02 move.w $2(a1),d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 1u); /* 0x3B06 addq.w #1,d2 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 + 1u); /* 0x3B08 addq.w #1,d3 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 << 4); /* 0x3B0A lsl.w #4,d2 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 << 4); /* 0x3B0C lsl.w #4,d3 */

        wr32(m, a5 - 0x60DEu, 0x140u);             /* 0x3B0E move.l #$140,-$60de(a5) */
        wr32(m, a5 - 0x60DAu, 0x00E8u);            /* 0x3B16 move.l #$e8,-$60da(a5) */
        wr16(m, a5 - 0x60DEu,
             (uint16_t)(rd16(m, a5 - 0x60DEu) - (uint16_t)d2)); /* 0x3B1E sub.w d2 */
        wr16(m, a5 - 0x60DAu,
             (uint16_t)(rd16(m, a5 - 0x60DAu) - (uint16_t)d3)); /* 0x3B22 sub.w d3 */
        wr16(m, a5 - 0x60DCu,
             (uint16_t)(rd16(m, a5 - 0x60DCu) + (uint16_t)d2)); /* 0x3B26 add.w d2 */
        wr16(m, a5 - 0x60D8u,
             (uint16_t)(rd16(m, a5 - 0x60D8u) + (uint16_t)d3)); /* 0x3B2A add.w d3 */

        /* 0x3B2E cmp2.w -$60de(a5),d0 ; 0x3B34 bcs.w 0x3B8C
         * 0x3B38 cmp2.w -$60da(a5),d1 ; 0x3B3E bcs.w 0x3B8C */
        if (!cmp2_w_outside((uint16_t)d0, rd16(m, a5 - 0x60DEu), rd16(m, a5 - 0x60DCu)) &&
            !cmp2_w_outside((uint16_t)d1, rd16(m, a5 - 0x60DAu), rd16(m, a5 - 0x60D8u))) {
            uint16_t s2 = (uint16_t)((uint16_t)d2 + 1u);   /* 0x3B42 addq.w #1,d2 */
            uint16_t s3 = (uint16_t)((uint16_t)d3 + 1u);   /* 0x3B44 addq.w #1,d3 */
            s2 = (uint16_t)(s2 >> 1);                      /* 0x3B46 lsr.w #1,d2 */
            d2 = (d2 & 0xFFFF0000u) | s2;
            d3 = (d3 & 0xFFFF0000u) | s3;
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - s2); /* 0x3B48 */
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - s3); /* 0x3B4A */

            s2 = (uint16_t)(rd16(m, a4 + 0x004Eu) & 7u);   /* 0x3B4C move.w $4e(a4),d2 */
            d2 = (d2 & 0xFFFF0000u) | s2;                  /* 0x3B50 andi.w #7,d2 */
            a2 = a5 + 0x1CF0u;                             /* 0x3B54 lea.l $1cf0(a5),a2 */
            a2 = a2 + (uint32_t)((int32_t)(int16_t)s2 * 2); /* 0x3B58 lea.l (a2,d2.w*2),a2 */
            if (rd16(m, a2) != 0u) {                       /* 0x3B5C tst.w (a2) */
                wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u)); /* 0x3B60 subq.w #1,(a2) */
                a2 = a5 + 0x1D00u;                         /* 0x3B62 lea.l $1d00(a5),a2 */
                a2 = a2 + (uint32_t)((int32_t)(int16_t)s2 * 4); /* 0x3B66 lea.l (a2,d2.w*4),a2 */
                d2 = a2;                                   /* 0x3B6A move.l a2,d2 */
                a2 = rd32(m, a2);                          /* 0x3B6C movea.l (a2),a2 */

                a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x00CEu)); /* 0x3B6E move.w $ce(a4),-(a2) */
                a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x00ACu)); /* 0x3B72 move.w $ac(a4),-(a2) */
                a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x0096u)); /* 0x3B76 move.w $96(a4),-(a2) */
                a2 -= 2u; wr16(m, a2, (uint16_t)d1);          /* 0x3B7A move.w d1,-(a2) */
                a2 -= 2u; wr16(m, a2, (uint16_t)d0);          /* 0x3B7C move.w d0,-(a2) */
                a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x00D0u)); /* 0x3B7E move.w $d0(a4),-(a2) */
                a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x0084u)); /* 0x3B82 move.w $84(a4),-(a2) */
                a2 -= 4u; wr32(m, a2, a1);                    /* 0x3B86 move.l a1,-(a2) */
                wr32(m, d2, a2);                              /* 0x3B88 move.l a2,(d2.l) */
            }
        }
    }

    /* 0x3B8C jsr $4856.l: refresh the four-point box at A4+4 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[1] = a1;
    r->a[2] = a2;
    push_long(m, r, 0x3B92u);
    Ea_004856(m, r);

    /* 0x3B92 bra.w 0x3A72: re-arm the object at its 0x3A7A tick */
    a6 = 0x3A7Au;                                  /* 0x3A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, a6);                     /* 0x3A76 move.l a6,(a4) */
    r->a[6] = a6;
    r->a[7] = sp + 4u;                             /* 0x3A78 rts pops our PC */
    return 0;
}
