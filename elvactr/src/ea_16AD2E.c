/* ROM 0x16AD2E: give the object at A4 its one child object of type 0x167 (only
 * once, while its +0x40 slot is still empty): stage the record at
 * A4+0x46/A4+0x4A with id 0x167, create it with 0x393C and link it back - the
 * child pointer lands in +0x40, the parent pointer in the child's +0x3C and
 * the +0x96 word is copied down. A zero return from 0x393C (pool/anim list
 * exhausted) leaves everything unlinked. */
#include "ea_auto.h"

int Ea_16AD2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0;

    if (rd32(m, a4 + 0x0040u) != 0u) {             /* 0x16AD2E tst.l $40(a4) */
        r->a[7] = sp + 4u;                         /* 0x16AD32 bne.b $16ad60 */
        return 0;
    }
    wr16(m, a5 - 0x60C6u, rd16(m, a4 + 0x0046u));  /* 0x16AD34 */
    wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x004Au));  /* 0x16AD3A */
    wr16(m, a5 - 0x60C2u, 0x0167u);                /* 0x16AD40 */
    push_long(m, r, 0x16AD4Cu);                    /* 0x16AD46 jsr $393c.l */
    if (Ea_00393C(m, r) != 0) return -1;

    d0 = r->d[0];                                  /* 0x16AD4C tst.l d0 */
    if (d0 == 0u) {
        r->a[7] = sp + 4u;                         /* 0x16AD4E beq.b $16ad60 */
        return 0;
    }
    r->a[0] = d0;                                  /* 0x16AD50 movea.l d0,a0 */
    a4 = r->a[4];                                  /* 0x393C restored A4 */
    wr32(m, a4 + 0x0040u, d0);                     /* 0x16AD52 move.l d0,$40(a4) */
    wr32(m, d0 + 0x003Cu, a4);                     /* 0x16AD56 move.l a4,$3c(a0) */
    wr16(m, d0 + 0x0096u, rd16(m, a4 + 0x0096u));  /* 0x16AD5A */

    r->a[7] = sp + 4u;                             /* 0x16AD60 rts */
    return 0;
}
