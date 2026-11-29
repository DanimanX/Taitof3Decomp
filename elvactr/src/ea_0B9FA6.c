/* ROM 0x0B9FA6: flag the object's sprite/anim descriptor ($4(A4) byte +0x12 = 1)
 * and then fall into the shared object-update body at 0x003AAC, which refreshes
 * the object's screen box ($98/$9A/$9E/$9C), builds an 18-byte display record on
 * the per-slot downward stack (table 0x409D00 indexed by $4E(A4)&7) and finally
 * calls the sprite-coordinate builder at 0x004856 before re-arming the object's
 * run callback (A4) = 0x3A7A.
 *
 *   0B9FA6  move.l $4(a4),d0 ; beq.b 0B9FB4
 *   0B9FAC  movea.l d0,a0 ; move.b #$1,$12(a0)
 *   0B9FB4  jmp $3aac.l                      <- tail call, not a jsr
 *
 * The tail's own exits are rts sites (0x003A98 rts; 0x003B98 rts), so A7 ends at
 * entry SP+4 as usual.  A0/A1/A2, D0-D3 and Work RAM change; A3-A6, D4-D7 are
 * left exactly as they came in. */
#include "ea_auto.h"

/* ROM 0x004856: rewrite the sprite coordinate block at A0 = $4(A4) from the
 * object's position/size fields and mark it for display ($13(A0) = 1), also
 * caching $86/$88(A4) and $8A(A4) into $A8/$AA(A4).  Uses D0/D1 and A0 only;
 * a null $4(A4) returns untouched.
 *
 *   004856  move.l $4(a4),d0 ; beq.w 0048f4(rts) ; movea.l d0,a0
 *   004860  tst.w $ac(a4) ; bne 004876
 *   004866  move.w $86(a4),$a8(a4) ; d0 = $70(a4) ; d1 = $7a(a4) ; bra 004884
 *   004876  move.w $88(a4),$a8(a4) ; d0 = $72(a4) ; d1 = $7c(a4)
 *   004884  (a0) = d0 ; d0 += $76(a4) ; $2(a0) = d0 ; d0 = $74(a4) ; $4(a0) = d0
 *   004896  d0 += $78(a4) ; $6(a0) = d0 ; $8(a0) = d1 ; d1 += $80(a4) ; $a(a0) = d1
 *   0048AA  d0 = $7e(a4) ; $c(a0) = d0 ; d0 += $82(a4) ; $e(a0) = d0
 *   0048BA  move.w $8a(a4),$aa(a4)
 *   0048C0  d0 = $46(a4)+$52(a4) ; d1 = $4a(a4)+$54(a4)  (word ops)
 *   0048D0  add.w d0,(a0)+0,+2,+8,+a ; add.w d1,(a0)+4,+6,+c,+e
 *   0048EE  move.b #1,$13(a0) ; rts */
static void ea_0B9FA6_sprite_4856(const f3mem_t *m, uint32_t a4,
                                  uint32_t *pd0, uint32_t *pd1, uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1, a0 = *pa0;
    uint16_t w;

    d0 = rd32(m, a4 + 4u);                              /* 0x004856 */
    if (d0 == 0u)
        return;                                        /* 0x00485A beq 0x0048F4 */
    a0 = d0;                                           /* 0x00485E */

    if (rd16(m, a4 + 0x00ACu) == 0u) {                  /* 0x004860 tst.w $ac(a4) */
        wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x0086u));  /* 0x004866 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0070u);
        d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x007Au);
    } else {
        wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x0088u));  /* 0x004876 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0072u);
        d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x007Cu);
    }

    wr16(m, a0 + 0u, (uint16_t)d0);                    /* 0x004884 move.w d0,(a0) */
    w = (uint16_t)((d0 & 0xFFFFu) + rd16(m, a4 + 0x0076u));
    d0 = (d0 & 0xFFFF0000u) | w;                       /* 0x004886 */
    wr16(m, a0 + 2u, w);                               /* 0x00488A */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0074u);   /* 0x00488E */
    wr16(m, a0 + 4u, (uint16_t)d0);                    /* 0x004892 */
    w = (uint16_t)((d0 & 0xFFFFu) + rd16(m, a4 + 0x0078u));
    d0 = (d0 & 0xFFFF0000u) | w;                       /* 0x004896 */
    wr16(m, a0 + 6u, w);                               /* 0x00489A */
    wr16(m, a0 + 8u, (uint16_t)d1);                    /* 0x00489E */
    w = (uint16_t)((d1 & 0xFFFFu) + rd16(m, a4 + 0x0080u));
    d1 = (d1 & 0xFFFF0000u) | w;                       /* 0x0048A2 */
    wr16(m, a0 + 0x0Au, w);                            /* 0x0048A6 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x007Eu);   /* 0x0048AA */
    wr16(m, a0 + 0x0Cu, (uint16_t)d0);                 /* 0x0048AE */
    w = (uint16_t)((d0 & 0xFFFFu) + rd16(m, a4 + 0x0082u));
    d0 = (d0 & 0xFFFF0000u) | w;                       /* 0x0048B2 */
    wr16(m, a0 + 0x0Eu, w);                            /* 0x0048B6 */

    wr16(m, a4 + 0x00AAu, rd16(m, a4 + 0x008Au));      /* 0x0048BA */

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0046u);   /* 0x0048C0 */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x004Au);   /* 0x0048C4 */
    w = (uint16_t)((d0 & 0xFFFFu) + rd16(m, a4 + 0x0052u));
    d0 = (d0 & 0xFFFF0000u) | w;                       /* 0x0048C8 */
    w = (uint16_t)((d1 & 0xFFFFu) + rd16(m, a4 + 0x0054u));
    d1 = (d1 & 0xFFFF0000u) | w;                       /* 0x0048CC */

    wr16(m, a0 + 0u, (uint16_t)(rd16(m, a0 + 0u) + (d0 & 0xFFFFu))); /* 0x0048D0 */
    wr16(m, a0 + 2u, (uint16_t)(rd16(m, a0 + 2u) + (d0 & 0xFFFFu))); /* 0x0048D2 */
    wr16(m, a0 + 4u, (uint16_t)(rd16(m, a0 + 4u) + (d1 & 0xFFFFu))); /* 0x0048D6 */
    wr16(m, a0 + 6u, (uint16_t)(rd16(m, a0 + 6u) + (d1 & 0xFFFFu))); /* 0x0048DA */
    wr16(m, a0 + 8u, (uint16_t)(rd16(m, a0 + 8u) + (d0 & 0xFFFFu))); /* 0x0048DE */
    wr16(m, a0 + 0x0Au, (uint16_t)(rd16(m, a0 + 0x0Au) + (d0 & 0xFFFFu))); /* 0x0048E2 */
    wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) + (d1 & 0xFFFFu))); /* 0x0048E6 */
    wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) + (d1 & 0xFFFFu))); /* 0x0048EA */
    wr8(m, a0 + 0x13u, 1u);                            /* 0x0048EE */

    *pd0 = d0;
    *pd1 = d1;
    *pa0 = a0;
}

int Ea_0B9FA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];              /* object block */
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint16_t w;
    int16_t lo, hi, v;

    /* 0x0B9FA6: d0 = $4(a4) -- pointer to the object's sprite/anim descriptor */
    d0 = rd32(m, a4 + 4u);
    if (d0 == 0u)
        goto l_tail;                                       /* 0x0B9FAA beq 0x0B9FB4 */
    a0 = d0;                                               /* 0x0B9FAC */
    wr8(m, a0 + 0x12u, 1u);                                /* 0x0B9FAE */

    /* 0x0B9FB4: jmp 0x003AAC -- shared object-update body */
l_tail:
    wr16(m, a4 + 0x00AEu, 0u);                             /* 0x003AAC clr.w $ae(a4) */
    if (rd16(m, a4 + 0x00B2u) != 0u)
        goto l_rearm;                                      /* 0x003AB0..0x003AB4 */

    /* 0x003AB8: pick $70 or $72(A4) depending on the $ac(A4) mode */
    if (rd16(m, a4 + 0x00ACu) == 0u)
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0070u);   /* 0x003ABE */
    else
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0072u);   /* 0x003AC4 */

    wr16(m, a4 + 0x0098u, (uint16_t)d0);                   /* 0x003AC8 */
    w = (uint16_t)((d0 & 0xFFFFu) + rd16(m, a4 + 0x0076u));
    d0 = (d0 & 0xFFFF0000u) | w;                           /* 0x003ACC */
    wr16(m, a4 + 0x009Au, w);                              /* 0x003AD0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0074u);       /* 0x003AD4 */
    wr16(m, a4 + 0x009Eu, (uint16_t)d0);                   /* 0x003AD8 */
    w = (uint16_t)((d0 & 0xFFFFu) - rd16(m, a4 + 0x0078u));
    d0 = (d0 & 0xFFFF0000u) | w;                           /* 0x003ADC */
    wr16(m, a4 + 0x009Cu, w);                              /* 0x003AE0 */

    /* 0x003AE4: world-space centre = $46/$4A + $52/$54 - camera $1BC4/$1BC6(A5) */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0046u);
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x004Au);
    w = (uint16_t)((d0 & 0xFFFFu) + rd16(m, a4 + 0x0052u));
    d0 = (d0 & 0xFFFF0000u) | w;                           /* 0x003AEC */
    w = (uint16_t)((d1 & 0xFFFFu) + rd16(m, a4 + 0x0054u));
    d1 = (d1 & 0xFFFF0000u) | w;                           /* 0x003AF0 */
    w = (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x1BC4u));
    d0 = (d0 & 0xFFFF0000u) | w;                           /* 0x003AF4 */
    w = (uint16_t)((d1 & 0xFFFFu) - rd16(m, a5 + 0x1BC6u));
    d1 = (d1 & 0xFFFF0000u) | w;                           /* 0x003AF8 */

    /* 0x003AFC: half-size from the pair at $8(A4): (w+1)<<4, (h+1)<<4 */
    a1 = rd32(m, a4 + 8u);                                 /* 0x003AFC */
    d3 = (d3 & 0xFFFF0000u) | rd16(m, a1 + 0u);            /* 0x003B00 */
    d2 = (d2 & 0xFFFF0000u) | rd16(m, a1 + 2u);            /* 0x003B02 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) + 1u); /* 0x003B06 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((d3 & 0xFFFFu) + 1u); /* 0x003B08 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) << 4); /* 0x003B0A lsl.w #4,d2 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((d3 & 0xFFFFu) << 4); /* 0x003B0C lsl.w #4,d3 */

    /* 0x003B0E: box $401F22..$401F28 = [ -d2, $140+d2 ] x [ -d3, $E8+d3 ] */
    wr32(m, a5 - 0x60DEu, 0x00000140u);                    /* 0x003B0E */
    wr32(m, a5 - 0x60DAu, 0x000000E8u);                    /* 0x003B16 */
    wr16(m, a5 - 0x60DEu, (uint16_t)(rd16(m, a5 - 0x60DEu) - (d2 & 0xFFFFu))); /* 0x003B1E */
    wr16(m, a5 - 0x60DAu, (uint16_t)(rd16(m, a5 - 0x60DAu) - (d3 & 0xFFFFu))); /* 0x003B22 */
    wr16(m, a5 - 0x60DCu, (uint16_t)(rd16(m, a5 - 0x60DCu) + (d2 & 0xFFFFu))); /* 0x003B26 */
    wr16(m, a5 - 0x60D8u, (uint16_t)(rd16(m, a5 - 0x60D8u) + (d3 & 0xFFFFu))); /* 0x003B2A */

    /* 0x003B2E: cmp2.w <box>,d0 / cmp2.w <box>,d1 ; bcs 0x003B8C */
    lo = (int16_t)rd16(m, a5 - 0x60DEu);
    hi = (int16_t)rd16(m, a5 - 0x60DCu);
    v  = (int16_t)d0;
    if (v < lo || v > hi)
        goto l_kill;
    lo = (int16_t)rd16(m, a5 - 0x60DAu);
    hi = (int16_t)rd16(m, a5 - 0x60D8u);
    v  = (int16_t)d1;
    if (v < lo || v > hi)
        goto l_kill;

    /* 0x003B42: shrink to the centre and bias by half the record height */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) + 1u); /* 0x003B42 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((d3 & 0xFFFFu) + 1u); /* 0x003B44 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) >> 1); /* 0x003B46 lsr.w #1,d2 */
    w = (uint16_t)((d0 & 0xFFFFu) - (d2 & 0xFFFFu));
    d0 = (d0 & 0xFFFF0000u) | w;                           /* 0x003B48 */
    w = (uint16_t)((d1 & 0xFFFFu) - (d3 & 0xFFFFu));
    d1 = (d1 & 0xFFFF0000u) | w;                           /* 0x003B4A */

    /* 0x003B4C: slot index = $4E(A4)&7 */
    d2 = (d2 & 0xFFFF0000u) | rd16(m, a4 + 0x004Eu);       /* 0x003B4C */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) & 7u); /* 0x003B50 andi.w #7,d2 */

    a2 = a5 + 0x1CF0u;                                     /* 0x003B54 lea $1cf0(a5) */
    a2 = a2 + (uint32_t)(uint16_t)((uint16_t)d2 * 2u);     /* 0x003B58 scale 2 */
    if (rd16(m, a2) == 0u)
        goto l_kill;                                       /* 0x003B5E beq 0x003B8C */
    wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));             /* 0x003B60 subq.w #1,(a2) */

    /* 0x003B62: a2 = slot pointer, d2 = its address (budget stack top) */
    a2 = a5 + 0x1D00u;                                     /* 0x003B62 lea $1d00(a5) */
    a2 = a2 + (uint32_t)(uint16_t)((uint16_t)d2 * 4u);     /* 0x003B66 scale 4 */
    d2 = a2;                                               /* 0x003B6A move.l a2,d2 */
    a2 = rd32(m, a2);                                      /* 0x003B6C movea.l (a2),a2 */

    /* 0x003B6E: 7 words + 1 long (18 bytes) pushed onto that stack */
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x00CEu));          /* 0x003B6E */
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x00ACu));          /* 0x003B72 */
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x0096u));          /* 0x003B76 */
    a2 -= 2u; wr16(m, a2, (uint16_t)d1);                   /* 0x003B7A */
    a2 -= 2u; wr16(m, a2, (uint16_t)d0);                   /* 0x003B7C */
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x00D0u));          /* 0x003B7E */
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x0084u));          /* 0x003B82 */
    a2 -= 4u; wr32(m, a2, a1);                             /* 0x003B86 move.l a1,-(a2) */

    wr32(m, d2, a2);                                       /* 0x003B88 move.l a2,(d2.l) */

l_kill:
    /* 0x003B8C: jsr $4856 -- refresh the sprite coordinates at $4(A4) */
    ea_0B9FA6_sprite_4856(m, a4, &d0, &d1, &a0);

l_rearm:
    /* 0x003B92 bra 0x003A72: lea (6,PC),a6 ; move.l a6,(a4) ; rts */
    wr32(m, a4, 0x00003A7Au);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] = sp + 4u;                                     /* the rts pops the caller's PC */
    return 0;
}
