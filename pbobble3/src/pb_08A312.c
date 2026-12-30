/* ROM 0x08A312: find first negative slot header in 128-entry table A5+0x2418 and clear its first 12 bytes. */
#include "pb_auto.h"

int Pb_08A312(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x2418u;                    /* 0x08A316 lea.l $2418(a5), a0 */
    uint16_t d0w = 0x007Fu;                        /* 0x08A31A move.w #$7f, d0 */

    push_long(m, r, r->d[0]);                      /* 0x08A312 movem.l d0, -(a7) */

    for (;;) {
        if ((int16_t)rd16(m, a0) < 0) {            /* 0x08A31E..0x08A320 tst.w (a0) ; bmi.b $8a32c */
            wr16(m, a0 + 0u, 0u);                  /* 0x08A32C clr.w (a0) */
            wr16(m, a0 + 2u, 0u);                  /* 0x08A32E clr.w $2(a0) */
            wr32(m, a0 + 4u, 0u);                  /* 0x08A332 clr.l $4(a0) */
            wr32(m, a0 + 8u, 0u);                  /* 0x08A336 clr.l $8(a0) */
            break;
        }
        a0 += 0x14u;                               /* 0x08A322 lea.l $14(a0), a0 */
        if (d0w-- == 0u) {                         /* 0x08A326 dbra d0, $8a31e */
            break;                                 /* 0x08A32A bra.b $8a33a */
        }
    }

    r->a[0] = a0;
    r->d[0] = rd32(m, r->a[7]);                    /* 0x08A33A movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x08A33E rts */
    return 0;
}
