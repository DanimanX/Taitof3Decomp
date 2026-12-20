/* ROM 0x05690E: region-gated (ROM 0x1FFFFE == 2) task entry; if A5[-0x7EF5] != 0 or ROM 0x1FFFFE != 2 (0x0003 on this ROM), exit task via 0x0568D0 (jsr 0x000CFE). */
#include "kk_auto.h"

int Kk_05690E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x7EF5u) != 0u || rd16(m, 0x001FFFFEu) != 0x0002u) { /* 0x05690E..0x05691E tst.b -$7ef5(a5) ; bne.w $568d0 ; cmpi.w #$2, $1ffffe.l ; bne.w $568d0 */
        push_long(m, r, 0x000568D4u);                                    /* 0x0568D0 jsr $cfe.w */
        r->pc = 0x00000CFEu;
        return 0;
    }

    /* 0x056922..0x056926 (no capture reaches it yet, not counted: ROM 0x1FFFFE is 0x0003) */
    r->a[0] = 0x0005692Au;
    r->pc = 0x0005637Cu;
    return Kk_05637C(m, r);
}
