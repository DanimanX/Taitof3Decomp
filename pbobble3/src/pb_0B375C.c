/* ROM 0x0B375C: compute grid/edge state index D1.w (0..8) from flags at 0x41F838, 0x41F828, and struct A1+4/A1+5. */
#include "pb_auto.h"

int Pb_0B375C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint8_t f838 = rd8(m, 0x0041F838u);
    uint8_t b4 = rd8(m, a1 + 4u);
    uint8_t b5 = rd8(m, a1 + 5u);
    uint8_t f828_m2 = (uint8_t)(rd8(m, 0x0041F828u) - 2u);
    uint16_t d1w;
    int go_d4;

    if ((f838 & 0x02u) != 0u) {                     /* 0x0B375C..0x0B3764 btst.b #$1,$41f838.l ; beq.b $b3770 */
        go_d4 = (b5 & 0x01u) != 0u;                 /* 0x0B3766..0x0B376E btst.b #$0,$5(a1) ; bne $b37d4 */
    } else {
        go_d4 = (b5 & 0x01u) == 0u;                 /* 0x0B3770..0x0B3776 btst.b #$0,$5(a1) ; beq $b37d4 */
    }

    if (go_d4) {
        if (b4 == 0u) {                             /* 0x0B37D4..0x0B37E0 */
            d1w = 7u;                               /* 0x0B37EE move.w #$7,d1 */
        } else if (b4 == f828_m2) {                 /* 0x0B37E2..0x0B37E6 */
            d1w = 8u;                               /* 0x0B37F4 move.w #$8,d1 */
        } else {
            d1w = 6u;                               /* 0x0B37E8 move.w #$6,d1 */
        }
    } else {
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | 1u;     /* 0x0B3778..0x0B377C move.b #0,d4 ; addi.b #1,d4 */
        if (b5 == 1u) {                             /* 0x0B3780..0x0B3784 cmp.b $5(a1),d4 ; bne $b37ac */
            if (b4 == 0u) {                         /* 0x0B3786..0x0B378A */
                d1w = 4u;                           /* 0x0B378C move.w #$4,d1 */
            } else if (b4 == f828_m2) {             /* 0x0B3792..0x0B379E */
                d1w = 5u;                           /* 0x0B37A0 move.w #$5,d1 */
            } else {
                d1w = 3u;                           /* 0x0B37A6 move.w #$3,d1 */
            }
        } else {
            if (b4 == 1u) {                         /* 0x0B37AC..0x0B37B2 */
                d1w = 1u;                           /* 0x0B37C8 move.w #$1,d1 */
            } else if (b4 == f828_m2) {             /* 0x0B37B4..0x0B37C0 */
                d1w = 2u;                           /* 0x0B37CE move.w #$2,d1 */
            } else {
                d1w = 0u;                           /* 0x0B37C2 move.w #$0,d1 */
            }
        }
    }

    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                  /* 0x0B37F8 rts */
    return 0;
}
