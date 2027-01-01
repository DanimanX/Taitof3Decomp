/* ROM 0x08FDE6: enqueue three palette transfers (0x083C74, 0x083274, 0x083B34) via Pb_002E0E. */
#include "pb_auto.h"

static int enqueue_pal(const f3mem_t *m, f3regs_t *r, uint16_t count, uint16_t slot, uint32_t src, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, count);                         /* move.w #count, -(a7) */
    push_word(m, r, slot);                          /* move.w #slot, -(a7) */
    push_long(m, r, src);                           /* move.l #src, -(a7) */
    push_long(m, r, ret_pc);                        /* jsr $2e0e.l */
    if ((rc = Pb_002E0E(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* lea.l $8(a7), a7 */
    return 0;
}

int Pb_08FDE6(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    if ((rc = enqueue_pal(m, r, 0x0010u, 0x01A0u, 0x00083C74u, 0x0008FDFAu)) < 0) { /* 0x08FDE6..0x08FDFA */
        return rc;
    }
    if ((rc = enqueue_pal(m, r, 0x0010u, 0x01A1u, 0x00083274u, 0x0008FE12u)) < 0) { /* 0x08FDFE..0x08FE12 */
        return rc;
    }
    if ((rc = enqueue_pal(m, r, 0x0010u, 0x0020u, 0x00083B34u, 0x0008FE2Au)) < 0) { /* 0x08FE16..0x08FE2A */
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x08FE2E rts */
    return 0;
}
