/* ROM 0x00380C: load a function pointer from a table based on a stack argument, or zero if out of bounds */
#include "ea_auto.h"

int Ea_00380C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t a0;
    uint16_t d0w;
    uint16_t threshold;

    /* 0x00380C move.l d0, -(a7) */
    sp -= 4u;
    wr32(m, sp, d0);

    /* 0x00380E lea.l $7bc0.l, a0 */
    a0 = 0x00007BC0u;

    /* 0x003814 move.w $8(a7), d0 */
    d0w = (uint16_t)rd16(m, sp + 8u);

    /* 0x003818 subq.w #$1, d0 */
    d0w--;

    /* 0x00381A cmp.w $8334.l, d0 */
    threshold = rd16(m, 0x00008334u);

    /* 0x003820 bcc.b $382a */
    if ((uint16_t)d0w >= threshold) {
        /* 0x00382A movea.l #$0, a0 */
        a0 = 0u;
    } else {
        /* 0x003822 movea.l (a0, d0.w * 4), a0 */
        a0 = rd32(m, a0 + ((int16_t)d0w) * 4);
        /* 0x003826 addq.w #$1, a0 */
        a0++;
    }

    /* 0x003830 move.l (a7)+, d0 */
    r->d[0] = rd32(m, sp);
    sp += 4u;
    r->a[0] = a0;

    /* 0x003832 rts */
    r->a[7] = sp + 4u;                              /* the rts pops the caller's PC */
    return 0;
}
