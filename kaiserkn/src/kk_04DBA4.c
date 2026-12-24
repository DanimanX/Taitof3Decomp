/* ROM 0x04DBA4: shared routine (was private in 25 files) */
#include "kk_auto.h"

/* ROM 0x04DBA4: project the position and look up the sprite code for this frame. */
int Kk_04DBA4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0004DBA8u);                        /* 0x04DBA4 jsr */
    int rc = Kk_04DC16(m, r);
    if (rc < 0) return rc;
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 4u)); /* 0x04DBA8 move.w */
    r->d[0] = rd8(m, r->a[6] + (int16_t)r->d[1]);        /* 0x04DBAC, 0x04DBAE moveq / move.b */
    r->d[0] = (uint16_t)(r->d[0] + rd16(m, r->a[6] + 6u)); /* 0x04DBB2 add.w */
    return Kk_04DBB6(m, r);
}
