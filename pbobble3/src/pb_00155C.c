/* ROM 0x00155C: IRQ2 VBlank handler; flag VBlank wait at A5-0x61C, poll A5-0x61B up to 0x501 times, and tail-jump via 0x00158E to scheduler Pb_0013BE. */
#include "pb_auto.h"

int Pb_00155C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cnt;

    wr8(m, a5 - 0x061Cu, 0xFFu);                    /* 0x00155C st.b -$61c(a5) */
    wr8(m, a5 - 0x061Bu, 0x00u);                    /* 0x001560 sf.b -$61b(a5) */

    push_long(m, r, r->d[0]);                       /* 0x001564 movem.l d0, -(a7) */
    cnt = 0x0500u;                                  /* 0x001568 move.w #$500, d0 */
    for (;;) {                                      /* 0x00156C..0x001570 tst.b -$61b(a5) ; dbne d0, $156c */
        if (rd8(m, a5 - 0x061Bu) != 0u) {
            break;                                  /* 0x001570 early exit via IRQ3 (no capture reaches it yet, not counted) */
        }
        cnt = (uint16_t)(cnt - 1u);
        if (cnt == 0xFFFFu) {
            break;
        }
    }
    r->d[0] = rd32(m, r->a[7]);                     /* 0x001574 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    /* 0x001578 bra.w $158e -> 0x00158E jmp $13be.l */
    return Pb_0013BE(m, r);
}
