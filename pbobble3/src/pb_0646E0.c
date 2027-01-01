/* ROM 0x0646E0: UNVERIFIED (no callers in unver_ok.tsv; callee 0x0BD76A holds a ROM data table, not code): probe tile/wall collision on object A4 coordinates (+0x46/+0x4A/+0xAC) via 0x0BD76A. */
#include "pb_auto.h"

/* helper 0x06474E: query 0x0BD76A and update best probe result in D4.w. */
static int sub_06474E(const f3mem_t *m, f3regs_t *r)
{
    int16_t d0s;
    int16_t d4s;

    push_long(m, r, 0x00064754u);                   /* 0x06474E jsr $bd76a.l (ROM data table at 0x0BD76A, not code) */
    r->pc = 0x000BD76Au;
    return 0;

    d0s = (int16_t)r->d[0];
    if (d0s < 0) {                                  /* 0x064754 blt.b $64762 */
        r->a[7] += 4u;                              /* 0x064762 rts */
        return 0;
    }
    if (d0s == 0) {                                 /* 0x064756 beq.b $6475c */
        d4s = (int16_t)r->d[4];                     /* 0x06475C tst.w d4 */
        if (d4s < 0) {                              /* 0x06475E bge.b $64762 */
            r->d[4] = set_word(r->d[4], 0u);        /* 0x064760 clr.w d4 */
        }
    } else {
        r->d[4] = set_word(r->d[4], (uint16_t)d0s); /* 0x064758..0x06475A move.w d0, d4 ; bra.b $64762 */
    }
    r->a[7] += 4u;                                  /* 0x064762 rts */
    return 0;
}

/* helper 0x06471A: probe three horizontal offsets (0, +4, -4) around A4 (+0x46, +0x4A) via sub_06474E. */
static int sub_06471A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint16_t d2w, d3w;
    int rc;

    r->a[7] = save_sp;                              /* 0x06471A movem.l d2-d4, -(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);
    wr32(m, save_sp + 8u, r->d[4]);

    d2w = rd16(m, a4 + 0x46u);                      /* 0x06471E move.w $46(a4), d2 */
    d3w = rd16(m, a4 + 0x4Au);                      /* 0x064722 move.w $4a(a4), d3 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], 0xFFFFu);           /* 0x064726 move.w #$ffff, d4 */

    r->d[0] = set_word(r->d[0], d2w);               /* 0x06472A move.w d2, d0 */
    r->d[1] = set_word(r->d[1], d3w);               /* 0x06472C move.w d3, d1 */
    push_long(m, r, 0x00064732u);                   /* 0x06472E bsr.w $6474e */
    if ((rc = sub_06474E(m, r)) < 0) {
        return rc;
    }

    r->d[0] = set_word(r->d[0], (uint16_t)(d2w + 4u)); /* 0x064732..0x064736 move.w d2, d0 ; move.w d3, d1 ; addq.w #$4, d0 */
    r->d[1] = set_word(r->d[1], d3w);
    push_long(m, r, 0x0006473Cu);                   /* 0x064738 bsr.w $6474e */
    if ((rc = sub_06474E(m, r)) < 0) {
        return rc;
    }

    r->d[0] = set_word(r->d[0], (uint16_t)(d2w - 4u)); /* 0x06473C..0x064740 move.w d2, d0 ; move.w d3, d1 ; subq.w #$4, d0 */
    r->d[1] = set_word(r->d[1], d3w);
    push_long(m, r, 0x00064746u);                   /* 0x064742 bsr.w $6474e */
    if ((rc = sub_06474E(m, r)) < 0) {
        return rc;
    }

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]); /* 0x064746 move.w d4, d0 */
    r->d[2] = rd32(m, save_sp + 0u);                /* 0x064748 movem.l (a7)+, d2-d4 */
    r->d[3] = rd32(m, save_sp + 4u);
    r->d[4] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x06474C rts */
    return 0;
}

int Pb_0646E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w, d1w;
    int16_t d0s;

    if (r->pc == 0x0006471Au) {
        return sub_06471A(m, r);
    }
    if (r->pc == 0x0006474Eu) {
        return sub_06474E(m, r);
    }

    d0w = rd16(m, a4 + 0x46u);                      /* 0x0646E0 move.w $46(a4), d0 */
    d1w = rd16(m, a4 + 0x4Au);                      /* 0x0646E4 move.w $4a(a4), d1 */
    if (rd16(m, a4 + 0xACu) != 0u) {                /* 0x0646E8..0x0646EC tst.w $ac(a4) ; beq.b $646f2 */
        d0w = (uint16_t)(d0w + 8u);                 /* 0x0646EE..0x0646F0 addq.w #$8, d0 ; bra.b $646f6 */
    } else {
        d0w = (uint16_t)(d0w + 0xFFF8u);            /* 0x0646F2 addi.w #$fff8, d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    push_long(m, r, 0x000646FCu);                   /* 0x0646F6 jsr $bd76a.l (ROM data table at 0x0BD76A, not code) */
    r->pc = 0x000BD76Au;
    return 0;

    d0s = (int16_t)r->d[0];
    if (d0s < 0) {                                  /* 0x0646FC blt.w $64710 */
        r->d[0] = set_word(r->d[0], 0xFFFFu);       /* 0x064710..0x064714 move.w #$ffff, d0 ; bra.b $64718 */
    } else if (d0s == 0) {                          /* 0x064700 beq.w $64716 */
        r->d[0] = set_word(r->d[0], 0u);            /* 0x064716 clr.w d0 */
    } else if (d0s == 2) {                          /* 0x064704..0x06470E cmpi.w #$2, d0 ; beq.b $6470e ; bra.w $64718 */
        /* 0x06470E bra.b $64718 */
    } else {
        /* 0x06470A bra.w $64718 */
    }
    r->a[7] += 4u;                                  /* 0x064718 rts */
    return 0;
}
