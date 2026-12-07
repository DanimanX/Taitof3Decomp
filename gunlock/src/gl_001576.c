/* ROM 0x001576: clear the high status byte of task slots matching stack arg1; yield if current task was cleared */
#include "gl_auto.h"

int Gl_001576(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t a6 = r->a[6];
    uint16_t id;
    uint32_t slot;

    /* 0x001576 ori.w #$700,sr ; 0x00157A movem.l d0/a6,-(a7) */
    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, a6);

    id = rd16(m, r->a[7] + 0x0Cu);              /* 0x00157E move.w $c(a7),d0 */
    d0 = (d0 & 0xFFFF0000u) | id;

    for (slot = 0x410000u; slot < 0x413000u; slot += 0x200u) { /* 0x001582..0x00159E */
        if (rd16(m, slot) != 0u && rd16(m, slot + 6u) == id) { /* 0x001588..0x001590 */
            wr8(m, slot, 0u);                   /* 0x001592 clr.b (a6) */
        }
    }

    /* 0x0015A0 bra.b 0x001556 */
    /* 0x001556 andi.w #$f0ff,sr */
    a6 = rd32(m, 0x413000u);                    /* 0x00155A movea.l $413000,a6 */
    if ((rd16(m, a6 - 2u) & 0x8000u) == 0u) {   /* 0x001560 tst.w -$2(a6) ; 0x001568 bpl */
        /* 0x001564 movem.l (a7)+,d0/a6 */
        r->d[0] = rd32(m, r->a[7] + 0u);
        r->a[6] = rd32(m, r->a[7] + 4u);
        r->a[7] = sp;
        wr16(m, r->a[7] + 4u, 1u);              /* 0x00156C move.w #1,$4(a7) */
        return -1;                              /* 0x0014F2 (no capture reaches it yet, not counted) */
    }

    /* 0x001564 movem.l (a7)+,d0/a6 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                          /* 0x00156A rts */
    return 0;
}
