/* ROM 0x01C01E: run the per-object routine at +0x3A of the object A6 (every
 * register saved around the indirect call); a null slot just skips it. The
 * block then rejoins the loop check 0x01C032. */
#include "bb_auto.h"

/* Save d0-d7/a0-a6, run the handler at (a4) and restore them (the jsr ([a4])
 * at 0x01C02A with its movem.l frame). */
static int call_handler(const f3mem_t *m, f3regs_t *r, uint32_t fn, uint32_t ret)
{
    f3regs_t sv = *r;
    int i;

    for (i = 0; i < 8; i++)                    /* 0x01C026 movem.l d0-d7/a0-a6,-(a7) */
        wr32(m, r->a[7] - 60u + 4u * (uint32_t)i, r->d[i]);
    for (i = 0; i < 7; i++)
        wr32(m, r->a[7] - 28u + 4u * (uint32_t)i, r->a[i]);
    r->a[7] -= 60u;
    push_long(m, r, ret);                      /* 0x01C02A jsr ([a4]) */
    if (fn == 0x00018D64u) {
        if (Bb_018D64(m, r) < 0)
            return -1;
    } else if (fn == 0x000BD71Cu) {
        if (Bb_0BD71C(m, r) < 0)
            return -1;
    } else if (fn == 0x000BDA2Au) {
        if (Bb_0BDA2A(m, r) < 0)
            return -1;
    } else
        return -1;
    sv.sr = r->sr;
    *r = sv;                                   /* 0x01C02E movem.l (a7)+,d0-d7/a0-a6 */
    return 0;
}

int Bb_01C01E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[6] + 0x3Au, fn;

    r->a[4] = a4;                              /* 0x01C01E lea $3a(a6),a4 */
    fn = rd32(m, a4);                          /* 0x01C022 tst.l (a4) ; 0x01C024 beq 0x01C032 */
    if (fn != 0u) {
        if (call_handler(m, r, fn, 0x0001C02Eu) < 0)
            return -1;
    }
    return 0;                                  /* 0x01C032 btst #5,$1(a6) */
}
