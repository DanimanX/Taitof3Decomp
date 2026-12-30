/* ROM 0x0989CE: reset task/object tables, clear mode flags, and register task 0 handler 0x098A0C. */
#include "pb_auto.h"

/* ROM 0x08A516: reset sorted-sprite queue count A5+0xA0C. */
static int sub_08A516(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x0A0Cu, 0u);                 /* 0x08A516 clr.w $a0c(a5) */
    r->a[7] += 4u;                                  /* 0x08A51A rts */
    return 0;
}

int Pb_0989CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    wr8(m, a5 + 0x30D4u, 0x00u);                    /* 0x0989CE sf.b $30d4(a5) */

    push_long(m, r, 0x000989D8u);                   /* 0x0989D2 jsr $8a62a.l */
    rc = Pb_08A62A(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x000989DEu);                   /* 0x0989D8 jsr $8a480.l */
    rc = Pb_08A480(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x000989E4u);                   /* 0x0989DE jsr $8a516.l */
    rc = sub_08A516(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[0] = 0u;                                   /* 0x0989E4 moveq #$0, d0 */
    r->a[0] = 0x00098A0Cu;                          /* 0x0989E6 lea.l $98a0c.l, a0 */
    push_long(m, r, 0x000989F2u);                   /* 0x0989EC jsr $8a648.l */
    rc = Pb_08A648(m, r);
    if (rc < 0) {
        return rc;
    }

    wr16(m, a5 - 0x03F6u, 0xFFFFu);                 /* 0x0989F2 move.w #$ffff, -$3f6(a5) */
    wr16(m, a5 + 0x30D2u, 0u);                      /* 0x0989F8 clr.w $30d2(a5) */
    r->a[7] += 4u;                                  /* 0x0989FC rts */
    return 0;
}
