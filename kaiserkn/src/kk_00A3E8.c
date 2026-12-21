/* ROM 0x00A3E8: pause/service poll: kick the watchdog (0x4A0000), read the
 * input word at 0x4A0001; while bit 1 of 0x4A0002 is clear, run the task
 * scheduler or spin on bits 4/5 of 0x4A0002; finally clear A5-0x7EEF.
 *
 * inj.py 00A3E8 P_play2500 000276 N=20 F3_PORTS=1 F3_NOIRQ=1 F3_POKE8=408111=01
 *        "F3_INJECT_REGS=D0=00001234|FFFF0000|0000ABCD"   (ports are MMIO) */
#include "kk_auto.h"

int Kk_00A3E8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t in;

    /* 0x00A3E8 move.w d0,$4a0000 (watchdog kick; write-only, the harness
       keeps the input image, so it is not modelled) */
    in = (uint16_t)((rd8(m, 0x4A0001u) << 8) | rd8(m, 0x4A0002u));   /* 0x00A3EE move.w $4a0001,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | in;
    if (!(in & 0x0002u)) {                                            /* 0x00A3F4 btst #1,d0 ; bne $a436 */
        /* 0x00A3FA..0x00A434: input held: jsr+jmp $a46 (scheduler) or
           debounce on bits 4/5 of 0x4A0002 and loop back to 0x00A3E8
           (no capture reaches it yet, not counted) */
        return -1;
    }
    wr8(m, a5 - 0x7EEFu, 0u);                                         /* 0x00A436 clr.b -$7eef(a5) */
    r->a[7] += 4u;                                                    /* 0x00A43A rts */
    return 0;
}
