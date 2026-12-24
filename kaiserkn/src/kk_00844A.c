/* ROM 0x00844A: thunk (jmp $9412): return from a menu item - drop the frame, redraw the
 * service menu from item 0, then wait one frame. */
#include "kk_auto.h"

/* ROM 0x009412: latch the inputs, unwind the frame and redraw the menu (0x009288). */
static int sKk_009412(const f3mem_t *m, f3regs_t *r)
{
    int i;

    wr8(m, r->a[5] + 0x138Au, rd8(m, r->a[5] + 0x138Bu));       /* 0x009412 */
    r->a[7] = r->a[6];                                          /* 0x009418 unlk a6 */
    r->a[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);             /* 0x00941A */
    for (i = 2; i <= 7; i++) {                                  /* 0x00941C movem.l (a7)+ */
        r->d[i] = rd32(m, r->a[7]); r->a[7] += 4u;
    }
    for (i = 0; i <= 2; i++) {
        r->a[i] = rd32(m, r->a[7]); r->a[7] += 4u;
    }
    r->pc = 0x009288u;                                          /* 0x009420 bra.w $9288 (skips the moveq) */
    return Kk_009264(m, r);
}

int Kk_00844A(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x009412u) return sKk_009412(m, r);
    return sKk_009412(m, r);                                    /* 0x00844A jmp $9412(pc) */
}
