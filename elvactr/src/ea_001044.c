/* ROM 0x001044: call routine 0x001338 and return */
#include "ea_auto.h"

static int ea_001044_body(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001048u); /* 0x001044 jsr $1338.w */
    return Ea_001338(m, r);      /* 0x001048 rts */
}

/* 0x001044 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_001044(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_001044_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
