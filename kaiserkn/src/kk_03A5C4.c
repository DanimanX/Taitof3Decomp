/* ROM 0x03A5C4: pop return addr to A4, set D0=0x2E, and call Kk_02A96A (yields 1 frame via jsr $A86). */
#include "kk_auto.h"

/* ROM 0x03A5DA: pop return addr to A4, add 0x2D to D0.w, call Kk_02A96A (yields via jsr $A86). */
static int kk_03A5DA(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03A5DA  movea.l (a7)+, a4 */
    r->a[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A5DC  addi.w #$2d, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x2Du));
    /* 0x03A5E0  jsr $2a96a.l */
    push_long(m, r, 0x0003A5E6u);
    r->pc = 0x02A96Au;
    return Kk_02A96A(m, r);
    /* 0x03A5E6 moveq #$0, d0; 0x03A5E8 jmp (a4) (not run in this copy, not counted here: validated in another file) */
}

int Kk_03A5C4(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03A5C4  moveq #$1, d0 */
    r->d[0] = 1u;
    /* 0x03A5C6  bra.b $3a5da */
    return kk_03A5DA(m, r);
}
