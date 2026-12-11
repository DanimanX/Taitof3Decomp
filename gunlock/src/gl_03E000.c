/* ROM 0x03E000: tail of spawner 0x03DFB8; if N=0 keep spawning (A4+0x34=3, state=0x03DFB8), else advance to 0x03E01A and clear A4+0x00 when A4+0x64==0. */
#include "gl_auto.h"

int Gl_03E000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((r->sr & 8u) == 0u) {                             /* 0x03E000 bmi.b $3e012 */
        wr16(m, a4 + 0x34u, 3u);                          /* 0x03E002 move.w #$3, $34(a4) */
        wr32(m, a4 + 0x04u, 0x0003DFB8u);                 /* 0x03E008 move.l #$3dfb8, $4(a4) */
        r->a[7] += 4u;                                    /* 0x03E010 rts */
        return 0;
    }

    wr32(m, a4 + 0x04u, 0x0003E01Au);                     /* 0x03E012 move.l #$3e01a, $4(a4) */
    if (rd16(m, a4 + 0x64u) == 0u)                        /* 0x03E01A..0x03E01E tst.w $64(a4) ; beq.b $3e022 */
        wr16(m, a4, 0u);                                  /* 0x03E022 clr.w (a4) */
    r->a[7] += 4u;                                        /* 0x03E020 / 0x03E024 rts */
    return 0;
}
