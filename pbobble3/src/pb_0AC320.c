/* ROM 0x0AC320: select warning/hurry-up sprite palette/ID in D2.w from bubble type A0+0x02 and game mode. */
#include "pb_auto.h"

int Pb_0AC320(const f3mem_t *m, f3regs_t *r)
{
    uint8_t type = rd8(m, r->a[0] + 2u);
    uint16_t d2;

    if (type >= 9u) {                                   /* 0x0AC320..0x0AC326 cmpi.b #9,$2(a0) ; bcs $ac36a */
        if (type == 0x21u) {                            /* 0x0AC328..0x0AC32E */
            d2 = 0x019Bu;                               /* 0x0AC330 move.w #$19b,d2 */
        } else if (type == 0x24u) {                     /* 0x0AC338..0x0AC33E */
            d2 = 0x019Au;                               /* 0x0AC340 move.w #$19a,d2 */
        } else if (type == 0x23u) {                     /* 0x0AC348..0x0AC34E */
            d2 = 0x019Cu;                               /* 0x0AC350 move.w #$19c,d2 */
        } else if (type == 0x22u) {                     /* 0x0AC356..0x0AC35C */
            d2 = 0x019Bu;                               /* 0x0AC35E move.w #$19b,d2 */
        } else {
            d2 = 0x0190u;                               /* 0x0AC364 move.w #$190,d2 */
        }
    } else {
        if (rd16(m, 0x0041F76Cu) == 1u) {               /* 0x0AC36A..0x0AC372 */
            if (rd16(m, 0x0041F76Eu) == 2u) {           /* 0x0AC374..0x0AC37C */
                d2 = 0x0176u;                           /* 0x0AC38A move.w #$176,d2 */
            } else {
                d2 = 0x0116u;                           /* 0x0AC37E move.w #$116,d2 */
            }
        } else {
            d2 = 0x0115u;                               /* 0x0AC384 move.w #$115,d2 */
        }
    }

    r->d[2] = set_word(r->d[2], d2);
    r->a[7] += 4u;                                      /* 0x0AC38E rts */
    return 0;
}
