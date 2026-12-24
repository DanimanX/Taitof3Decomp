/* ROM 0x00407A: enqueue tilemap unpack (A0, A1) to A5+0xF86 queue, or unpack immediately at 0x004098 if A5+0x13A8 != 0. */
#include "kk_auto.h"

int Kk_00407A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t q;

    if (rd16(m, a5 + 0x13A8u) != 0u)               /* 0x00407A tst.w $13a8(a5) ; 0x00407E bne.b $4098 */
        return Kk_004098(m, r);

    q = rd32(m, a5 + 0x0F86u);
    wr32(m, q, r->a[0]);                           /* 0x004080 move.l a0, ([$f86, a5]) */
    wr32(m, q + 4u, r->a[1]);                      /* 0x004086 move.l a1, ([$f86, a5], $4) */
    wr32(m, a5 + 0x0F86u, q + 8u);                 /* 0x00408E addq.l #$8, $f86(a5) */
    wr16(m, a5 + 0x0F84u, (uint16_t)(rd16(m, a5 + 0x0F84u) + 1u)); /* 0x004092 addq.w #$1, $f84(a5) */
    r->a[7] += 4u;                                 /* 0x004096 rts */
    return 0;
}
