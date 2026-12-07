/* ROM 0x1503C6: fill the word span (A0 + D7.w*2) .. (A0 + D6.w*2) with D4.w,
 * after ordering the two bounds (EXG.L when D7 > D6). Arguments: 8(A6) = A0,
 * 0xC(A6) = first index, 0xE(A6) = second index, 0x10(A6) = the word. */
#include "ea_auto.h"

int Ea_1503C6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t a0, d4, d6, d7;

    /* 0x1503C6 link.w a6,#0 */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    /* 0x1503CA movem.l d4-d7,-(a7): D7 lands at the lowest address */
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[7]);

    a0 = rd32(m, r->a[6] + 0x0008u);                     /* 0x1503CE movea.l */
    d7 = (r->d[7] & 0xFFFF0000u) | rd16(m, r->a[6] + 0x000Cu); /* 0x1503D2 */
    d6 = (r->d[6] & 0xFFFF0000u) | rd16(m, r->a[6] + 0x000Eu); /* 0x1503D6 */
    d4 = (r->d[4] & 0xFFFF0000u) | rd16(m, r->a[6] + 0x0010u); /* 0x1503DA */

    if ((int16_t)d7 > (int16_t)d6) {                     /* 0x1503DE ble */
        uint32_t t = d6;                                 /* 0x1503E4 exg.l d6,d7 */
        d6 = d7;
        d7 = t;
    }
    for (;;) {
        /* 0x1503E6 move.w d4,(a0,d7.w*2) */
        wr16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d7 * 2u, (uint16_t)d4);
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 + 1u)); /* 0x1503EA addq.w #1,d7 */
        if ((int16_t)(uint16_t)d7 > (int16_t)(uint16_t)d6) /* 0x1503EC ble */
            break;
    }

    r->a[0] = a0;                                        /* A0 keeps the buffer */
    /* 0x1503F0 movem.l (a7)+,d4-d7 */
    r->d[7] = rd32(m, r->a[7] + 0u);
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[5] = rd32(m, r->a[7] + 8u);
    r->d[4] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[6] = rd32(m, r->a[7] + 0u);                     /* 0x1503F4 unlk a6 */
    r->a[7] += 4u;
    r->a[7] = sp + 4u;                                   /* 0x1503F6 rts */
    return 0;
}
