/* ROM 0x06453A: UNVERIFIED (dead code in unver_ok.tsv, inj.py gives 0 pairs; calls ROM data table 0x0BD844): compare D0.w against result of 0x0BD844 at (A4+0x46, A4+0x4A-2), then restore D0-D2. */
#include "pb_auto.h"

int Pb_06453A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t tmp;

    r->a[7] = save_sp;                              /* 0x06453A movem.l d0-d2, -(a7) */
    wr32(m, save_sp + 0u, d0);
    wr32(m, save_sp + 4u, d1);
    wr32(m, save_sp + 8u, d2);

    d2 = set_word(d2, (uint16_t)d0);                /* 0x06453E move.w d0, d2 */
    d0 = set_word(d0, rd16(m, a4 + 0x0046u));       /* 0x064540 move.w $46(a4), d0 */
    d1 = set_word(d1, rd16(m, a4 + 0x004Au));       /* 0x064544 move.w $4a(a4), d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 2u)); /* 0x064548 subq.w #$2, d1 */
    tmp = d0;                                       /* 0x06454A exg.l d1, d0 */
    d0 = d1;
    d1 = tmp;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    push_long(m, r, 0x00064552u);                   /* 0x06454C jsr $bd844.l */
    r->pc = 0x000BD844u;                            /* 0x0BD844 holds ROM data table (0003 0000...) */
    return 0;

    if ((int16_t)(uint16_t)r->d[2] >= (int16_t)(uint16_t)r->d[0]) { /* 0x064552..0x064554 cmp.w d0, d2 ; bge.b $6455a */
        r->d[1] = set_word(r->d[1], 0xFFFFu);       /* 0x06455A move.w #$ffff, d1 */
    } else {
        r->d[1] = set_word(r->d[1], 0x0000u);       /* 0x064556 clr.w d1 ; 0x064558 bra.b $6455e */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x06455E movem.l (a7)+, d0-d2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                  /* 0x064562 rts */
    return 0;
}
