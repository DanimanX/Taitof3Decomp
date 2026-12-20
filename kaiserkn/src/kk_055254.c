/* ROM 0x055254: enter shared task animation loop at 0x055310 with table 0x055274, count 10. */
#include "kk_auto.h"

int Kk_055254(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a1, sp;
    uint16_t d0w;

    if (r->pc != 0x055254u) {
        return -1;
    }

    a0 = 0x00055274u;                                           /* 0x055254 lea.l $55274(pc),a0 */
    r->a[0] = a0;
    d0w = 0u;
    r->d[0] = set_word(r->d[0], d0w);                           /* 0x055258 clr.w d0 */
    r->d[1] = set_word(r->d[1], 0u);                            /* 0x05525A clr.w d1 */
    r->d[2] = set_word(r->d[2], 0x000Au);                       /* 0x05525C move.w #$a,d2 */
    /* 0x055260 bra.w $55310 */

    /* 0x055310: shared frame-step loop body (only table index 0 is reached from 0x055254). */
    a1 = rd32(m, a0 + (uint32_t)(int16_t)d0w);                  /* 0x055310 movea.l (a0,d0.w),a1 */
    r->a[1] = a1;

    sp = r->a[7] - 16u;                                         /* 0x055314 movem.l d0-d2/a0,-(a7) */
    r->a[7] = sp;
    wr32(m, sp + 0u,  r->d[0]);
    wr32(m, sp + 4u,  r->d[1]);
    wr32(m, sp + 8u,  r->d[2]);
    wr32(m, sp + 12u, r->a[0]);

    push_long(m, r, 0x05531Au);                                 /* 0x055318 jsr (a1) */
    switch (a1) {
    case 0x0005515Eu: Kk_05515E(m, r); break;
    default: return -1;                                         /* (no capture reaches it yet, not counted) */
    }

    r->d[0] = rd32(m, sp + 0u);                                 /* 0x05531A movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[7] = sp + 16u;

    push_word(m, r, 1u);                                        /* 0x05531E move.w #$1,-(a7) */
    push_long(m, r, 0x055326u);                                 /* 0x055322 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
