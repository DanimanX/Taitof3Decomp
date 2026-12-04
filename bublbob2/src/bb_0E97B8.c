/* ROM 0x0E97B8: replace the trace bits of the saved SR at A6+4 with the
 * low two bits of the argument. */
#include "bb_auto.h"

int Bb_0E97B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame = r->a[6];
    uint16_t bits = rd16(m, frame + 12u);     /* 0x0E97B8 */
    uint16_t status;

    bits &= 3u;                               /* 0x0E97BC */
    bits = (uint16_t)(bits << 14);             /* 0x0E97C0 ror.w #2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | bits;
    status = rd16(m, frame + 4u) & 0x3FFFu;   /* 0x0E97C2 */
    wr16(m, frame + 4u, status);
    status |= bits;                           /* 0x0E97C8 */
    wr16(m, frame + 4u, status);
    r->sr = (uint16_t)((r->sr & ~0x0Fu) | ((status >> 15) << 3) | (status == 0u ? 4u : 0u));
    r->a[7] += 4u;                            /* 0x0E97CC rts */
    return 0;
}
