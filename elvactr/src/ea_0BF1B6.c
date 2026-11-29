/* ROM 0x0BF1B6: copy word from A4+0x66 to A4+0x68, subtract 0x2E, store at A4+0xA4 */
#include "ea_auto.h"

int Ea_0BF1B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t v;

    v = rd16(m, a4 + 0x0066u);               /* 0x0BF1B6 move.w $66(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;    /* update D0 low word */
    wr16(m, a4 + 0x0068u, v);                 /* 0x0BF1BA move.w d0, $68(a4) */

    v = (uint16_t)(v - 0x2Eu);                /* 0x0BF1BE subi.w #$2e, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;    /* update D0 low word */
    wr16(m, a4 + 0x00A4u, v);                 /* 0x0BF1C2 move.w d0, $a4(a4) */

    r->a[7] = sp + 4u;                        /* rts pops return address */
    return 0;
}
