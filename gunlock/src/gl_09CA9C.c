/* ROM 0x09CA9C: initialise the 4-word block at A5+0x6918 (0x40E918). */
#include "gl_auto.h"

int Gl_09CA9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] + 0x6918u;                /* 0x09CA9C lea.l $6918(a5),a0 */

    wr16(m, a0, 0u);                                /* 0x09CAA0 clr.w (a0)+ */
    a0 += 2u;
    wr16(m, a0, 0x0800u);                           /* 0x09CAA2 move.w #$800,(a0)+ */
    a0 += 2u;
    wr16(m, a0, 0x0800u);                           /* 0x09CAA6 move.w #$800,(a0)+ */
    a0 += 2u;
    wr16(m, a0, 0x0100u);                           /* 0x09CAAA move.w #$100,(a0)+ */
    a0 += 2u;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x09CAAE rts */
    return 0;
}
