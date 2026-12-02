/* ROM 0x005FA6: when A5-0x326B == 2, increment the 16-bit counter pointed to
 * by SP+4 (saturating before wrap at 0xFFFF). d0 is saved and restored. */
#include "bb_auto.h"

int Bb_005FA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d0 = r->d[0];

    wr32(m, sp - 4u, sv_d0);                   /* 0x005FA6 move.l d0,-(a7) */
    r->a[7] = sp - 4u;

    if (rd8(m, a5 - 0x326Bu) == 2u) {          /* 0x005FA8-0x005FAE */
        uint32_t ptr = rd32(m, sp + 4u);       /* 0x005FB0 move.w ([$8,a7]),d0 */
        uint16_t v = rd16(m, ptr);

        if (v != 0xFFFFu) {                    /* 0x005FB6-0x005FBA addi.w #1,d0 ; bcs */
            wr16(m, ptr, (uint16_t)(v + 1u));  /* 0x005FBC move.w d0,([$8,a7]) */
        }
    }

    r->d[0] = sv_d0;                           /* 0x005FC2 move.l (a7)+,d0 */
    r->a[7] = sp + 4u;                         /* 0x005FC4 rts */
    return 0;
}
