/* ROM 0x001006: frame-handshake prologue of the VBlank (level-2 autovector)
 * interrupt handler.  It raises the "IRQ2 serviced" byte at A5-0x7EB8
 * (0x400148), clears its partner byte at A5-0x7EB7 (0x400149) and spins
 * (bounded by D0.w = 0x400) until the level-3 handler at 0x001026 sets that
 * partner byte again, then tail-jumps into the task switcher at 0x0017D8:
 *
 *   001006  50ed 8148   st.b   -$7eb8(a5)   ; 0x400148 = 0xFF
 *   00100A  51ed 8149   sf.b   -$7eb7(a5)   ; 0x400149 = 0x00
 *   00100E  48e7 8000   movem.l d0,-(a7)
 *   001012  303c 0400   move.w #$400,d0
 *   001016  4a2d 8149   tst.b  -$7eb7(a5)   ; 0x001026 sets this byte when it runs
 *   00101A  56c8 fffa   dbne   d0,$1016      ; at most 0x401 decrements
 *   00101E  4cdf 0001   movem.l (a7)+,d0
 *   001022  6000 0014   bra.w  $1038        ; 001038: 4ef9 0000 17d8 = jmp $0017D8
 *
 * DBcc with NE leaves the loop as soon as the byte is non-zero; otherwise it
 * decrements D0.w and branches back until D0.w would go to 0xFFFF.  D0 is
 * saved and restored, so the spin leaves no trace in the registers.
 *
 * The ROM executes no rts here: it jumps to 0x0017D8, which is the capture's
 * post PC, with SP still at the entry value (0x41B22C).  We stop at the jump
 * and leave A7 at the entry SP, exactly as the ROM is observed to. */
#include "ea_auto.h"

int Ea_001006(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint16_t n;

    wr8(m, a5 - 0x7EB8u, 0xFFu);                   /* 0x001006 st.b -$7eb8(a5) */
    wr8(m, a5 - 0x7EB7u, 0x00u);                   /* 0x00100A sf.b -$7eb7(a5) */

    /* 0x00100E movem.l d0,-(a7) */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], d0);

    n = 0x0400u;                                   /* 0x001012 move.w #$400,d0 */
    for (;;) {                                     /* 0x001016 tst.b -$7eb7(a5) */
        if (rd8(m, a5 - 0x7EB7u) != 0u)            /* 0x00101A dbne d0,$1016 */
            break;                                 /* NE true: fall out of the loop */
        n = (uint16_t)(n - 1u);
        if (n == 0xFFFFu)
            break;                                 /* D0.w expired: fall through */
    }

    /* 0x00101E movem.l (a7)+,d0 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] = sp;

    /* 0x001022 bra.w $1038 -> 0x001038 jmp $0017D8: tail-jump, no rts; the
     * capture ends at 0x0017D8 with SP = entry SP, so we return here. */
    return 0;
}
