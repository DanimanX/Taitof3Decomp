/* ROM 0x00D716: entry of the electric hit 0x00D71C that clears bit 7 of A2+3 first. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00D716(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0x7Fu);              /* 0x00D716 bclr.b #$7, $3(a2) */
    r->pc = 0x00D71Cu; return Kk_00D71C(m, r);
}
