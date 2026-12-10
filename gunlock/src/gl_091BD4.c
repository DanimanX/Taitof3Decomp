/* ROM 0x091BD4: per-object 16-byte sub-timer block at A4+0x80: for 6 entries (dbra from 5),
 * if the state word is non-negative add 0x8000 to the two long counters at +4/+8, clamp each
 * low word back to 0 when it exceeds 5, and tick down the word at +2 when non-zero. */
#include "gl_auto.h"

int Gl_091BD4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a3 = r->a[4] + 0x80u;      /* 0x091BD4 lea.l $80(a4),a3 */
    int32_t d0 = 5;                     /* 0x091BD8 move.w #$5,d0 */
    int16_t v;

    for (;;) {
        /* 0x091BDC tst.w (a3) ; 0x091BDE bmi.b 0x091C12 */
        v = (int16_t)rd16(m, a3);
        if (v >= 0) {
            /* 0x091BE0 addi.l #$8000,$4(a3) */
            wr32(m, a3 + 4u, rd32(m, a3 + 4u) + 0x8000u);
            /* 0x091BE8 addi.l #$8000,$8(a3) */
            wr32(m, a3 + 8u, rd32(m, a3 + 8u) + 0x8000u);

            /* 0x091BF0 cmpi.w #$5,$4(a3) ; 0x091BF6 ble.b 0x091BFC */
            if ((int16_t)rd16(m, a3 + 4u) > 5)
                wr16(m, a3 + 4u, 0u);   /* 0x091BF8 clr.w $4(a3) */

            /* 0x091BFC cmpi.w #$5,$8(a3) ; 0x091C02 ble.b 0x091C08 */
            if ((int16_t)rd16(m, a3 + 8u) > 5)
                wr16(m, a3 + 8u, 0u);   /* 0x091C04 clr.w $8(a3) */

            /* 0x091C08 tst.w $2(a3) ; 0x091C0C beq.b 0x091C12 */
            v = (int16_t)rd16(m, a3 + 2u);
            if (v != 0)
                wr16(m, a3 + 2u, (uint16_t)(v - 1)); /* 0x091C0E subq.w #$1,$2(a3) */
        }

        /* 0x091C12 lea.l $10(a3),a3 ; 0x091C16 dbra d0,0x091BDC */
        a3 += 0x10u;
        d0--;
        if (d0 == -1) break;            /* dbra: 6 passes total (5,4,3,2,1,0) */
    }

    r->a[3] = a3;
    r->d[0] = (uint32_t)d0;             /* -1 on exit */
    r->a[7] = sp + 4u;                  /* 0x091C1A rts pops the caller's PC */
    return 0;
}
