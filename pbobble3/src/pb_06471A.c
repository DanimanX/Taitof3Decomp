/* ROM 0x06471A: UNVERIFIED (in unver_ok.tsv, inj.py gives 0 pairs; sub_06474E calls ROM data table 0x0BD76A): probe three horizontal offsets (0, +4, -4) around (A4+0x46, A4+0x4A) via sub_06474E and return best result in D0.w. */
#include "pb_auto.h"

/* Helper 0x06474E (unverified): query 0x0BD76A and update best probe result in D4.w. */
static int sub_06474E(const f3mem_t *m, f3regs_t *r)
{
    int16_t d0s;
    int16_t d4s;

    push_long(m, r, 0x00064754u);                   /* 0x06474E jsr $bd76a.l */
    r->pc = 0x000BD76Au;                            /* 0x0BD76A holds ROM data table (0003 0010 0000 0000...) */
    return 0;

    d0s = (int16_t)(uint16_t)r->d[0];
    if (d0s < 0) {                                  /* 0x064754 blt.b $64762 */
        r->a[7] += 4u;                              /* 0x064762 rts */
        return 0;
    }
    if (d0s == 0) {                                 /* 0x064756 beq.b $6475c */
        d4s = (int16_t)(uint16_t)r->d[4];           /* 0x06475C tst.w d4 */
        if (d4s < 0) {                              /* 0x06475E bge.b $64762 */
            r->d[4] = set_word(r->d[4], 0u);        /* 0x064760 clr.w d4 */
        }
    } else {
        r->d[4] = set_word(r->d[4], (uint16_t)d0s); /* 0x064758..0x06475A move.w d0, d4 ; bra.b $64762 */
    }
    r->a[7] += 4u;                                  /* 0x064762 rts */
    return 0;
}

int Pb_06471A(const f3mem_t *m, f3regs_t *r)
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

    d2w = rd16(m, a4 + 0x0046u);                    /* 0x06471E move.w $46(a4), d2 */
    d3w = rd16(m, a4 + 0x004Au);                    /* 0x064722 move.w $4a(a4), d3 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], 0xFFFFu);           /* 0x064726 move.w #$ffff, d4 */

    r->d[0] = set_word(r->d[0], d2w);               /* 0x06472A move.w d2, d0 */
    r->d[1] = set_word(r->d[1], d3w);               /* 0x06472C move.w d3, d1 */
    push_long(m, r, 0x00064732u);                   /* 0x06472E bsr.w $6474e */
    if ((rc = sub_06474E(m, r)) < 0) {
        return rc;
    }

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[2] + 4u)); /* 0x064732..0x064736 move.w d2, d0 ; move.w d3, d1 ; addq.w #$4, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);
    push_long(m, r, 0x0006473Cu);                   /* 0x064738 bsr.w $6474e */
    if ((rc = sub_06474E(m, r)) < 0) {
        return rc;
    }

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[2] - 4u)); /* 0x06473C..0x064740 move.w d2, d0 ; move.w d3, d1 ; subq.w #$4, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);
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
