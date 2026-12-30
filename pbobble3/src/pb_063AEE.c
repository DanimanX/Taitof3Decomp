/* ROM 0x063AEE: unlink object node A4 from doubly-linked list (A5-0x60E6/A5-0x60E2) and push onto pool stack A5-0x60EE. */
#include "pb_auto.h"

int Pb_063AEE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    uint32_t prev;
    uint32_t next;
    uint32_t a0;

    r->a[7] = save_sp;                              /* 0x063AEE movem.l d1, -(a7) */
    wr32(m, save_sp, r->d[1]);

    prev = rd32(m, a4 + 0x34u);                     /* 0x063AF2 move.l $34(a4), d0 */
    if (prev == 0u) {                               /* 0x063AF6 bne.b $63b08 */
        next = rd32(m, a4 + 0x38u);                 /* 0x063AF8 move.l $38(a4), d0 */
        wr32(m, a5 - 0x60E6u, next);                /* 0x063AFC move.l d0, -$60e6(a5) */
        if (next == 0u) {                           /* 0x063B00 bne.b $63b10 */
            wr32(m, a5 - 0x60E2u, 0u);              /* 0x063B02 clr.l -$60e2(a5) */
        }
    } else {
        a0 = prev;                                  /* 0x063B08 movea.l d0, a0 */
        wr32(m, a0 + 0x38u, rd32(m, a4 + 0x38u));   /* 0x063B0A move.l $38(a4), $38(a0) */
        r->a[0] = a0;
    }

    next = rd32(m, a4 + 0x38u);                     /* 0x063B10 move.l $38(a4), d0 */
    if (next != 0u) {                               /* 0x063B14 beq.b $63b20 */
        a0 = next;                                  /* 0x063B16 movea.l d0, a0 */
        wr32(m, a0 + 0x34u, rd32(m, a4 + 0x34u));   /* 0x063B18 move.l $34(a4), $34(a0) */
    } else {
        wr32(m, a5 - 0x60E2u, rd32(m, a4 + 0x34u)); /* 0x063B20 move.l $34(a4), -$60e2(a5) */
    }

    a0 = rd32(m, a5 - 0x60EEu) - 4u;                /* 0x063B26..0x063B2A movea.l -$60ee(a5), a0 ; move.l a4, -(a0) */
    wr32(m, a0, a4);
    wr32(m, a5 - 0x60EEu, a0);                      /* 0x063B2C move.l a0, -$60ee(a5) */
    r->d[0] = next;
    r->a[0] = a0;

    if (rd32(m, a4 + 4u) != 0u) {                   /* 0x063B30..0x063B34 tst.l $4(a4) ; beq.w $63b3e */
        return -1;                                  /* 0x063B38 jsr 0x0A6B78 (no capture reaches it yet, not counted) */
    }

    wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) - 1u)); /* 0x063B3E subq.w #$1, -$60f0(a5) */

    r->d[1] = rd32(m, save_sp);                     /* 0x063B42 movem.l (a7)+, d1 */
    r->a[7] = sp + 4u;                              /* 0x063B46 rts */
    return 0;
}
