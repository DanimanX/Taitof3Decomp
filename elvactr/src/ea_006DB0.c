/* ROM 0x006DB0: clear the two 0x2000-byte tile/attribute planes at 0x614000
 * and 0x616000 plus their palette/lookup tables at 0x6244xx/0x6284xx and
 * 0x6246xx/0x6286xx, seeded with 0x0080, and zero four A5+ word flags.
 *
 *   006DB0  jsr $6C66.w ; jsr $6CA2.w      (already decompiled)
 *   006DB8  jsr $6CDE.w ; jsr $6D3A.w      (static helpers below)
 *   006DC0  rts
 *
 * Both helpers save D0-D2/A0-A1 with movem, so only memory changes. */
#include "ea_auto.h"

/* 0x006CDE: clear plane 0 (0x614000 long-fill), its 0x62A400 word table,
 * 0x628400 (fill 0x80) / 0x624400 (fill 0) word tables, and four A5 words. */
static int Sub_6CDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t n;

    r->a[7] = sp - 20u;                            /* 0x006CDE movem.l d0-d2/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, a0);
    wr32(m, r->a[7] + 16u, a1);

    a0 = 0x00614000u;                              /* 0x006CE2 lea.l $614000.l,a0 */
    d0 = set_word(d0, 0x07FFu);                    /* 0x006CE8 move.w #$7ff,d0 */
    d1 = 0u;                                       /* 0x006CEC moveq #0,d1 */
    for (n = (d0 & 0xFFFFu) + 1u; n != 0u; --n) {  /* 0x006CEE/0x006CF0 dbra d0 */
        wr32(m, a0, d1);
        a0 += 4u;
    }
    d0 = set_word(d0, 0xFFFFu);                    /* dbra leaves -1 in the low word */

    a0 = 0x0062A400u;                              /* 0x006CF4 lea.l $62a400.l,a0 */
    d0 = set_word(d0, 0x00FFu);                    /* 0x006CFA move.w #$ff,d0 */
    for (n = (d0 & 0xFFFFu) + 1u; n != 0u; --n) {  /* 0x006CFE/0x006D00 dbra d0 */
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
    }
    d0 = set_word(d0, 0xFFFFu);

    a0 = 0x00628400u;                              /* 0x006D04 lea.l $628400.l,a0 */
    a1 = 0x00624400u;                              /* 0x006D0A lea.l $624400.l,a1 */
    d0 = set_word(d0, 0x00FFu);                    /* 0x006D10 move.w #$ff,d0 */
    d1 = set_word(d1, 0x0080u);                    /* 0x006D14 move.w #$80,d1 */
    d2 = set_word(d2, 0x0000u);                    /* 0x006D18 move.w #$0,d2 */
    for (n = (d0 & 0xFFFFu) + 1u; n != 0u; --n) {  /* 0x006D1C..0x006D20 dbra d0 */
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
        wr16(m, a1, (uint16_t)d2);
        a1 += 2u;
    }
    d0 = set_word(d0, 0xFFFFu);

    wr16(m, a5 - 0x7F02u, (uint16_t)d2);           /* 0x006D24 move.w d2,-$7f02(a5) */
    wr16(m, a5 - 0x7EFEu, (uint16_t)d2);           /* 0x006D28 move.w d2,-$7efe(a5) */
    wr16(m, a5 - 0x7EDAu, (uint16_t)d2);           /* 0x006D2C move.w d2,-$7eda(a5) */
    wr16(m, a5 - 0x7ED6u, (uint16_t)d2);           /* 0x006D30 move.w d2,-$7ed6(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x006D34 movem.l (a7)+,d0-d2/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                             /* 0x006D38 rts pops the return address */
    return 0;
}

/* 0x006D3A: same clear for plane 1 (0x616000 long-fill, 0x62A600 word table,
 * 0x628600 fill 0x80 / 0x624600 fill 0) and the four A5 words at -$7efa.. */
static int Sub_6D3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t n;

    r->a[7] = sp - 20u;                            /* 0x006D3A movem.l d0-d2/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, a0);
    wr32(m, r->a[7] + 16u, a1);

    a0 = 0x00616000u;                              /* 0x006D3E lea.l $616000.l,a0 */
    d0 = set_word(d0, 0x07FFu);                    /* 0x006D44 move.w #$7ff,d0 */
    d1 = 0u;                                       /* 0x006D48 moveq #0,d1 */
    for (n = (d0 & 0xFFFFu) + 1u; n != 0u; --n) {  /* 0x006D4A/0x006D4C dbra d0 */
        wr32(m, a0, d1);
        a0 += 4u;
    }
    d0 = set_word(d0, 0xFFFFu);

    a0 = 0x0062A600u;                              /* 0x006D50 lea.l $62a600.l,a0 */
    d0 = set_word(d0, 0x00FFu);                    /* 0x006D56 move.w #$ff,d0 */
    for (n = (d0 & 0xFFFFu) + 1u; n != 0u; --n) {  /* 0x006D5A/0x006D5C dbra d0 */
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
    }
    d0 = set_word(d0, 0xFFFFu);

    a0 = 0x00628600u;                              /* 0x006D60 lea.l $628600.l,a0 */
    a1 = 0x00624600u;                              /* 0x006D66 lea.l $624600.l,a1 */
    d0 = set_word(d0, 0x00FFu);                    /* 0x006D6C move.w #$ff,d0 */
    d1 = set_word(d1, 0x0080u);                    /* 0x006D70 move.w #$80,d1 */
    d2 = set_word(d2, 0x0000u);                    /* 0x006D74 move.w #$0,d2 */
    for (n = (d0 & 0xFFFFu) + 1u; n != 0u; --n) {  /* 0x006D78..0x006D7C dbra d0 */
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
        wr16(m, a1, (uint16_t)d2);
        a1 += 2u;
    }
    d0 = set_word(d0, 0xFFFFu);

    wr16(m, a5 - 0x7EFAu, (uint16_t)d2);           /* 0x006D80 move.w d2,-$7efa(a5) */
    wr16(m, a5 - 0x7EF6u, (uint16_t)d2);           /* 0x006D84 move.w d2,-$7ef6(a5) */
    wr16(m, a5 - 0x7ED2u, (uint16_t)d2);           /* 0x006D88 move.w d2,-$7ed2(a5) */
    wr16(m, a5 - 0x7ECEu, (uint16_t)d2);           /* 0x006D8C move.w d2,-$7ece(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x006D90 movem.l (a7)+,d0-d2/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                             /* 0x006D94 rts pops the return address */
    return 0;
}

int Ea_006DB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, 0x006DB4u);                    /* 0x006DB0 jsr $6c66.w */
    Ea_006C66(m, r);

    push_long(m, r, 0x006DB8u);                    /* 0x006DB4 jsr $6ca2.w */
    Ea_006CA2(m, r);

    push_long(m, r, 0x006DBCu);                    /* 0x006DB8 jsr $6cde.w */
    Sub_6CDE(m, r);

    push_long(m, r, 0x006DC0u);                    /* 0x006DBC jsr $6d3a.w */
    Sub_6D3A(m, r);

    r->a[7] = sp + 4u;                             /* 0x006DC0 rts pops the return address */
    return 0;
}
