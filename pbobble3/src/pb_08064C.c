/* ROM 0x08064C: initialize gameplay display/sprites/layers across five frame yields (trap #5). */
#include "pb_auto.h"

/* ROM 0x00593C: initialize all five graphics/layer subsystems. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if ((rc = Pb_00580C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if ((rc = Pb_00585C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if ((rc = Pb_005886(m, r)) < 0) return rc;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if ((rc = Pb_0058B0(m, r)) < 0) return rc;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if ((rc = Pb_0058DA(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

/* ROM 0x08C84A: clear bit 6 of A5+0x2EDC and reset sprite/display entries 0 and 1 (0xE7, 0). */
static int sub_08C84A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0;
    uint16_t d0, d1;
    uint8_t b;
    int rc;

    r->a[7] = save_sp;                              /* 0x08C84A movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    a0 = a5 + 0x2EDCu;                              /* 0x08C84E lea.l $2edc(a5), a0 */
    push_word(m, r, 0x0006u);                       /* 0x08C852 move.w #$6, -(a7) */
    d0 = rd16(m, r->a[7]);                          /* 0x08C856 move.w (a7)+, d0 */
    r->a[7] += 2u;
    d1 = (uint16_t)(d0 >> 3);                       /* 0x08C858..0x08C85A move.w d0, d1 ; lsr.w #$3, d1 */
    a0 += (uint32_t)(int32_t)(int16_t)d1;           /* 0x08C85C adda.w d1, a0 */
    d0 &= 7u;                                       /* 0x08C85E andi.w #$7, d0 */
    b = rd8(m, a0);                                 /* 0x08C862 bclr.b d0, (a0) */
    wr8(m, a0, (uint8_t)(b & ~(1u << d0)));

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C864 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp;

    push_word(m, r, 0x00E7u);                       /* 0x08C868 move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08C86C move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08C870 move.w #$0, -(a7) */
    push_long(m, r, 0x0008C87Au);                   /* 0x08C874 jsr $8bdb8.l */
    if ((rc = Pb_08BDB8(m, r)) < 0) return rc;
    r->a[7] += 6u;                                  /* 0x08C87A lea.l $6(a7), a7 */

    push_word(m, r, 0x00E7u);                       /* 0x08C87E move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08C882 move.w #$0, -(a7) */
    push_word(m, r, 0x0001u);                       /* 0x08C886 move.w #$1, -(a7) */
    push_long(m, r, 0x0008C890u);                   /* 0x08C88A jsr $8bdb8.l */
    if ((rc = Pb_08BDB8(m, r)) < 0) return rc;
    r->a[7] += 6u;                                  /* 0x08C890 lea.l $6(a7), a7 */

    r->a[7] += 4u;                                  /* 0x08C894 rts */
    return 0;
}

/* ROM 0x08BCB4: clear and reset channels 0..3 via 0x08BD66 and 0x08BDB8. */
static int sub_08BCB4(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret1[4] = { 0x0008BCC6u, 0x0008BCDCu, 0x0008BCF2u, 0x0008BD08u };
    static const uint32_t ret2[4] = { 0x0008BD1Eu, 0x0008BD34u, 0x0008BD4Au, 0x0008BD60u };
    uint16_t i;
    int rc;

    for (i = 0u; i < 4u; i++) {
        push_word(m, r, 0x00E7u);                   /* 0x08BCB4..0x08BCFA move.w #$e7, -(a7) */
        push_word(m, r, 0x0000u);                   /* move.w #$0, -(a7) */
        push_word(m, r, i);                         /* move.w #i, -(a7) */
        push_long(m, r, ret1[i]);                   /* jsr $8bd66.l */
        if ((rc = Pb_08BD66(m, r)) < 0) return rc;
        r->a[7] += 6u;                              /* lea.l $6(a7), a7 */
    }

    for (i = 0u; i < 4u; i++) {
        push_word(m, r, 0x00E7u);                   /* 0x08BD0C..0x08BD52 move.w #$e7, -(a7) */
        push_word(m, r, 0x0000u);                   /* move.w #$0, -(a7) */
        push_word(m, r, i);                         /* move.w #i, -(a7) */
        push_long(m, r, ret2[i]);                   /* jsr $8bdb8.l */
        if ((rc = Pb_08BDB8(m, r)) < 0) return rc;
        r->a[7] += 6u;                              /* lea.l $6(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x08BD64 rts */
    return 0;
}

int Pb_08064C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x0008064Cu: {
        uint32_t sp = r->a[7];                      /* 0x08064C trap #$5 -> 0x001108 */
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x0008064Eu);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    }
    case 0x0008064Eu:
        push_long(m, r, 0x00080654u);               /* 0x08064E jsr $593c.l */
        if ((rc = sub_00593C(m, r)) < 0) return rc;
        push_long(m, r, 0x0008065Au);               /* 0x080654 jsr $2ee4.l */
        if ((rc = Pb_002EE4(m, r)) < 0) return rc;
        r->pc = 0x0008065Au;                        /* 0x08065A trap #$5 */
        return 0;
    case 0x0008065Cu:
        push_word(m, r, 0x0001u);                   /* 0x08065C move.w #$1, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x080660 move.w #$0, -(a7) */
        push_long(m, r, 0x000031FAu);               /* 0x080664 move.l #$31fa, -(a7) */
        push_long(m, r, 0x00080670u);               /* 0x08066A jsr $2e0e.l */
        if ((rc = Pb_002E0E(m, r)) < 0) return rc;
        r->a[7] += 8u;                              /* 0x080670 lea.l $8(a7), a7 */
        r->pc = 0x00080674u;                        /* 0x080674 trap #$5 */
        return 0;
    case 0x00080676u:
        push_long(m, r, 0x0008067Cu);               /* 0x080676 jsr $8c622.l */
        if ((rc = Pb_08C622(m, r)) < 0) return rc;
        push_long(m, r, 0x00080682u);               /* 0x08067C jsr $8c84a.l */
        if ((rc = sub_08C84A(m, r)) < 0) return rc;
        push_long(m, r, 0x00080688u);               /* 0x080682 jsr $8c896.l */
        if ((rc = Pb_08C896(m, r)) < 0) return rc;
        r->pc = 0x00080688u;                        /* 0x080688 trap #$5 */
        return 0;
    case 0x0008068Au:
        push_long(m, r, 0x00080690u);               /* 0x08068A jsr $8bcb4.l */
        if ((rc = sub_08BCB4(m, r)) < 0) return rc;
        r->pc = 0x00080690u;                        /* 0x080690 trap #$5 */
        return 0;
    case 0x00080692u:
        /* 0x080692 rts (no capture reaches it yet, not counted) */
        r->pc = 0x00080692u;
        return 0;
    default:
        return -1;
    }
}
