/* ROM 0x0258A0: draw P1 (A3) and P2 (A4) win/timer HUD indicators via Kk_0258DA. */
#include "kk_auto.h"

int Kk_0258A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    r->a[7] = sp - 16u;                                            /* 0x0258A0 movem.l d3-d6,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[3]);
    wr32(m, r->a[7] + 4u, r->d[4]);
    wr32(m, r->a[7] + 8u, r->d[5]);
    wr32(m, r->a[7] + 12u, r->d[6]);

    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x60u));              /* 0x0258A4 move.w $60(a3),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a3 + 0x56u));              /* 0x0258A8 move.w $56(a3),d1 */
    r->d[2] = set_word(r->d[2], 0x00C0u);                          /* 0x0258AC move.w #$c0,d2 */
    r->d[3] = set_word(r->d[3], 0x00C8u);                          /* 0x0258B0 move.w #$c8,d3 */
    r->d[5] = set_word(r->d[5], 0x0344u);                          /* 0x0258B4 move.w #$344,d5 */
    push_long(m, r, 0x000258BCu);                                  /* 0x0258B8 jsr $258da(pc) */
    if (Kk_0258DA(m, r) < 0) {
        return -1;
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x60u));              /* 0x0258BC move.w $60(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x56u));              /* 0x0258C0 move.w $56(a4),d1 */
    r->d[2] = set_word(r->d[2], 0x0080u);                          /* 0x0258C4 move.w #$80,d2 */
    r->d[3] = set_word(r->d[3], 0x00C8u);                          /* 0x0258C8 move.w #$c8,d3 */
    r->d[5] = set_word(r->d[5], 0x0244u);                          /* 0x0258CC move.w #$244,d5 */
    push_long(m, r, 0x000258D4u);                                  /* 0x0258D0 jsr $258da(pc) */
    if (Kk_0258DA(m, r) < 0) {
        return -1;
    }

    r->d[3] = rd32(m, r->a[7] + 0u);                               /* 0x0258D4 movem.l (a7)+,d3-d6 */
    r->d[4] = rd32(m, r->a[7] + 4u);
    r->d[5] = rd32(m, r->a[7] + 8u);
    r->d[6] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                             /* 0x0258D8 rts */
    return 0;
}
