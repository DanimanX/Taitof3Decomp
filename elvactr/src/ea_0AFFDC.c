/* ROM 0x0AFFDC: reset one object to its "in the lift" state - clear the speed
 * fields, rescan the ground under it through 0x4466, snap Y to the height that
 * 0x4466 found, then arm either the "crushed" script 0x0B0F46 (when the $5E
 * bit 11 flag is up) or the script from the 0x0B0034 table indexed by the
 * A5-0x60CA mode word:
 *
 *   0AFFDC  w[a4+0x4E] = 4 ; w[a4+0x54] = 2 ; w[a4+0x60] = 1
 *   0AFFEE  jsr 0x4466 ; w[a4+0x4A] = w[a4+0xBE] ; clr.w a4+0xB2
 *   0AFFFC  bftst $5e(a4){11:1} ; bne -> 0x0B0004
 *   0B0004  jsr 0x0B02E2 ; w[a4+0x4E] = 2 ; d0 = 0x0B0F46
 *   0B0016  else d0 = long[0x0B0034 + w[A5-0x60CA]*4]
 *   0B0022  w[a4+0x1C] = d0 ; a0 = a4+0x34 ; w[a4+0x20] = a0 ; clr.w a4+0x44 ; rts
 */
#include "ea_auto.h"

static void s_456e(const f3mem_t *m, f3regs_t *r);
static void s_4590(const f3mem_t *m, f3regs_t *r);

/* ROM 0x004466: probe the ground under the object, cache the four probe words
 * at +0xC0..+0xC6 and widen the AABB when the probe moved. */
static void s_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;

    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x46u) + 0u)); /* 0x004466/0x00446E */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x4Au) - 8u)); /* 0x00446A/0x004472 */

    push_long(m, r, 0x00447Cu);                 /* 0x004476 jsr $bd9f2.l */
    Ea_0BD9F2(m, r);

    wr16(m, a4 + 0xBEu, (uint16_t)r->d[0]);     /* 0x00447C move.w d0,$be(a4) */
    wr16(m, a4 + 0xC0u, rd16(m, r->a[0] + 0u)); /* 0x004480 */
    wr16(m, a4 + 0xC2u, rd16(m, r->a[0] + 2u)); /* 0x004484 */
    wr16(m, a4 + 0xC4u, rd16(m, r->a[0] + 4u)); /* 0x00448A */
    wr16(m, a4 + 0xC6u, rd16(m, r->a[0] + 6u)); /* 0x004490 */

    d0 = set_word(r->d[0], (uint16_t)r->d[0]);
    r->d[0] = d0;
    /* 0x004496 cmp.w $4a(a4),d0 ; 0x00449A beq ; 0x00449C blt */
    if ((int16_t)d0 != (int16_t)(uint16_t)rd16(m, a4 + 0x4Au)) {
        if ((int16_t)d0 > (int16_t)(uint16_t)rd16(m, a4 + 0x4Au)) {
            d1 = rd32(m, a4 + 0x4Au);           /* 0x00449E addi.l #$18000,$4a(a4) */
            wr32(m, a4 + 0x4Au, d1 + 0x18000u);
        } else {
            d1 = rd32(m, a4 + 0x4Au);           /* 0x0044A8 subi.l #$10000,$4a(a4) */
            wr32(m, a4 + 0x4Au, d1 - 0x10000u);
        }
    }

    push_long(m, r, d0);                        /* 0x0044B0 movem.l d0,-(a7) */
    push_long(m, r, 0x0044B8u);                 /* 0x0044B4 bsr.w $456e */
    s_456e(m, r);
    /* 0x0044B8 cmp.w $c0(a4),d0 ; 0x0044BC ble.b $44c2 */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)(uint16_t)rd16(m, a4 + 0xC0u))
        wr16(m, a4 + 0xC0u, (uint16_t)r->d[0]); /* 0x0044BE */

    push_long(m, r, 0x0044C2u);                 /* 0x0044C2 bsr.w $4590 */
    s_4590(m, r);
    /* 0x0044C6 cmp.w $c2(a4),d0 ; 0x0044CA bge.b $44d0 */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)(uint16_t)rd16(m, a4 + 0xC2u))
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[0]); /* 0x0044CC */

    r->d[0] = rd32(m, r->a[7]);                 /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x0044D4 rts */
}

/* ROM 0x00456E: probe two points above the object (0x0BDB38) and return the
 * probe word in D0 and the probe record pointer in A0. */
static void s_456e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));  /* 0x00456E move.w $46(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));  /* 0x004572 move.w $4a(a4),d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[1]);    /* 0x004576 move.w d1,d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 0x28u)); /* 0x004578 subi.w #$28,d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 2u));    /* 0x00457C subq.w #$2,d2 */

    push_word(m, r, (uint16_t)r->d[2]);                /* 0x00457E move.w d2,-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);                /* 0x004580 move.w d1,-(a7) */
    push_word(m, r, (uint16_t)r->d[0]);                /* 0x004582 move.w d0,-(a7) */
    push_long(m, r, 0x00458Au);                       /* 0x004584 jsr $bdb38.l */
    Ea_0BDB38(m, r);

    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));    /* 0x00458A move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                       /* 0x00458C movea.l (a7)+,a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                    /* 0x00458E rts */
}

/* ROM 0x004590: same probe pair through 0x0BDD0E (the other side). */
static void s_4590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));  /* 0x004590 move.w $46(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));  /* 0x004594 move.w $4a(a4),d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[1]);    /* 0x004598 move.w d1,d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 0x28u)); /* 0x00459A subi.w #$28,d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 2u));    /* 0x00459E subq.w #$2,d2 */

    push_word(m, r, (uint16_t)r->d[2]);                /* 0x0045A0 move.w d2,-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);                /* 0x0045A2 move.w d1,-(a7) */
    push_word(m, r, (uint16_t)r->d[0]);                /* 0x0045A4 move.w d0,-(a7) */
    push_long(m, r, 0x0045ACu);                       /* 0x0045A6 jsr $bdd0e.l */
    Ea_0BDD0E(m, r);

    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));    /* 0x0045AC move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                       /* 0x0045AE movea.l (a7)+,a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                    /* 0x0045B0 rts */
}

/* ROM 0x0AFFDC */
int Ea_0AFFDC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0;

    wr16(m, a4 + 0x4Eu, 4u);                    /* 0x0AFFDC move.w #$4,$4e(a4) */
    wr16(m, a4 + 0x54u, 2u);                    /* 0x0AFFE2 move.w #$2,$54(a4) */
    wr16(m, a4 + 0x60u, 1u);                    /* 0x0AFFE8 move.w #$1,$60(a4) */

    push_long(m, r, 0x0AFFF2u);                 /* 0x0AFFEE jsr $4466.w */
    s_4466(m, r);

    wr16(m, a4 + 0x4Au, rd16(m, a4 + 0xBEu));   /* 0x0AFFF2 move.w $be(a4),$4a(a4) */
    wr16(m, a4 + 0xB2u, 0u);                    /* 0x0AFFF8 clr.w $b2(a4) */

    /* 0x0AFFFC bftst $5e(a4){11:1} = bit 20 of the long = bit 4 of w[$5e] */
    if ((rd16(m, a4 + 0x5Eu) & 0x0010u) != 0u) {
        push_long(m, r, 0x0B0008u);             /* 0x0B0004 bsr.w $b02e2 */
        Ea_0B02E2(m, r);
        wr16(m, a4 + 0x4Eu, 2u);                /* 0x0B0008 move.w #$2,$4e(a4) */
        d0 = 0x000B0F46u;                       /* 0x0B000E move.l #$b0f46,d0 */
    } else {
        int16_t idx = (int16_t)rd16(m, a5 - 0x60CAu);   /* 0x0B0016 */
        d0 = rd32(m, 0x000B0034u + (uint32_t)((int32_t)idx * 4)); /* 0x0B001A */
    }

    wr32(m, a4 + 0x1Cu, d0);                    /* 0x0B0022 move.l d0,$1c(a4) */
    r->d[0] = d0;
    r->a[0] = a4 + 0x34u;                       /* 0x0B0026 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);               /* 0x0B002A move.l a0,$20(a4) */
    wr16(m, a4 + 0x44u, 0u);                    /* 0x0B002E clr.w $44(a4) */
    r->a[7] = sp + 4u;                          /* 0x0B0032 rts */
    return 0;
}
