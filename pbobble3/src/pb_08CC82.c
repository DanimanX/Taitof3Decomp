/* ROM 0x08CC82: look up palette setup table from A0 using A5+0x2FD0, A5+0x305C, A5+0x2FE4, D1.w, D0.w, init palette cycling (Pb_08CB44), and enqueue fade via Pb_08AC0C with D2.w. */
#include "pb_auto.h"

int Pb_08CC82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1], d3;
    int rc;

    r->a[7] = save_sp;                              /* 0x08CC82 movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, d0);
    wr32(m, save_sp + 4u, d1);
    wr32(m, save_sp + 8u, a0);

    push_long(m, r, r->d[3]);                       /* 0x08CC86 movem.l d3, -(a7) */
    d3 = (rd8(m, a5 + 0x2FD0u) != 0u) ? 4u : 0u;    /* 0x08CC8A..0x08CC92 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d3); /* 0x08CC94 movea.l (a0, d3.w), a0 */
    d3 = rd16(m, a5 + 0x305Cu);                     /* 0x08CC98 move.w $305c(a5), d3 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d3 * 4)); /* 0x08CC9C movea.l (a0, d3.w*4), a0 */
    r->d[3] = rd32(m, r->a[7]);                     /* 0x08CCA0 movem.l (a7)+, d3 */
    r->a[7] += 4u;

    if (rd8(m, a5 + 0x2FE4u) != 0u) {               /* 0x08CCA4..0x08CCA8 tst.b $2fe4(a5) ; beq.b $8ccae */
        d0 = 0xFFFFFFFFu;                           /* 0x08CCAA moveq #$ff, d0 */
        d1 = 3u;                                    /* 0x08CCAC moveq #$3, d1 */
    }
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 4)); /* 0x08CCAE movea.l (a0, d1.w*4), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x08CCB2 movea.l (a0, d0.w*4), a0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, 0x0008CCBAu);                   /* 0x08CCB6 bsr.w $8cb44 */
    if ((rc = Pb_08CB44(m, r)) < 0) return rc;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]); /* 0x08CCBA move.w d2, d0 */
    push_long(m, r, 0x0008CCC2u);                   /* 0x08CCBC jsr $8ac0c.l */
    if ((rc = Pb_08AC0C(m, r)) < 0) return rc;

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08CCC2 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x08CCC6 rts */
    return 0;
}
