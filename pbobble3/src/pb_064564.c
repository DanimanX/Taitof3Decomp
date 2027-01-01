/* ROM 0x064564: UNVERIFIED (unreferenced in unver_ok.tsv; calls data tables 0x0BDC16, 0x0BDD5C, 0x0BDF32, inj.py gives 0 pairs): probe A4 coords and clamp bounds at A4+0xBE..A4+0xC6. */
#include "pb_auto.h"

/* Helper 0x06466C (unverified, calls data table 0x0BDD5C). */
static int sub_06466C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w = rd16(m, a4 + 0x0046u);           /* 0x06466C move.w $46(a4), d0 */
    uint16_t d1w = rd16(m, a4 + 0x004Au);           /* 0x064670 move.w $4a(a4), d1 */
    uint16_t d2w = d1w;                             /* 0x064674 move.w d1, d2 */

    r->d[0] = set_word(r->d[0], d0w);
    d1w = (uint16_t)(d1w - 0x0028u);                /* 0x064676 subi.w #$28, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d2w = (uint16_t)(d2w - 2u);                     /* 0x06467A subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    push_word(m, r, d2w);                           /* 0x06467C move.w d2, -(a7) */
    push_word(m, r, d1w);                           /* 0x06467E move.w d1, -(a7) */
    push_word(m, r, d0w);                           /* 0x064680 move.w d0, -(a7) */
    push_long(m, r, 0x00064688u);                   /* 0x064682 jsr $bdd5c.l */
    r->pc = 0x000BDD5Cu;                            /* 0x0BDD5C holds data table (ffff 0001...) */
    return 0;

    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));  /* 0x064688 move.w (a7)+, d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                     /* 0x06468A movea.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x06468C rts */
    return 0;
}

/* Helper 0x06468E (unverified, calls data table 0x0BDF32). */
static int sub_06468E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w = rd16(m, a4 + 0x0046u);           /* 0x06468E move.w $46(a4), d0 */
    uint16_t d1w = rd16(m, a4 + 0x004Au);           /* 0x064692 move.w $4a(a4), d1 */
    uint16_t d2w = d1w;                             /* 0x064696 move.w d1, d2 */

    r->d[0] = set_word(r->d[0], d0w);
    d1w = (uint16_t)(d1w - 0x0028u);                /* 0x064698 subi.w #$28, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d2w = (uint16_t)(d2w - 2u);                     /* 0x06469C subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    push_word(m, r, d2w);                           /* 0x06469E move.w d2, -(a7) */
    push_word(m, r, d1w);                           /* 0x0646A0 move.w d1, -(a7) */
    push_word(m, r, d0w);                           /* 0x0646A2 move.w d0, -(a7) */
    push_long(m, r, 0x000646AAu);                   /* 0x0646A4 jsr $bdf32.l */
    r->pc = 0x000BDF32u;                            /* 0x0BDF32 holds data table (0010 0008...) */
    return 0;

    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));  /* 0x0646AA move.w (a7)+, d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                     /* 0x0646AC movea.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0646AE rts */
    return 0;
}

int Pb_064564(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t d0w, d1w, yw;
    int rc;

    d0w = rd16(m, a4 + 0x0046u);                    /* 0x064564 move.w $46(a4), d0 */
    d1w = rd16(m, a4 + 0x004Au);                    /* 0x064568 move.w $4a(a4), d1 */
    d0w = (uint16_t)(d0w + 0u);                     /* 0x06456C addi.w #$0, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d1w = (uint16_t)(d1w + 0xFFF8u);                /* 0x064570 addi.w #$fff8, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, 0x0006457Au);                   /* 0x064574 jsr $bdc16.l */
    r->pc = 0x000BDC16u;                            /* 0x0BDC16 holds data table (0014 0014...) */
    return 0;

    d0w = (uint16_t)r->d[0];
    a0 = r->a[0];
    wr16(m, a4 + 0x00BEu, d0w);                     /* 0x06457A move.w d0, $be(a4) */
    wr16(m, a4 + 0x00C0u, rd16(m, a0 + 0u));        /* 0x06457E move.w (a0), $c0(a4) */
    wr16(m, a4 + 0x00C2u, rd16(m, a0 + 2u));        /* 0x064582 move.w $2(a0), $c2(a4) */
    wr16(m, a4 + 0x00C4u, rd16(m, a0 + 4u));        /* 0x064588 move.w $4(a0), $c4(a4) */
    wr16(m, a4 + 0x00C6u, rd16(m, a0 + 6u));        /* 0x06458E move.w $6(a0), $c6(a4) */

    yw = rd16(m, a4 + 0x004Au);                     /* 0x064594 cmp.w $4a(a4), d0 */
    if ((int16_t)d0w != (int16_t)yw) {              /* 0x064598 beq.b $645ae */
        if ((int16_t)d0w >= (int16_t)yw) {          /* 0x06459A blt.b $645a6 */
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) + 0x00018000u); /* 0x06459C addi.l #$18000, $4a(a4) */
        } else {                                    /* 0x0645A4 bra.b $645ae */
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) - 0x00010000u); /* 0x0645A6 subi.l #$10000, $4a(a4) */
        }
    }

    push_long(m, r, r->d[0]);                       /* 0x0645AE movem.l d0, -(a7) */
    push_long(m, r, 0x000645B6u);                   /* 0x0645B2 bsr.w $6466c */
    rc = sub_06466C(m, r);
    if (rc < 0) {
        return rc;
    }

    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w > (int16_t)rd16(m, a4 + 0x00C0u)) { /* 0x0645B6..0x0645BA cmp.w $c0(a4), d0 ; ble.b $645c0 */
        wr16(m, a4 + 0x00C0u, d0w);                 /* 0x0645BC move.w d0, $c0(a4) */
    }

    push_long(m, r, 0x000645C4u);                   /* 0x0645C0 bsr.w $6468e */
    rc = sub_06468E(m, r);
    if (rc < 0) {
        return rc;
    }

    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w < (int16_t)rd16(m, a4 + 0x00C2u)) { /* 0x0645C4..0x0645C8 cmp.w $c2(a4), d0 ; bge.b $645ce */
        wr16(m, a4 + 0x00C2u, d0w);                 /* 0x0645CA move.w d0, $c2(a4) */
    }

    r->d[0] = rd32(m, r->a[7]);                     /* 0x0645CE movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0645D2 rts */
    return 0;
}
