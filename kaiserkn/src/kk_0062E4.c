/* ROM 0x0062E4: update fighter anim frame via Kk_0062FC, trigger frame SFX via Kk_007B8A, advance script via Kk_0066DE preserving D6/A1/A3, and branch to 0x0061A8. */
#include "kk_auto.h"

int Kk_0062E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;

    push_long(m, r, 0x000062E8u);                                  /* 0x0062E4 jsr $62fc(pc) */
    if (Kk_0062FC(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x000062ECu);                                  /* 0x0062E8 jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) {
        return -1;
    }

    sp = r->a[7];                                                  /* 0x0062EC movem.l d6/a1/a3, -(a7) */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, r->d[6]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[3]);

    push_long(m, r, 0x000062F4u);                                  /* 0x0062F0 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x0062F4 */

    r->d[6] = rd32(m, r->a[7] + 0u);                               /* 0x0062F4 movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    r->pc = 0x000061A8u;                                           /* 0x0062F8 bra.w $61a8 */
    return 0;
}
