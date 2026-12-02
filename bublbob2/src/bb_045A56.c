/* ROM 0x045A56: initialize demo playback state: reset frame counter A5+0x20C2,
 * store recording pointer arg (SP+4) at A5+0x494, point input pointers at
 * A5+0x21DA/0x21DB (0x40A1DA/0x40A1DB), and zero 0xE10 words at A5+0x4A2. */
#include "bb_auto.h"

int Bb_045A56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv0 = r->d[0], sva0 = r->a[0];
    uint32_t a0;
    int i;

    wr32(m, sp - 8u, sv0); wr32(m, sp - 4u, sva0); /* 0x045A56 movem.l d0/a0,-(a7) */
    wr16(m, a5 + 0x20C2u, 0u);                     /* 0x045A5A */
    wr32(m, a5 + 0x0494u, rd32(m, sp + 4u));        /* 0x045A60 move.l $c(a7),$494(a5) */
    wr32(m, a5 - 0x7910u, 0x0040A1DAu);             /* 0x045A66 */
    wr32(m, a5 - 0x790Cu, 0x0040A1DBu);             /* 0x045A6E */
    wr32(m, a5 - 0x78FCu, 0x0040A1DAu);             /* 0x045A76 */
    wr32(m, a5 - 0x78F8u, 0x0040A1DBu);             /* 0x045A7E */
    a0 = a5 + 0x04A2u;                              /* 0x045A86 */
    for (i = 0; i <= 0x0E0F; i++) {                 /* 0x045A8A-0x045A92 */
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    r->d[0] = sv0; r->a[0] = sva0;                  /* 0x045A96 movem.l (a7)+,d0/a0 */
    r->a[7] = sp + 4u;                              /* 0x045A9A rts */
    return 0;
}
