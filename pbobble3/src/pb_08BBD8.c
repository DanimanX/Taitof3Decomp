/* ROM 0x08BBD8: compute ((-0x01000000 / D0.l) & 0xFFFF0000) | (((-0x01000000 / D0.l) + 0x100) & 0xFFFF). */
#include "pb_auto.h"

int Pb_08BBD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    int32_t divisor = (int32_t)r->d[0];
    uint32_t q;

    r->a[7] = save_sp;                              /* 0x08BBD8 movem.l d1,-(a7) */
    wr32(m, save_sp, r->d[1]);

    if (divisor == 0) {
        return -1;
    }
    q = (uint32_t)((int32_t)0xFF000000 / divisor);  /* 0x08BBDC..0x08BBE4 move.l #$ff000000,d1 ; exg d0,d1 ; divs.l d1,d0 */
    r->d[0] = set_word(q, (uint16_t)(q + 0x0100u)); /* 0x08BBE8 addi.w #$100,d0 */

    r->d[1] = rd32(m, save_sp);                     /* 0x08BBEC movem.l (a7)+,d1 */
    r->a[7] = sp + 4u;                              /* 0x08BBF0 rts */
    return 0;
}
