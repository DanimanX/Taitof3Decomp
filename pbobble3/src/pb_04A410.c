/* ROM 0x04A410: clear callback slot D0.w (or A5-0x045A if D0.w < 0) in A5-0x044A and clear its active bit in A5-0x045E. */
#include "pb_auto.h"

int Pb_04A410(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d0 = (uint16_t)r->d[0];
    uint32_t a0;
    uint32_t d1;

    r->a[7] = sp - 12u;                                 /* 0x04A410 movem.l d0-d1/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    a0 = a5 - 0x044Au;                                  /* 0x04A414 lea.l -$44a(a5), a0 */
    if ((int16_t)d0 < 0) {                              /* 0x04A418..0x04A41A tst.w d0 ; bpl.b $4a420 */
        d0 = rd16(m, a5 - 0x045Au);                     /* 0x04A41C move.w -$45a(a5), d0 */
    }
    wr32(m, (uint32_t)((int32_t)a0 + (int32_t)(int16_t)d0 * 4), 0u); /* 0x04A420 clr.l (a0, d0.w * 4) */
    d1 = rd32(m, a5 - 0x045Eu);                         /* 0x04A424 move.l -$45e(a5), d1 */
    d1 &= ~(1u << (d0 & 31u));                          /* 0x04A428 bclr d0, d1 */
    wr32(m, a5 - 0x045Eu, d1);                          /* 0x04A42A move.l d1, -$45e(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x04A42E movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                  /* 0x04A432 rts */
    return 0;
}
