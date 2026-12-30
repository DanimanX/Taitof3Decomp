/* ROM 0x04A0BE: find the first negative entry in the 128-slot table at A5+0x23A4 and clear its +0..+11 fields. */
#include "pb_auto.h"

int Pb_04A0BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[5] + 0x23A4u;                /* 0x04A0C2 lea.l $23a4(a5), a0 */
    uint16_t d0 = 0x007Fu;                          /* 0x04A0C6 move.w #$7f, d0 */

    push_long(m, r, r->d[0]);                       /* 0x04A0BE movem.l d0, -(a7) */

    for (;;) {
        if ((int16_t)rd16(m, a0) < 0) {             /* 0x04A0CA..0x04A0CC tst.w (a0) ; bmi.b $4a0d8 */
            wr16(m, a0 + 0u, 0u);                   /* 0x04A0D8 clr.w (a0) */
            wr16(m, a0 + 2u, 0u);                   /* 0x04A0DA clr.w $2(a0) */
            wr32(m, a0 + 4u, 0u);                   /* 0x04A0DE clr.l $4(a0) */
            wr32(m, a0 + 8u, 0u);                   /* 0x04A0E2 clr.l $8(a0) */
            break;
        }
        a0 += 0x14u;                                /* 0x04A0CE lea.l $14(a0), a0 */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x04A0D2 dbra d0, $4a0ca */
        if (d0 == 0xFFFFu) {
            break;                                  /* 0x04A0D6 bra.b $4a0e6 */
        }
    }

    r->a[0] = a0;
    r->d[0] = rd32(m, sp - 4u);                     /* 0x04A0E6 movem.l (a7)+, d0 */
    r->a[7] = sp + 4u;                              /* 0x04A0EA rts */
    return 0;
}
