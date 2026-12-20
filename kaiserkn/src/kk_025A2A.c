/* ROM 0x025A2A: task routine updating warning/timer text sprites via 0x0027B4/0x0027FA/0x003E3C and yielding via 0x000A86 */
#include "kk_auto.h"

int Kk_025A2A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0_w;
    int16_t d6_s;

    switch (r->pc) {
    case 0x025A2Au:
        goto L_025A2A;
    case 0x025AA4u:
        goto L_025AA4;
    default:
        return -1;
    }

L_025A2A:
    /* 0x025A2A: movem.l d1, -(a7) */
    push_long(m, r, r->d[1]);

    /* 0x025A2E: tst.b $139a(a5) ; 0x025A32: bne.b $25a64 */
    if (rd8(m, r->a[5] + 0x139Au) == 0u) {
        /* 0x025A34: tst.b $40c2(a5) ; 0x025A38: bne.b $25a64 */
        if (rd8(m, r->a[5] + 0x40C2u) == 0u) {
            /* 0x025A3A: cmpi.w #$1, d6 ; 0x025A3E: bgt.b $25a64 */
            d6_s = (int16_t)(r->d[6] & 0xFFFFu);
            if (d6_s <= 1) {
                /* 0x025A40..0x025A63 (no capture reaches it yet, not counted) */
                r->a[4] = (uint32_t)((int32_t)r->a[4] + 1);
                d0_w = (uint16_t)(r->a[4] & 0xFFFFu);
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
                if ((d0_w & 0x0002u) == 0u) {
                    r->d[0] = 0x1580001Fu;
                    push_long(m, r, 0x025A54u);
                    Kk_0027B4(m, r);
                } else {
                    r->d[0] = 0x1580001Eu;
                    r->a[0] = 0x025AA8u;
                    push_long(m, r, 0x025A64u);
                    Kk_0027FA(m, r);
                }
            }
        }
    }

    /* 0x025A64: move.w d6, d0 */
    d0_w = (uint16_t)(r->d[6] & 0xFFFFu);
    /* 0x025A66: addi.w #$1327, d0 */
    d0_w = (uint16_t)(d0_w + 0x1327u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
    /* 0x025A6A: move.w #$a0, d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x00A0u;
    /* 0x025A6E: move.w #$c8, d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x00C8u;
    /* 0x025A72: move.w #$ff, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x00FFu;
    /* 0x025A76: move.w #$358, d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0358u;
    /* 0x025A7A: jsr $3e3c.w */
    push_long(m, r, 0x025A7Eu);
    Kk_003E3C(m, r);

    /* 0x025A7E: move.w d7, d0 */
    d0_w = (uint16_t)(r->d[7] & 0xFFFFu);
    /* 0x025A80: addi.w #$1331, d0 */
    d0_w = (uint16_t)(d0_w + 0x1331u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
    /* 0x025A84: move.w #$a0, d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x00A0u;
    /* 0x025A88: move.w #$c8, d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x00C8u;
    /* 0x025A8C: move.w #$ff, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x00FFu;
    /* 0x025A90: move.w #$358, d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0358u;
    /* 0x025A94: jsr $3e3c.w */
    push_long(m, r, 0x025A98u);
    Kk_003E3C(m, r);

    /* 0x025A98: movem.l (a7)+, d1 */
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x025A9C: move.w #$1, -(a7) */
    push_word(m, r, 0x0001u);
    /* 0x025AA0: jsr $a86.w (yield one frame) */
    push_long(m, r, 0x025AA4u);
    r->pc = 0x000A86u;
    return 0;

L_025AA4:
    /* 0x025AA4: addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x025AA6: rts */
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}
