/* ROM 0x064564: probe A4 coords and clamp bounds at A4+0xBE..A4+0xC6 (dead code; callees 0BDC16/0BDD5C/0BDF32 hold ROM data tables). */
#include "pb_auto.h"

int Pb_064564(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t d0w, d1w, yw;
    int rc;

    /* Game never gets past data calls; mid-routine entries resume after each call. */
    switch (r->pc) {
    case 0x0006457Au: goto L_06457A;
    case 0x000645B6u: goto L_0645B6;
    case 0x000645C4u: goto L_0645C4;
    default: break;
    }

    d0w = rd16(m, a4 + 0x0046u);                    /* 0x064564 move.w $46(a4), d0 */
    d1w = rd16(m, a4 + 0x004Au);                    /* 0x064568 move.w $4a(a4), d1 */
    d0w = (uint16_t)(d0w + 0u);                     /* 0x06456C addi.w #$0, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d1w = (uint16_t)(d1w + 0xFFF8u);                /* 0x064570 addi.w #$fff8, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, 0x0006457Au);                   /* 0x064574 jsr $bdc16.l */
    r->pc = 0x000BDC16u;                            /* 0BDC16 holds data table (0014 0014...) */
    return 0;

L_06457A:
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
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) + 0x00018000u); /* 0x06459C..0x0645A4 addi.l #$18000, $4a(a4) ; bra.b $645ae */
        } else {
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) - 0x00010000u); /* 0x0645A6 subi.l #$10000, $4a(a4) */
        }
    }

    push_long(m, r, r->d[0]);                       /* 0x0645AE movem.l d0, -(a7) */
    push_long(m, r, 0x000645B6u);                   /* 0x0645B2 bsr.w $6466c */
    rc = Pb_06466C(m, r);
    return rc;

L_0645B6:
    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w > (int16_t)rd16(m, a4 + 0x00C0u)) { /* 0x0645B6..0x0645BA cmp.w $c0(a4), d0 ; ble.b $645c0 */
        wr16(m, a4 + 0x00C0u, d0w);                 /* 0x0645BC move.w d0, $c0(a4) */
    }

    push_long(m, r, 0x000645C4u);                   /* 0x0645C0 bsr.w $6468e */
    rc = Pb_06468E(m, r);
    return rc;

L_0645C4:
    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w < (int16_t)rd16(m, a4 + 0x00C2u)) { /* 0x0645C4..0x0645C8 cmp.w $c2(a4), d0 ; bge.b $645ce */
        wr16(m, a4 + 0x00C2u, d0w);                 /* 0x0645CA move.w d0, $c2(a4) */
    }

    r->d[0] = rd32(m, r->a[7]);                     /* 0x0645CE movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);                       /* 0x0645D2 rts */
    r->a[7] += 4u;
    return 0;
}
