/* ROM 0x0A686A: spawn one "bubble/effect" object from a parent slot (Ghidra
 * lists the entry 0x22 bytes early, on the data table at 0x0A6848 that precedes
 * this code). Allocate a 0x40-byte record from the 44-slot pool at A5-0x60B8
 * through 0x0174B2; with no free slot set bit 5 of the parent's +2 and return.
 * Otherwise stamp the sprite fields, copy the parent's position and animation
 * byte +0xE, dispatch the per-parent-type setup handler from the table at
 * 0x0A6956 (+0x77 selects it) and, for every parent type except 5, scale the
 * horizontal speed from the 0x0A8C68 velocity tables. Finish with the animation
 * step 0x0431AE. */
/* Fix (full-register check): A2 was never written. The dispatch loads the
 * handler table base at 0x0A6956 (0x0A68FA) and the velocity path moves A2 on
 * to 0x0A8C68 (0x0A6918) and ends with `lea $a6c94(pc),a2` (0x0A692A), so a
 * captured call must leave A2 = 0x000A6C94.
 * Fixed (stack check): add jsr ([a2]) return push (0x000A690C) and set r->d[1] = add (0x0A6930) before Bb_0431AE. */
#include "bb_auto.h"

/* 0x0A6956: per-type setup handlers (index = parent's +0x77). Translated:
 * index 0 (0x0A69A6) and index 5 (0x0A6AD4). */
/* 0x0A69A6 */
static void type0_setup(const f3mem_t *m, uint32_t a0, uint32_t a6)
{
    wr32(m, a6 + 0x38u, 0x000A7678u);                     /* 0x0A69A6 */
    wr8(m, a6 + 0x0Eu, rd8(m, a0 + 0x5Eu));               /* 0x0A69AE */
    wr8(m, a6 + 0x22u, 7u);                               /* 0x0A69B4 */
    wr32(m, a6 + 6u, rd32(m, a0 + 6u));                   /* 0x0A69BA */
    wr32(m, a6 + 0x0Au, rd32(m, a0 + 0x0Au));             /* 0x0A69C0 */
    wr16(m, a6 + 0x0Au, (uint16_t)(rd16(m, a6 + 0x0Au) - 2u)); /* 0x0A69C6 subq.w #2 */
    wr16(m, a6 + 0x18u, 0x8B8Fu);                         /* 0x0A69CA */
    /* 0x0A69D0 rts -- the caller leaves D0 to the velocity tables */
}

/* 0x0A6AD4 */
static void type5_setup(const f3mem_t *m, uint32_t a0, uint32_t a6)
{
    uint8_t d0;

    wr32(m, a6 + 0x38u, 0x000A76BCu);                     /* 0x0A6AD4 */
    wr8(m, a6 + 0x0Eu, rd8(m, a0 + 0x0Eu));               /* 0x0A6ADC */
    wr8(m, a6 + 0x22u, 7u);                               /* 0x0A6AE2 */
    wr32(m, a6 + 6u, rd32(m, a0 + 6u));                   /* 0x0A6AE8 */
    wr32(m, a6 + 0x0Au, rd32(m, a0 + 0x0Au));             /* 0x0A6AEE */
    wr16(m, a6 + 0x0Au, (uint16_t)(rd16(m, a6 + 0x0Au) - 2u)); /* 0x0A6AF4 subq.w #2 */
    wr16(m, a6 + 0x18u, 0x8D91u);                         /* 0x0A6AF8 */
    d0 = (uint8_t)(rd8(m, a0 + 3u) & 0x01u);              /* 0x0A6AFE-0x0A6B02 */
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | d0));     /* 0x0A6B06 or.b d0,$3(a6) */
    wr16(m, a6 + 0x16u, 6u);                              /* 0x0A6B0A */
    /* 0x0A6B10 move.l #$fffc0000,d0 ; rts -- caller stores D0 in +0x2C */
}

int Bb_0A686A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t a0, a6;
    uint16_t type;
    uint32_t d0;

    /* 0x0A686A movem.l d0-d1/a0/a6,-(a7): highest register first */
    push_long(m, r, r->a[6]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    a0 = rd32(m, r->a[7] + 0x22u);                        /* 0x0A686E movea.l $22(a7),a0 */
    r->a[0] = a0;
    push_long(m, r, a5 - 0x60B8u);                        /* 0x0A6872 pea -$60b8(a5) */
    push_word(m, r, 0x40u);                               /* 0x0A6876 move.w #$40,-(a7) */
    push_word(m, r, 0x2Bu);                               /* 0x0A687A move.w #$2b,-(a7) */
    push_long(m, r, 0u);                                  /* 0x0A687E move.l #0,-(a7) */
    push_long(m, r, 0x000A688Au);                         /* 0x0A6884 jsr 0x0174B2 */
    {
        /* 0x0174B2: first free record (bit 7 of byte 0 clear) of the pool */
        uint32_t csp = r->a[7];
        uint32_t rec = rd32(m, csp + 0x0Cu);
        uint16_t cnt = rd16(m, csp + 8u), stride = rd16(m, csp + 0x0Au);
        uint16_t idx = 0u;

        wr32(m, csp - 16u, r->d[0]);
        wr32(m, csp - 12u, r->d[1]);
        wr32(m, csp - 8u, r->d[2]);
        wr32(m, csp - 4u, r->a[0]);
        for (;;) {
            if (!(rd8(m, rec) & 0x80u)) {
                wr8(m, rec, 0u);
                wr8(m, rec + 1u, 0u);
                wr8(m, rec + 2u, 0u);
                wr8(m, rec + 3u, 0u);
                wr8(m, rec + 0x0Fu, 0u);
                wr32(m, csp + 4u, rec);
                wr16(m, csp + 8u, idx);
                break;
            }
            rec += (uint32_t)(int32_t)(int16_t)stride;
            idx += 1u;
            cnt = (uint16_t)(cnt - 1u);
            if (cnt == 0xFFFFu)
                break;
        }
        r->a[7] += 4u;
    }
    a6 = rd32(m, r->a[7]);                                /* 0x0A688A movea.l (a7),a6 */
    r->a[6] = a6;
    r->a[7] += 0x0Cu;                                     /* 0x0A688C lea $c(a7),a7 */
    if (a6 == 0u) {                                       /* 0x0A6890 cmpa.l #0,a6 ; bne */
        wr8(m, a0 + 2u, (uint8_t)(rd8(m, a0 + 2u) | 0x20u)); /* 0x0A6898 bset.b #5,$2(a0) */
        goto done;                                        /* 0x0A689E bra.w $a6950 */
    }

    wr8(m, a6, 0x8Cu);                                    /* 0x0A68A2 move.b #$8c,(a6) */
    wr8(m, a6 + 1u, 0u);                                  /* 0x0A68A6 */
    wr8(m, a6 + 2u, 0u);                                  /* 0x0A68AC */
    wr16(m, a6 + 4u, 0u);                                 /* 0x0A68B2 */
    wr16(m, a6 + 0x10u, 0u);                              /* 0x0A68B8 */
    wr16(m, a6 + 0x12u, 0u);                              /* 0x0A68BE */
    wr16(m, a6 + 0x16u, 0u);                              /* 0x0A68C4 */
    wr8(m, a6 + 0x0Eu, 0u);                               /* 0x0A68CA */
    wr8(m, a6 + 0x23u, 0u);                               /* 0x0A68D0 */
    wr8(m, a6 + 0x24u, 0u);                               /* 0x0A68D4 */
    wr8(m, a6 + 0x25u, 0u);                               /* 0x0A68D8 */
    wr32(m, a6 + 0x30u, a0);                              /* 0x0A68DC move.l a0,$30(a6) */
    wr32(m, a6 + 0x34u, rd32(m, r->a[7] + 0x1Eu));        /* 0x0A68E0 move.l $1e(a7),$34(a6) */
    wr8(m, a6 + 0x14u, rd8(m, r->a[7] + 0x15u));          /* 0x0A68E6 move.b $15(a7),$14(a6) */
    wr16(m, a6 + 0x3Eu, 0xFFFFu);                         /* 0x0A68EC */
    wr16(m, a6 + 0x3Cu, 0u);                              /* 0x0A68F2 */

    /* 0x0A68F6-0x0A6908: clr.l d1 ; clr.l d2 ; D2 = +0x77(a0) ;
     * lea 0x0A6956 ; lsl.w #2,d2 ; adda.w d2,a2 ; jsr ([a2]) */
    r->d[1] = 0u;                                         /* 0x0A68F6 clr.l d1 */
    type = (uint16_t)rd8(m, a0 + 0x77u);
    r->a[2] = 0x000A6956u + 4u * (uint32_t)type;          /* 0x0A68FA lea $a6956(pc),a2
                                                          * ; 0x0A6904 lsl.w #2,d2
                                                          * ; 0x0A6906 adda.w d2,a2 */
    push_long(m, r, 0x000A690Cu);                         /* 0x0A6908 jsr ([a2]) */
    if (type == 5u) {
        type5_setup(m, a0, a6);
        d0 = 0xFFFC0000u;                                 /* 0x0A6B10 move.l #$fffc0000,d0 */
    } else if (type == 0u) {
        type0_setup(m, a0, a6);
        d0 = r->d[0];
    } else {
        return -1;                                        /* other table entries not decompiled */
    }
    r->a[7] += 4u;                                        /* rts from ([a2]) */
    r->d[0] = d0;                                         /* the handler leaves D0 */

    /* 0x0A690C: clr.l d2 ; D2 = +0x77(a0) ; cmpi.b #5 ; beq $a6940 */
    r->d[2] = (uint32_t)type;
    if (type == 5u) {
        wr32(m, a6 + 0x2Cu, d0);                          /* 0x0A6940 move.l d0,$2c(a6) */
    } else {
        /* 0x0A6918-0x0A693E: velocity = table[type][+0x4C(a0)] + table[type] */
        uint32_t veh = rd32(m, 0x000A8C68u + 4u * (uint32_t)type);
        uint32_t add = rd32(m, 0x000A6C94u + 4u * (uint32_t)type);
        r->d[1] = add;                                    /* 0x0A6930 move.l (a2,d2.w*4),d1 */
        d0 = rd32(m, veh + 4u * (uint32_t)rd16(m, a0 + 0x4Cu)) + add;
        if ((rd8(m, a0 + 3u) & 0x01u) != 0u)              /* 0x0A6936 btst.b #0 ; beq */
            d0 = (uint32_t)(-(int32_t)d0);                /* 0x0A693E neg.l d0 */
        r->d[0] = d0;
        wr32(m, a6 + 0x2Cu, d0);                          /* 0x0A6940 */
        /* A2 ends on the add-table base: 0x0A692A lea $a6c94(pc),a2 */
        r->a[2] = 0x000A6C94u;
    }

    push_long(m, r, a6);                                  /* 0x0A6944 pea.l (a6) */
    push_long(m, r, 0x000A694Cu);                         /* 0x0A6946 jsr 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                        /* 0x0A694C adda.w #$4,a7 */

done:
    /* 0x0A6950 movem.l (a7)+,d0-d1/a0/a6 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[6] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                    /* 0x0A6954 rts */
    return 0;
}
