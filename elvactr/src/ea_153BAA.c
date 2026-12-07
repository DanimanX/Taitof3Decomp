/* ROM 0x153BAA: stage a spawn record from the object at A4 (x = +0x46,
 * y = +0x4A, id 0x17E) and create it via 0x00393C; when it succeeds, copy the
 * object's +0xCC word into the new one.
 *
 *   153BAA  w[A5-0x60C6] = w[A4+0x46] ; w[A5-0x60C4] = w[A4+0x4A]
 *   153BB6  w[A5-0x60C2] = 0x17E
 *   153BBC  jsr 0x00393C
 *   153BC2  if D0 != 0: A0 = D0 ; w[A0+0xCC] = w[A4+0xCC]
 *   153BD0  rts
 *
 * 0x00393C picks the per-id initialiser from the 0xA6352 table by
 * (id-1)&0xFF = 0x7D, i.e. 0x15F6DE.  Ea_00393C's switch does not cover that
 * arm, so this draft runs the (already translated) Ea_15F6DE on the object it
 * returned; 0x00393C restores A0/A1/A2/A4/D0-D2 afterwards, so those are put
 * back, while A6 keeps the 0x3A7A pose vector the initialiser leaves. */
#include "ea_auto.h"

int Ea_153BAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4], obj;

    wr16(m, a5 - 0x60C6u, rd16(m, a4 + 0x46u));     /* 0x153BAA */
    wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x4Au));     /* 0x153BB0 */
    wr16(m, a5 - 0x60C2u, 0x017Eu);                 /* 0x153BB6 */

    push_long(m, r, 0x153BC2u);                     /* 0x153BBC jsr 0x00393C */
    if (Ea_00393C(m, r) != 0) return -1;

    obj = r->d[0];
    if (obj != 0u && rd32(m, obj) == 0u) {
        /* 0x0039B0 jsr (A1) with A1 = table[(0x17E-1)&0xFF] = 0x15F6DE */
        uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
        uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];

        r->a[4] = obj;
        push_long(m, r, 0x0039B2u);                 /* movem.l (a7)+,d0 follows */
        Ea_15F6DE(m, r);
        r->d[0] = d0;                               /* 0x0039B2 restores D0 */
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2;
        r->a[4] = a4;
    }

    /* 0x153BC2 tst.l d0 ; 0x153BC4 beq.b 0x153BD0 */
    if (r->d[0] != 0u) {
        r->a[0] = r->d[0];                          /* 0x153BC8 movea.l d0,a0 */
        wr16(m, r->a[0] + 0xCCu, rd16(m, a4 + 0xCCu)); /* 0x153BCA */
    }

    r->a[7] += 4u;                                  /* 0x153BD0 rts */
    return 0;
}
