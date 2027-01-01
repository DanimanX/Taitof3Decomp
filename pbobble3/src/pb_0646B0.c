/* ROM 0x0646B0: UNVERIFIED (in unver_ok.tsv; inj.py gives 0 pairs because 0x0BD76A holds a ROM data table, not code): probe object A4 coords (A4+0x46, A4+0x4A + 1) via 0x0BD76A and clamp/remap result in D0.w. */
#include "pb_auto.h"

int Pb_0646B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w = rd16(m, a4 + 0x0046u);           /* 0x0646B0 move.w $46(a4), d0 */
    uint16_t d1w = rd16(m, a4 + 0x004Au);           /* 0x0646B4 move.w $4a(a4), d1 */

    d1w = (uint16_t)(d1w + 1u);                     /* 0x0646B8 addq.w #$1, d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    push_long(m, r, 0x000646C0u);                   /* 0x0646BA jsr $bd76a.l (ROM data table, not code) */
    r->pc = 0x000BD76Au;
    return 0;

    if ((((r->sr >> 3) ^ (r->sr >> 1)) & 1u) != 0u) { /* 0x0646C0 blt.w $646d4 */
        r->d[0] = set_word(r->d[0], 0xFFFFu);       /* 0x0646D4..0x0646D8 move.w #$ffff, d0 ; bra.b $646de */
    } else if ((r->sr & 0x04u) != 0u) {             /* 0x0646C4 beq.w $646da */
        r->d[0] = set_word(r->d[0], 0u);            /* 0x0646DA move.w #$0, d0 */
    } else if ((uint16_t)r->d[0] == 2u) {           /* 0x0646C8..0x0646CC cmpi.w #$2, d0 ; beq.b $646d2 */
        /* 0x0646D2 bra.b $646de */
    } else {
        /* 0x0646CE bra.w $646de */
    }

    r->a[7] += 4u;                                  /* 0x0646DE rts */
    return 0;
}
