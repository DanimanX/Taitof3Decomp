/* partial 0x063F8E: allocate object from A5-0x60D0 pool via Pb_064004, link into A5-0x60BC/-0x60B8 list, and dispatch init (0x063F9C targets mid-instruction 0x0A6B22). */
#include "pb_auto.h"

int Pb_063F8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    int rc;

    r->a[7] = save_sp;                                  /* 0x063F8E movem.l d1-d2/a0-a2/a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);
    wr32(m, save_sp + 20u, r->a[4]);

    push_long(m, r, 0x00063F96u);                       /* 0x063F92 bsr.w $64004 */
    if ((rc = Pb_064004(m, r)) < 0) {
        return rc;
    }

    if (r->d[0] != 0u) {                                /* 0x063F96..0x063F98 tst.l d0 ; beq.w $63ffe */
        /* 0x063F9C jsr $a6b22.l (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00063FA2u);
        return -1;
    }

    r->d[1] = rd32(m, save_sp + 0u);                    /* 0x063FFE movem.l (a7)+, d1-d2/a0-a2/a4 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[4] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                                  /* 0x064002 rts */
    return 0;
}
