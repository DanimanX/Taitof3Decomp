/* ROM 0x055BDE: step the 20 typewriter text slots via 0x05C496 for 8 ticks (D1=0 or 0x101 depending on ROM word 0x1FFFFE). */
#include "kk_auto.h"

int Kk_055BDE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w = 0x0007u;                                        /* 0x055BE4 move.w #$7, d2 */
    int rc;

    r->d[0] = 0u;                                                  /* 0x055BDE moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], 0u);                               /* 0x055BE0 move.w #$0, d1 */
    if (rd16(m, 0x001FFFFEu) != 1u) {                              /* 0x055BE8..0x055BF0 cmpi.w #$1, $1ffffe.l ; beq.b $55bf6 */
        r->d[1] = set_word(r->d[1], 0x0101u);                      /* 0x055BF2 move.w #$101, d1 */
    } else {
        /* 0x055BF0 (not run in this copy, not counted here: validated in another file) */
    }

    for (;;) {
        uint32_t sp = r->a[7] - 8u;                                /* 0x055BF6 movem.l d0-d1, -(a7) */

        r->a[7] = sp;
        wr32(m, sp + 0u, r->d[0]);
        wr32(m, sp + 4u, r->d[1]);

        push_long(m, r, 0x00055C00u);                              /* 0x055BFA jsr $5c496.l */
        rc = Kk_05C496(m, r);
        if (rc < 0) {
            return rc;
        }

        sp = r->a[7];                                              /* 0x055C00 movem.l (a7)+, d0-d1 */
        r->d[0] = rd32(m, sp + 0u);
        r->d[1] = rd32(m, sp + 4u);
        r->a[7] = sp + 8u;

        d2w = (uint16_t)(d2w - 1u);                                /* 0x055C04 dbra d2, $55bf6 */
        if (d2w == 0xFFFFu) {
            break;
        }
    }

    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;                                                 /* 0x055C08 rts */
    return 0;
}
