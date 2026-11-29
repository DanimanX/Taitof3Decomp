/* ROM 0x0042A8: scan the 16 slots at A5-0x6070 (0x401F90, stride 0x100) for
 * the object nearest the point (D0.w, D1.w): a slot qualifies when it is
 * allocated, its +0x56 word is >= 0, its Y (slot+0x4A - D1.w) is within 32
 * and its X offset is the smallest |X| seen so far (D2 starts at 0x7FFF).
 * D0.w = the winning signed X offset (slot+0x46 - D0.w), A0 one slot past. */
#include "ea_auto.h"

int Ea_0042A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = a5 - 0x6070u;                 /* 0x401F90 */
    uint16_t d2 = 0x7FFFu, d3, d4, d5;
    int i;

    /* 0x0042A8 movem.l d2-d7,-(a7) */
    r->a[7] = sp - 24u;
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->d[5]);
    wr32(m, r->a[7] + 16u, r->d[6]);
    wr32(m, r->a[7] + 20u, r->d[7]);

    /* 0x0042AC..0x0042B4 D2 = 0x7FFF, A0 = 0x401F90, D7 = 15 */
    for (i = 0; i < 16; i++, a0 += 0x100u) {    /* 0x0042EA lea 0x100(a0),a0; dbra */
        /* 0x0042B8 tst.l (a0) ; beq 0x42EA */
        if (rd32(m, a0) == 0u)
            continue;
        /* 0x0042BC tst.w 0x56(a0) ; blt 0x42EA */
        if ((int16_t)rd16(m, a0 + 0x56u) < 0)
            continue;
        /* 0x0042C2 d3 = slot[0x4A] - d1.w ; bgt 0x42EA */
        d3 = (uint16_t)((uint16_t)rd16(m, a0 + 0x4Au) - (uint16_t)r->d[1]);
        if ((int16_t)d3 > 0)
            continue;
        /* 0x0042CA neg.w d3 ; cmpi.w #0x20,d3 ; bgt 0x42EA */
        d3 = (uint16_t)(0u - d3);
        if ((int16_t)d3 > 0x20)
            continue;
        /* 0x0042D2 d3 = slot[0x46] - d0.w ; d4 = |d3| */
        d3 = (uint16_t)((uint16_t)rd16(m, a0 + 0x46u) - (uint16_t)r->d[0]);
        d4 = d3;
        if ((int16_t)d4 < 0)                    /* 0x0042DC neg.w d4 */
            d4 = (uint16_t)(0u - d4);
        /* 0x0042DE d5 = |d2| (bge reads the value just moved) */
        d5 = d2;
        if ((int16_t)d5 < 0)                    /* 0x0042E2 neg.w d5 */
            d5 = (uint16_t)(0u - d5);
        /* 0x0042E4 cmp.w d5,d4 ; bge 0x42EA */
        if ((int16_t)d4 >= (int16_t)d5)
            continue;
        d2 = d3;                                /* 0x0042E8 move.w d3,d2 */
    }

    /* 0x0042F2 move.w d2,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)d2;
    r->a[0] = a0;

    /* 0x0042F4 movem.l (a7)+,d2-d7 */
    r->a[7] = sp - 24u;
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[6] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                          /* the rts pops the caller's PC */
    return 0;
}
