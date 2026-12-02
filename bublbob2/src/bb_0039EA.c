/* ROM 0x0039EA: copy a counted record table from src (SP+8) to dst (SP+4).
 * Reads count word d0, writes d0, then copies d0+1 10-byte records.
 * d0/a0-a1 are saved and restored. */
#include "bb_auto.h"

int Bb_0039EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], sv_a1 = r->a[1];
    uint32_t a0 = rd32(m, sp + 8u);            /* 0x0039EE movea.l $14(a7),a0 */
    uint32_t a1 = rd32(m, sp + 4u);            /* 0x0039F2 movea.l $10(a7),a1 */
    uint16_t d0;

    wr32(m, sp - 12u, sv_d0);                  /* 0x0039EA movem.l d0/a0-a1,-(a7) */
    wr32(m, sp - 8u, sv_a0);
    wr32(m, sp - 4u, sv_a1);
    r->a[7] = sp - 12u;

    d0 = rd16(m, a0);                          /* 0x0039F6 move.w (a0)+,d0 */
    a0 += 2u;
    wr16(m, a1, d0);                           /* 0x0039F8 move.w d0,(a1)+ */
    a1 += 2u;

    do {                                       /* 0x0039FA-0x003A00 */
        wr16(m, a1, rd16(m, a0)); a0 += 2u; a1 += 2u;
        wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;
        wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;
    } while (d0-- != 0u);

    r->d[0] = sv_d0;                           /* 0x003A04 movem.l (a7)+,d0/a0-a1 */
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[7] = sp + 4u;                         /* 0x003A08 rts */
    return 0;
}
