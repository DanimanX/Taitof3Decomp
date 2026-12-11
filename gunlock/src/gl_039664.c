/* ROM 0x039664: zero enemy/object Work RAM buffer 0x413008..0x41DE07 */
#include "gl_auto.h"

int Gl_039664(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00413008u;                          /* 0x039666 lea.l $413008.l,a0 */
    uint32_t a1 = 0x0041DE08u;                          /* 0x03966C lea.l $41de08.l,a1 */

    r->d[0] = 0u;                                       /* 0x039664 moveq #0,d0 */
    do {
        wr32(m, a0, 0u);                                /* 0x039672 move.l d0,(a0)+ */
        a0 += 4u;
    } while (a0 < a1);                                  /* 0x039674..0x039676 cmpa.l a1,a0; bcs.b $39672 */

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                      /* 0x039678 rts */
    return 0;
}
