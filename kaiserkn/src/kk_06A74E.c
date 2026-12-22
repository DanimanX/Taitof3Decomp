/* ROM 0x06A74E: task: fade the palettes of the letter scene. ROM 0x06A776: play the fade list 0x06A9AA. */
#include "kk_auto.h"

/* jsr: push the return address, run the callee */
static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return fn(m, r);
}

/* jsr to a routine that can yield inside: r->pc is 0xA86 afterwards when it did */
static int enter(const f3mem_t *m, f3regs_t *r, uint32_t ret, uint32_t entry, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    r->pc = entry;
    return fn(m, r);
}

/* ROM 0x000CFE: free the current task slot and leave to the scheduler. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x0040E162u);                                 /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                      /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                            /* 0x000D08 bra.w $a92 */
    return 0;
}

int Kk_06A74E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x06A74Eu: goto L_06A74E;
    case 0x06A772u: goto L_06A772;
    case 0x06A776u: goto L_06A776;
    case 0x06A77Eu: goto L_06A77E;
    default: return -1;
    }

L_06A74E:
    if (enter(m, r, 0x0006A752u, 0x0006A946u, Kk_06A8DC) < 0) return -1; /* 0x06A74E jsr $6a946(pc) */
    r->a[0] = a5 + 0x6A52u;                                         /* 0x06A752 lea.l $6a52(a5), a0 */
    wr16(m, r->a[0], 0x03A0u);                                      /* 0x06A756 move.w #$3a0, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], 0x03C0u);                                      /* 0x06A75A move.w #$3c0, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], 0x03E0u);                                      /* 0x06A75E move.w #$3e0, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], 0x0400u);                                      /* 0x06A762 move.w #$400, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], 0x1C00u);                                      /* 0x06A766 move.w #$1c00, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], 0x1C20u);                                      /* 0x06A76A move.w #$1c20, (a0)+ */
    r->a[0] += 2u;
    if (enter(m, r, 0x0006A772u, 0x0006A7D0u, Kk_06A7D0) < 0) return -1; /* 0x06A76E jsr $6a7d0(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06A772:
    return call(m, r, 0x0006A776u, sKk_000CFE);                     /* 0x06A772 jsr $cfe.w */
L_06A776:
    r->a[0] = 0x0006A9AAu;                                          /* 0x06A776 lea.l $6a9aa(pc), a0 */
    if (enter(m, r, 0x0006A77Eu, 0x0006A782u, Kk_06A782) < 0) return -1; /* 0x06A77A jsr $6a782(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06A77E:
    return call(m, r, 0x0006A782u, sKk_000CFE);                     /* 0x06A77E jsr $cfe.w */
}
