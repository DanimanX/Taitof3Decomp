/* ROM 0x0174FE: find and clear the first inactive record in a backward scan.
 * Fixed (Codewhale, stack check): added the missing movem.l prologue save below SP (and the matching rts/stack accounting).
 */

#include "bb_auto.h"

static int s_0174FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] + 0x10u; /* 0x0174FE movem */
    uint32_t record = rd32(m, sp + 0xCu); /* 0x017502 */
    uint16_t count = rd16(m, sp + 8u); /* 0x017506 */
    uint16_t stride = rd16(m, sp + 0xAu); /* 0x01750A */
    record += (int16_t)((uint32_t)stride * count - stride); /* 0x01750E-0x017514 */

    do {
        if (!(rd8(m, record) & 0x80u)) { /* 0x017518-0x01751C */
            wr8(m, record, 0u); /* 0x01751E */
            wr8(m, record + 1u, 0u); /* 0x017522 */
            wr8(m, record + 2u, 0u); /* 0x017528 */
            wr8(m, record + 3u, 0u); /* 0x01752E */
            wr8(m, record + 0xFu, 0u); /* 0x017534 */
            wr32(m, sp + 4u, record); /* 0x01753A-0x01753E */
            break;
        }
        record -= (int16_t)stride; /* 0x017540 */
    } while (count-- != 0); /* 0x017542 */
    r->a[7] = sp + 4u; /* 0x017546-0x01754A */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d0-d2/a0 at entry (movem.l d0-d2/a0,-(a7))
 * and pops it before the rts; the body is s_0174FE (unchanged translation). */
int Bb_0174FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    int rc;

    r->a[7] = sp0 - 0x10u;                    /* movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[1]);
    wr32(m, r->a[7] + 0x08u, r->d[2]);
    wr32(m, r->a[7] + 0x0Cu, r->a[0]);
    rc = s_0174FE(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
