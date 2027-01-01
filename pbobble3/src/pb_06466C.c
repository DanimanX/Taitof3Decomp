/* ROM 0x06466C: UNVERIFIED (in unver_ok.tsv; inj.py gives 0 pairs because 0x0BDD5C holds ROM data table ffff 0001..., not code): push A4 coords (+0x46, +0x4A-0x28, +0x4A-2) and call 0x0BDD5C. */
#include "pb_auto.h"

int Pb_06466C(const f3mem_t *m, f3regs_t *r)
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
    push_long(m, r, 0x00064688u);                   /* 0x064682 jsr $bdd5c.l (ROM data table ffff 0001..., not code) */
    r->pc = 0x000BDD5Cu;
    return 0;

    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));  /* 0x064688 move.w (a7)+, d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                     /* 0x06468A movea.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x06468C rts */
    return 0;
}
