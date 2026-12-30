/* ROM 0x00048A: clear all 128 KiB of Work RAM (0x400000..0x41FFFF), reset playfield scroll registers 0x660018/0x66001A/0x66001E, and tail-call Pb_0044D0 with A6 = 0x0004C0. */
#include "pb_auto.h"

int Pb_00048A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;

    for (a0 = 0x00400000u; a0 < 0x00420000u; a0 += 4u) { /* 0x00048A..0x00049E clear 0x20000 bytes */
        wr32(m, a0, 0u);                            /* 0x00049A move.l d1, (a0)+ */
    }
    r->a[0] = a0;
    r->d[0] = 0u;                                   /* 0x00049C subq.l #$1, d0 -> 0 */
    r->d[1] = 0u;                                   /* 0x000498 moveq #$0, d1 */

    wr16(m, 0x0066001Eu, 0x0000u);                  /* 0x0004A0 move.w #$0, $66001e.l */
    wr16(m, 0x00660018u, 0x0029u);                  /* 0x0004A8 move.w #$29, $660018.l */
    wr16(m, 0x0066001Au, 0x0018u);                  /* 0x0004B0 move.w #$18, $66001a.l */

    r->a[6] = 0x000004C0u;                          /* 0x0004B8 lea.l $4c0(pc), a6 */
    /* Capture stops at 0x0004C0 (F3_EXIT=0004C0 F3_INJECT_ABORT=1); Pb_0044D0 returns via jmp (a0). */
    return Pb_0044D0(m, r);                         /* 0x0004BC jmp $44d0.w */
}
