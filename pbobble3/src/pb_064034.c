/* ROM 0x064034: unlink object A4 from doubly-linked list (head A5-0x60BC, tail A5-0x60B8), push A4 to free stack A5-0x60D0, and call Pb_0A6B78. */
#include "pb_auto.h"

int Pb_064034(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint32_t a0;
    int rc;

    push_long(m, r, r->d[1]);                       /* 0x064034 movem.l d1, -(a7) */

    d0 = rd32(m, a4 + 0x34u);                       /* 0x064038 move.l $34(a4), d0 */
    r->d[0] = d0;
    if (d0 != 0u) {                                 /* 0x06403C bne.b $6404e */
        a0 = d0;                                    /* 0x06404E movea.l d0, a0 */
        r->a[0] = a0;
        wr32(m, a0 + 0x38u, rd32(m, a4 + 0x38u));   /* 0x064050 move.l $38(a4), $38(a0) */
    } else {
        d0 = rd32(m, a4 + 0x38u);                   /* 0x06403E move.l $38(a4), d0 */
        r->d[0] = d0;
        wr32(m, a5 - 0x60BCu, d0);                  /* 0x064042 move.l d0, -$60bc(a5) */
        if (d0 == 0u) {                             /* 0x064046 bne.b $64056 */
            wr32(m, a5 - 0x60B8u, 0u);              /* 0x064048 clr.l -$60b8(a5) */
        }
    }

    d0 = rd32(m, a4 + 0x38u);                       /* 0x064056 move.l $38(a4), d0 */
    r->d[0] = d0;
    if (d0 != 0u) {                                 /* 0x06405A beq.b $64066 */
        a0 = d0;                                    /* 0x06405C movea.l d0, a0 */
        r->a[0] = a0;
        wr32(m, a0 + 0x34u, rd32(m, a4 + 0x34u));   /* 0x06405E move.l $34(a4), $34(a0) */
    } else {
        wr32(m, a5 - 0x60B8u, rd32(m, a4 + 0x34u)); /* 0x064066 move.l $34(a4), -$60b8(a5) */
    }

    a0 = rd32(m, a5 - 0x60D0u);                     /* 0x06406C movea.l -$60d0(a5), a0 */
    a0 -= 4u;                                       /* 0x064070 move.l a4, -(a0) */
    wr32(m, a0, a4);
    r->a[0] = a0;
    wr32(m, a5 - 0x60D0u, a0);                      /* 0x064072 move.l a0, -$60d0(a5) */

    push_long(m, r, 0x0006407Cu);                   /* 0x064076 jsr $a6b78.l */
    if ((rc = Pb_0A6B78(m, r)) < 0) {
        return rc;
    }

    /* Note: 0x0A6B78 begins with movem.l (a7)+, a0-a4 and tail-calls 0x0A0C98 (rts),
     * consuming the return address, saved D1, and caller stack slots, so 0x06407C..0x06408E
     * is never reached:
     *   0x06407C subq.w #$1, -$60d4(a5) (no capture reaches it yet, not counted)
     *   0x064080 tst.w $5c(a4) ; bge.b $6408a ; 0x064086 subq.w #$1, -$60d2(a5)
     *   0x06408A movem.l (a7)+, d1 ; 0x06408E rts
     */
    return 0;
}
