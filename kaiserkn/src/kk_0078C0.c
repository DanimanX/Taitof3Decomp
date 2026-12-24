/* ROM 0x0078CC: shared part, also translated in this file */
/* ROM 0x0078C0: scan up to 60 frames of input history at (A2+0x70) for D0.w button-mask transitions (masked by D1.w << 4). */
#include "kk_auto.h"

int Kk_0078C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d1w = (uint16_t)(r->d[1] << 4);                       /* 0x0078C0 lsl.w #$4,d1 */
    uint32_t a0 = rd32(m, a2 + 0x70u);                             /* 0x0078C2 movea.l $70(a2),a0 ; 0x0078C6 bra.b $78cc */
    uint32_t d2 = r->d[2];
    uint32_t d3;
    uint32_t d4;
    uint16_t d5w;
    uint16_t d0w;

    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;

    if (rd8(m, a5 + 0x139Au) != 0u || (rd8(m, a2 + 2u) & 0x80u) != 0u) { /* 0x0078CC..0x0078D8 */
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x0078FC */
        r->a[7] += 4u;                                             /* 0x0078FE rts */
        return 0;
    }

    d5w = (uint16_t)r->d[0];                                       /* 0x0078DA move.w d0,d5 */
    d3 = 0u;                                                       /* 0x0078DC moveq #$0,d3 */
    d4 = 0u;                                                       /* 0x0078DE moveq #$0,d4 */
    d0w = 0x003Bu;                                                 /* 0x0078E0 move.w #$3b,d0 */

    do {
        uint8_t d2b = (uint8_t)(~rd8(m, a0)) & (uint8_t)d1w;       /* 0x0078E4..0x0078E8 move.b (a0)+,d2 ; not.b d2 ; and.b d1,d2 */
        a0 += 1u;
        d2 = (d2 & 0xFFFFFF00u) | d2b;
        if (d2b != (uint8_t)d3) {                                  /* 0x0078EA..0x0078EC cmp.b d3,d2 ; beq.b $78f6 */
            uint16_t d4w = (uint16_t)(d4 + 1u);                    /* 0x0078EE addq.w #$1,d4 */
            d4 = set_word(d4, d4w);
            if ((int16_t)d4w >= (int16_t)d5w) {                    /* 0x0078F0..0x0078F2 cmp.w d5,d4 ; bge.b $78fa */
                break;
            }
            d3 = (d3 & 0xFFFFFF00u) | d2b;                         /* 0x0078F4 move.b d2,d3 */
        }
        d0w = (uint16_t)(d0w - 1u);
    } while (d0w != 0xFFFFu);                                      /* 0x0078F6 dbra d0,$78e4 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = set_word(r->d[5], d5w);
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x0078FA rts */
    return 0;
}
