/* ROM 0x06F1F6: test low nibble direction/button bits of D0.b and set D0.b to 1 if bit 0=1&bit 1=0 or bit 0,1,2=1&bit 3=0, else 0. */
#include "kk_auto.h"

int Kk_06F1F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint8_t res;
    (void)m;

    if ((d0 & 0x01u) == 0u) {                                      /* 0x06F1F6..0x06F1FA btst.b #$0,d0 ; beq.b $6f20e */
        res = 0u;                                                  /* 0x06F20E move.b #$0,d0 ; 0x06F212 bra.b $6f218 */
    } else if ((d0 & 0x02u) == 0u) {                               /* 0x06F1FC..0x06F200 btst.b #$1,d0 ; beq.b $6f214 */
        res = 1u;                                                  /* 0x06F214 move.b #$1,d0 */
    } else if ((d0 & 0x04u) == 0u) {                               /* 0x06F202..0x06F206 btst.b #$2,d0 ; beq.b $6f20e */
        res = 0u;                                                  /* 0x06F20E move.b #$0,d0 */
    } else if ((d0 & 0x08u) == 0u) {                               /* 0x06F208..0x06F20C btst.b #$3,d0 ; beq.b $6f214 */
        res = 1u;                                                  /* 0x06F214 move.b #$1,d0 */
    } else {
        res = 0u;                                                  /* 0x06F20E move.b #$0,d0 */
    }

    r->d[0] = (d0 & 0xFFFFFF00u) | (uint32_t)res;
    r->a[7] += 4u;                                                 /* 0x06F218 rts */
    return 0;
}
