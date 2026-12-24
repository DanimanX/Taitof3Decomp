/* ROM 0x04EB98: animate walker wave-step timer (A2); flip direction every 32 ticks, cycle sprite phase via 0x04EBF0 table, switch to 0x04EBD0 at 0x60, and draw via 0x04EC56. */
#include "kk_auto.h"

int Kk_04EB98(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w, w;

    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04EB98..0x04EB9E btst.b #0,$13a9(a5) ; bne $4ec56 */
        /* 0x04EC56 */
        return Kk_04EC56(m, r);
    }

    d0w = rd16(m, a2) & 0x001Fu;                                   /* 0x04EBA2..0x04EBA4 move.w (a2),d0 ; andi.w #$1f,d0 */
    if (d0w == 0u) {                                               /* 0x04EBA8 bne.b $4ebae */
        wr8(m, a2 + 0x0Au, (uint8_t)~rd8(m, a2 + 0x0Au));          /* 0x04EBAA not.b $a(a2) */
    }
    d0w >>= 2;                                                     /* 0x04EBAE lsr.w #2,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a2 + 2u, rd16(m, 0x0004EBF0u + (uint32_t)d0w * 2u));   /* 0x04EBB0 move.w $4ebf0(pc,d0.w),$2(a2) */

    w = (uint16_t)(rd16(m, a2) + 1u);                              /* 0x04EBBA addq.w #1,(a2) */
    wr16(m, a2, w);
    if (w < 0x0060u) {                                             /* 0x04EBBC..0x04EBC0 cmpi.w #$60,(a2) ; bcs.w $4ec56 */
        return Kk_04EC56(m, r);
    }

    /* 0x04EBC4 (not run in this copy, not counted here: validated in another file) */
    wr32(m, a2 - 0x0Cu, 0x0004EBD0u);
    /* Fall through into 0x04EBD0: $13a9(a5) bit 0 is 0; subq.w #1,(a2) -> 0x16 (bpl -> 0x04EC56). */
    wr16(m, a2, 0x0016u);
    return Kk_04EC56(m, r);
}
