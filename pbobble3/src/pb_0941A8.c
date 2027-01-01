/* ROM 0x0941A8: test object (A4) position X=8(A4), Y=12(A4) against screen bounds selected by bits 0..3 of D2.b; return 0 in bounds, 1 out of bounds. */
#include "pb_auto.h"

int Pb_0941A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t x = (int16_t)rd16(m, a4 + 8u);
    int16_t y = (int16_t)rd16(m, a4 + 12u);
    uint8_t d2b = (uint8_t)r->d[2];

    r->d[0] = set_word(r->d[0], (uint16_t)x);       /* 0x0941A8 move.w $8(a4), d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)y);       /* 0x0941AC move.w $c(a4), d1 */

    if ((d2b & 0x01u) != 0u) {                      /* 0x0941B0, 0x0941B4: btst.b #$0, d2 ; beq.b $941bc */
        if (x < -64) {                              /* 0x0941B6, 0x0941BA: cmpi.w #$ffc0, d0 ; blt.b $941e4 */
            goto out_of_bounds;
        }
    }
    if ((d2b & 0x02u) != 0u) {                      /* 0x0941BC, 0x0941C0: btst.b #$1, d2 ; beq.b $941c8 */
        if (x > 384) {                              /* 0x0941C2, 0x0941C6: cmpi.w #$180, d0 ; bgt.b $941e4 */
            goto out_of_bounds;
        }
    }
    if ((d2b & 0x04u) != 0u) {                      /* 0x0941C8, 0x0941CC: btst.b #$2, d2 ; beq.b $941d4 */
        if (y < -64) {                              /* 0x0941CE, 0x0941D2: cmpi.w #$ffc0, d1 ; blt.b $941e4 */
            goto out_of_bounds;
        }
    }
    if ((d2b & 0x08u) != 0u) {                      /* 0x0941D4, 0x0941D8: btst.b #$3, d2 ; beq.b $941e0 */
        if (y > 296) {                              /* 0x0941DA, 0x0941DE: cmpi.w #$128, d1 ; bgt.b $941e4 */
            goto out_of_bounds;
        }
    }

    r->d[0] = 0u;                                   /* 0x0941E0 moveq #$0, d0 */
    r->a[7] += 4u;                                  /* 0x0941E2 rts */
    return 0;

out_of_bounds:
    r->d[0] = 1u;                                   /* 0x0941E4 moveq #$1, d0 */
    r->a[7] += 4u;                                  /* 0x0941E6 rts */
    return 0;
}
