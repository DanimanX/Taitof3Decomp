/* ROM 0x04DCE2: load stage object script base from A2-8 into A6/A4, offset A4 by (A2).w, and call 0x04DC7C. */
#include "kk_auto.h"

int Kk_04DCE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a6 = rd32(m, a2 - 8u);                                /* 0x04DCE2 movea.l -$8(a2),a6 */
    uint32_t a4 = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)rd16(m, a2)); /* 0x04DCE6..0x04DCE8 movea.l a6,a4 ; adda.w (a2),a4 */
    int rc;

    r->a[6] = a6;
    r->a[4] = a4;
    push_long(m, r, 0x0004DCEEu);                                  /* 0x04DCEA jsr $4dc7c(pc) */
    rc = Kk_04DC7C(m, r);
    if (rc != 0) return rc < 0 ? rc : 0;                           /* 1: the script went to a new handler, which has returned to our caller */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;  /* 0x04DCEE rts */
    return 0;
}
