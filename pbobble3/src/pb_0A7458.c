/* ROM 0x0A7458: enqueue palette 0x082E34, load tilemap 0x027F00 to 0x612000, reset sprite/gfx layers via 00585C/005886/0058DA, and clear 0x407990..0x4079C8. */
#include "pb_auto.h"

int Pb_0A7458(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0x0040u);                       /* 0x0A7458 move.w #$40,-(a7) */
    push_word(m, r, 0x0020u);                       /* 0x0A745C move.w #$20,-(a7) */
    push_long(m, r, 0x00082E34u);                   /* 0x0A7460 move.l #$82e34,-(a7) */
    push_long(m, r, 0x000A746Cu);                   /* 0x0A7466 jsr $2e0e.l */
    if ((rc = Pb_002E0E(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x0A746C lea.l $8(a7),a7 */

    push_word(m, r, 0x0000u);                       /* 0x0A7470 clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0A7472 clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0A7474 clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x0A7476 move.w #$20,-(a7) */
    push_long(m, r, 0x00612000u);                   /* 0x0A747A pea.l $612000.l */
    push_long(m, r, 0x00027F00u);                   /* 0x0A7480 move.l #$27f00,-(a7) */
    push_long(m, r, 0x000A748Cu);                   /* 0x0A7486 jsr $53a0.l */
    if ((rc = Pb_0053A0(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* 0x0A748C lea.l $10(a7),a7 */

    push_long(m, r, 0x000A7496u);                   /* 0x0A7490 jsr $585c.l */
    if ((rc = Pb_00585C(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x000A749Cu);                   /* 0x0A7496 jsr $5886.l */
    if ((rc = Pb_005886(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x000A74A2u);                   /* 0x0A749C jsr $58da.l */
    if ((rc = Pb_0058DA(m, r)) < 0) {
        return rc;
    }

    wr16(m, 0x00407990u, 0u);                       /* 0x0A74A2 bra.w $a754c (epilogue 0A754C..0A757C already in pb_0A73C6.c) */
    wr16(m, 0x00407998u, 0u);
    wr16(m, 0x004079A0u, 0u);
    wr16(m, 0x004079A8u, 0u);
    wr16(m, 0x004079B0u, 0u);
    wr16(m, 0x004079B8u, 0u);
    wr16(m, 0x004079C0u, 0u);
    wr16(m, 0x004079C8u, 0u);
    r->a[7] += 4u;
    return 0;
}
