/* ROM 0x000400: Reset vector entry; mask interrupts, set A5 = 0x408000, initialize F3 I/O/system/scroll registers, set A4 = 0x00048A, and jump to RAM test 0x0005D8. */
#include "pb_auto.h"

int Pb_000400(const f3mem_t *m, f3regs_t *r)
{
    r->sr |= 0x0700u;                               /* 0x000400 ori.w #$700, sr */
    r->a[5] = 0x00408000u;                          /* 0x000404 lea.l $408000.l, a5 */

    wr8(m, 0x004A0000u, 0x00u);                     /* 0x00040A move.b #$0, $4a0000.l */
    wr8(m, 0x004A0006u, 0x00u);                     /* 0x000412 move.b #$0, $4a0006.l */
    wr8(m, 0x004A0016u, 0xFFu);                     /* 0x00041A move.b #$ff, $4a0016.l */
    wr8(m, 0x004A0004u, 0x00u);                     /* 0x000422 move.b #$0, $4a0004.l */
    wr8(m, 0x004A0014u, 0x00u);                     /* 0x00042A move.b #$0, $4a0014.l */
    wr16(m, 0x004C0000u, 0x278Bu);                  /* 0x000432 move.w #$278b, $4c0000.l */
    wr16(m, 0x0066001Eu, 0x0000u);                  /* 0x00043A move.w #$0, $66001e.l */

    r->d[0] = 0u;                                   /* 0x000442 moveq #$0, d0 */
    wr16(m, 0x00660000u, 0x0000u);                  /* 0x000444 move.w d0, $660000.l */
    wr16(m, 0x00660002u, 0x0000u);                  /* 0x00044A move.w d0, $660002.l */
    wr16(m, 0x00660004u, 0x0000u);                  /* 0x000450 move.w d0, $660004.l */
    wr16(m, 0x00660006u, 0x0000u);                  /* 0x000456 move.w d0, $660006.l */
    wr16(m, 0x00660008u, 0x0000u);                  /* 0x00045C move.w d0, $660008.l */
    wr16(m, 0x0066000Au, 0x0000u);                  /* 0x000462 move.w d0, $66000a.l */
    wr16(m, 0x0066000Cu, 0x0000u);                  /* 0x000468 move.w d0, $66000c.l */
    wr16(m, 0x0066000Eu, 0x0000u);                  /* 0x00046E move.w d0, $66000e.l */
    wr16(m, 0x00660018u, 0x0000u);                  /* 0x000474 move.w d0, $660018.l */
    wr16(m, 0x0066001Au, 0x0000u);                  /* 0x00047A move.w d0, $66001a.l */

    r->a[4] = 0x0000048Au;                          /* 0x000480 lea.l $48a(pc), a4 */
    /* 0x000484 jmp $5d8.l (capture stops at 0x0005D8 with F3_EXIT=0005D8 F3_INJECT_ABORT=1; SP stays at entry SP). */
    return 0;
}
