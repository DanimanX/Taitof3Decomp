/* ROM 0x14F988: run the 0x14F2E0 helper, then tail-jump into the object
 * state-handler body at 0x3AAC (clip the object's box to the screen, emit its
 * sprite command, draw it via 0x4856) and leave through the shared epilogue at
 * 0x3A72: move.l #0x3A7A,(A4) ; rts. */
#include "ea_auto.h"

/* ROM 0x4856: build the object's screen rect at the buffer in (4,A4) and draw
 * it.  Returns immediately (leaving D0 = *(4,A4)) when that pointer is null. */
static void ea_4856(const f3mem_t *m, uint32_t a4,
                    uint32_t *pd0, uint32_t *pd1, uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1, a0 = *pa0;

    d0 = rd32(m, a4 + 0x0004u);                    /* 0x4856 move.l 4(a4),d0 */
    if (d0 == 0u) {                                /* 0x485A beq -> 0x48F4 rts */
        *pd0 = d0;
        return;
    }
    a0 = d0;                                       /* 0x485E movea.l d0,a0 */

    if (rd16(m, a4 + 0x00ACu) != 0u) {             /* 0x4860 tst.w $ac(a4) */
        wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x0088u)); /* 0x4876 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0072u);
        d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x007Cu);
    } else {
        wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x0086u)); /* 0x4866 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0070u);
        d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x007Au);
    }

    wr16(m, a0 + 0x0000u, (uint16_t)d0);           /* 0x4884 move.w d0,(a0) */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0076u));
    wr16(m, a0 + 0x0002u, (uint16_t)d0);           /* 0x488A */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0074u); /* 0x488E */
    wr16(m, a0 + 0x0004u, (uint16_t)d0);           /* 0x4892 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0078u));
    wr16(m, a0 + 0x0006u, (uint16_t)d0);           /* 0x489A */
    wr16(m, a0 + 0x0008u, (uint16_t)d1);           /* 0x489E */
    d1 = (d1 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0080u));
    wr16(m, a0 + 0x000Au, (uint16_t)d1);           /* 0x48A6 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x007Eu); /* 0x48AA */
    wr16(m, a0 + 0x000Cu, (uint16_t)d0);           /* 0x48AE */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0082u));
    wr16(m, a0 + 0x000Eu, (uint16_t)d0);           /* 0x48B6 */
    wr16(m, a4 + 0x00AAu, rd16(m, a4 + 0x008Au));  /* 0x48BA */

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0046u); /* 0x48C0 */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x004Au);
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0052u));
    d1 = (d1 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0054u));

    wr16(m, a0 + 0x0000u, (uint16_t)(rd16(m, a0 + 0x0000u) + (uint16_t)d0));
    wr16(m, a0 + 0x0002u, (uint16_t)(rd16(m, a0 + 0x0002u) + (uint16_t)d0));
    wr16(m, a0 + 0x0004u, (uint16_t)(rd16(m, a0 + 0x0004u) + (uint16_t)d1));
    wr16(m, a0 + 0x0006u, (uint16_t)(rd16(m, a0 + 0x0006u) + (uint16_t)d1));
    wr16(m, a0 + 0x0008u, (uint16_t)(rd16(m, a0 + 0x0008u) + (uint16_t)d0));
    wr16(m, a0 + 0x000Au, (uint16_t)(rd16(m, a0 + 0x000Au) + (uint16_t)d0));
    wr16(m, a0 + 0x000Cu, (uint16_t)(rd16(m, a0 + 0x000Cu) + (uint16_t)d1));
    wr16(m, a0 + 0x000Eu, (uint16_t)(rd16(m, a0 + 0x000Eu) + (uint16_t)d1));
    wr8(m, a0 + 0x0013u, 1u);                      /* 0x48EE move.b #1,$13(a0) */
    /* 0x48F4 rts */
    *pd0 = d0;
    *pd1 = d1;
    *pa0 = a0;
}

int Ea_14F988(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0, a1, a2, a4, a5;
    uint32_t d0, d1, d2, d3;
    int32_t s;

    /* 0x14F988 bsr.w $14F2E0 */
    push_long(m, r, 0x14F98Cu);
    Ea_14F2E0(m, r);

    a4 = r->a[4];                                  /* 0x14F98C jmp $3AAC.l */
    a5 = r->a[5];
    a0 = r->a[0];
    a1 = r->a[1];
    a2 = r->a[2];
    d0 = r->d[0];
    d1 = r->d[1];
    d2 = r->d[2];
    d3 = r->d[3];

    wr16(m, a4 + 0x00AEu, 0u);                     /* 0x3AAC clr.w $ae(a4) */
    if (rd16(m, a4 + 0x00B2u) != 0u)               /* 0x3AB0 tst.w $b2(a4) */
        goto l_3B92;                               /* 0x3AB4 bne.w $3b92 */

    /* 0x3AB8..0x3AE0: copy the collision box into $98/$9a/$9e/$9c(a4) */
    if (rd16(m, a4 + 0x00ACu) != 0u)               /* 0x3AB8 tst.w $ac(a4) */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0072u); /* 0x3AC4 */
    else
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0070u); /* 0x3ABE */
    wr16(m, a4 + 0x0098u, (uint16_t)d0);           /* 0x3AC8 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0076u)); /* 0x3ACC */
    wr16(m, a4 + 0x009Au, (uint16_t)d0);           /* 0x3AD0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0074u); /* 0x3AD4 */
    wr16(m, a4 + 0x009Eu, (uint16_t)d0);           /* 0x3AD8 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x0078u)); /* 0x3ADC */
    wr16(m, a4 + 0x009Cu, (uint16_t)d0);           /* 0x3AE0 */

    /* 0x3AE4..0x3AF8: D0/D1 = object centre relative to A5+$1BC4/$1BC6 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0046u);
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x004Au);
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0052u)); /* 0x3AEC */
    d1 = (d1 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0054u)); /* 0x3AF0 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)); /* 0x3AF4 */
    d1 = (d1 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u)); /* 0x3AF8 */

    /* 0x3AFC..0x3B0C: D2/D3 = (sprite size + 1) << 4 */
    a1 = rd32(m, a4 + 0x0008u);                    /* 0x3AFC movea.l 8(a4),a1 */
    d3 = (d3 & 0xFFFF0000u) | rd16(m, a1 + 0x0000u); /* 0x3B00 */
    d2 = (d2 & 0xFFFF0000u) | rd16(m, a1 + 0x0002u); /* 0x3B02 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 1u);
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 + 1u);
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 << 4);
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 << 4);

    /* 0x3B0E..0x3B2A: bounds block at A5-0x60DE (0x401F22):
     *   [$22] = -D2, [$24] = 0x140+D2, [$26] = -D3, [$28] = 0xE8+D3 */
    wr32(m, a5 - 0x60DEu, 0x00000140u);
    wr32(m, a5 - 0x60DAu, 0x000000E8u);
    wr16(m, a5 - 0x60DEu, (uint16_t)(rd16(m, a5 - 0x60DEu) - (uint16_t)d2));
    wr16(m, a5 - 0x60DAu, (uint16_t)(rd16(m, a5 - 0x60DAu) - (uint16_t)d3));
    wr16(m, a5 - 0x60DCu, (uint16_t)(rd16(m, a5 - 0x60DCu) + (uint16_t)d2));
    wr16(m, a5 - 0x60D8u, (uint16_t)(rd16(m, a5 - 0x60D8u) + (uint16_t)d3));

    /* 0x3B2E cmp2.w -$60de(a5),d0 ; 0x3B34 bcs -> out of the X range */
    s = (int16_t)d0;
    if (s < (int32_t)(int16_t)rd16(m, a5 - 0x60DEu) ||
        s > (int32_t)(int16_t)rd16(m, a5 - 0x60DCu))
        goto l_3B8C;
    /* 0x3B38 cmp2.w -$60da(a5),d1 ; 0x3B3E bcs -> out of the Y range */
    s = (int16_t)d1;
    if (s < (int32_t)(int16_t)rd16(m, a5 - 0x60DAu) ||
        s > (int32_t)(int16_t)rd16(m, a5 - 0x60D8u))
        goto l_3B8C;

    /* 0x3B42..0x3B4A: shrink to the sprite anchor */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 1u);
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 + 1u);
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 >> 1);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - (uint16_t)d2);
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - (uint16_t)d3);

    /* 0x3B4C..0x3B5E: per-sprite-bank slot at A5+$1d00, index ($4e(a4) & 7) */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0x004Eu) & 7u);
    a2 = a5 + 0x1CF0u + (uint32_t)((int32_t)(int16_t)d2 * 2); /* 0x3B54 */
    if (rd16(m, a2) == 0u)                         /* 0x3B5C tst.w (a2) */
        goto l_3B8C;                               /* 0x3B5E beq $3b8c */
    wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));     /* 0x3B60 subq.w #1,(a2) */

    a2 = a5 + 0x1D00u + (uint32_t)((int32_t)(int16_t)d2 * 4); /* 0x3B62 */
    d2 = a2;                                       /* 0x3B6A move.l a2,d2 */
    a2 = rd32(m, a2);                              /* 0x3B6C movea.l (a2),a2 */

    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x00CEu));  /* 0x3B6E */
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x00ACu));  /* 0x3B72 */
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x0096u));  /* 0x3B76 */
    a2 -= 2u; wr16(m, a2, (uint16_t)d1);           /* 0x3B7A */
    a2 -= 2u; wr16(m, a2, (uint16_t)d0);           /* 0x3B7C */
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x00D0u));  /* 0x3B7E */
    a2 -= 2u; wr16(m, a2, rd16(m, a4 + 0x0084u));  /* 0x3B82 */
    a2 -= 4u; wr32(m, a2, a1);                     /* 0x3B86 move.l a1,-(a2) */
    wr32(m, d2, a2);                               /* 0x3B88 move.l a2,(d2.l) */

l_3B8C:
    ea_4856(m, a4, &d0, &d1, &a0);                 /* 0x3B8C jsr $4856 */

l_3B92:
    /* 0x3B92 bra.w $3a72 ; 0x3A72 lea $6(pc),a6 (0x3A7A) ;
     * 0x3A76 move.l a6,(a4) ; 0x3A78 rts */
    r->a[6] = 0x00003A7Au;
    wr32(m, a4 + 0x0000u, 0x00003A7Au);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] = sp + 4u;                             /* the rts pops the caller PC */
    return 0;
}
