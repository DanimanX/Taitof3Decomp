/* ROM 0x001D92: debug menu items: 0x001D92 toggles A5-0x1E32, 0x001D9C toggles A5-0x1E31; clear the screen. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_001D92(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x001D9Cu: goto L_001D9C;          /* the other flag */
    default: break;
    }
    wr8(m, r->a[5] - 0x1E32u, (uint8_t)~rd8(m, r->a[5] - 0x1E32u));  /* 0x001D92 not.b -$1e32(a5) */
    CALL(Kk_0025DA, 0x0025DAu, 0x001D9Au);                           /* 0x001D96 jsr $25da.w */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001D9A rts */
    r->a[7] += 4u;
    return 0;
L_001D9C:
    wr8(m, r->a[5] - 0x1E31u, (uint8_t)~rd8(m, r->a[5] - 0x1E31u));  /* 0x001D9C not.b -$1e31(a5) */
    CALL(Kk_0025DA, 0x0025DAu, 0x001DA4u);                           /* 0x001DA0 jsr $25da.w */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001DA4 rts */
    r->a[7] += 4u;
    return 0;
}
