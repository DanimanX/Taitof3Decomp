/* ROM 0x064510: UNVERIFIED (in unver_ok.tsv; inj.py gives 0 pairs because 0x0BD7DA holds a ROM data table, not code): probe object A4 coords (A4+0x4A - 2, A4+0x46) via 0x0BD7DA and compare D0.w against entry D0.w. */
#include "pb_auto.h"

int Pb_064510(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;                    /* 0x064510 movem.l d0-d2, -(a7) */
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, d0);
    wr32(m, save_sp + 4u, d1);
    wr32(m, save_sp + 8u, r->d[2]);

    r->d[2] = set_word(r->d[2], (uint16_t)d0);      /* 0x064514 move.w d0, d2 */
    d0 = set_word(d0, rd16(m, a4 + 0x0046u));       /* 0x064516 move.w $46(a4), d0 */
    d1 = set_word(d1, rd16(m, a4 + 0x004Au));       /* 0x06451A move.w $4a(a4), d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 2u)); /* 0x06451E subq.w #$2, d1 */

    r->d[0] = d1;                                   /* 0x064520 exg.l d1, d0 */
    r->d[1] = d0;

    push_long(m, r, 0x00064528u);                   /* 0x064522 jsr $bd7da.l (ROM data table, not code) */
    r->pc = 0x000BD7DAu;
    return 0;

    if ((int16_t)(uint16_t)r->d[2] > (int16_t)(uint16_t)r->d[0]) { /* 0x064528..0x06452A cmp.w d0, d2 ; ble.b $64530 */
        r->d[1] = set_word(r->d[1], 0u);            /* 0x06452C..0x06452E clr.w d1 ; bra.b $64534 */
    } else {
        r->d[1] = set_word(r->d[1], 0xFFFFu);       /* 0x064530 move.w #$ffff, d1 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x064534 movem.l (a7)+, d0-d2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x064538 rts */
    return 0;
}
