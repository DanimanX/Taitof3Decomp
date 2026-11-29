/* ROM 0x0042FA: scan the 16 slot records at A5-0x6070 (0x401F90, stride 0x100)
 * and return in D0.w the X delta of the live slot closest to (D0.w, D1.w):
 *
 *   0042FA  movem.l {D2-D7},-(SP)
 *   0042FE  D2 = 0x7FFF (sentinel "no slot")
 *   004302  A0 = A5-0x6070 ; D7 = 0xF
 *   00430A  per slot: empty (!+0) or +0x56 <= 0 -> next
 *   004314  dy = +0x4A - D1.w ; dy > 0 -> next ; dy = -dy ; dy > 0x20 -> next
 *   004324  dx = +0x46 - D0.w ; keep only the side D6 asks for
 *   00433A  D5 = |D2| ; if |dx| < D5 then D2 = dx
 *   00434E  D0.w = D2 ; movem.l (SP)+ ; rts
 *
 * Only D0 (low word) and A0 differ on return; D2-D7 are restored. */
#include "ea_auto.h"

int Ea_0042FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0;
    int i;

    r->a[7] = sp - 24u;                             /* 0x0042FA movem.l d2-d7,-(a7) */
    wr32(m, r->a[7] + 0u, d2);
    wr32(m, r->a[7] + 4u, d3);
    wr32(m, r->a[7] + 8u, d4);
    wr32(m, r->a[7] + 12u, d5);
    wr32(m, r->a[7] + 16u, d6);
    wr32(m, r->a[7] + 20u, d7);

    d2 = (d2 & 0xFFFF0000u) | 0x7FFFu;              /* 0x0042FE move.w #$7fff,d2 */
    a0 = a5 - 0x6070u;                              /* 0x004302 lea -$6070(a5),a0 */
    d7 = (d7 & 0xFFFF0000u) | 0x000Fu;              /* 0x004306 move.w #$f,d7 */

    for (i = 0; i < 16; i++) {
        if (rd32(m, a0) == 0)                       /* 0x00430A tst.l (a0) ; beq */
            goto next_slot;
        if ((int16_t)rd16(m, a0 + 0x56u) <= 0)      /* 0x00430E tst.w 0x56(a0) ; ble */
            goto next_slot;

        d3 = (d3 & 0xFFFF0000u) | (uint32_t)rd16(m, a0 + 0x4Au); /* 0x004314 */
        d3 = (d3 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d3 - (uint16_t)d1);
                                                    /* 0x004318 sub.w d1,d3 */
        if ((int16_t)d3 > 0)                        /* 0x00431A bgt */
            goto next_slot;
        d3 = (d3 & 0xFFFF0000u) | (uint32_t)(uint16_t)(0u - (uint16_t)d3);
                                                    /* 0x00431C neg.w d3 */
        if ((int16_t)d3 > 0x20)                     /* 0x00431E cmpi.w #$20 */
            goto next_slot;                         /* 0x004322 bgt */

        d3 = (d3 & 0xFFFF0000u) | (uint32_t)rd16(m, a0 + 0x46u); /* 0x004324 */
        d3 = (d3 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d3 - (uint16_t)d0);
                                                    /* 0x004328 sub.w d0,d3 */
        d4 = (d4 & 0xFFFF0000u) | (uint16_t)d3;      /* 0x00432A move.w d3,d4 */
        if ((int16_t)d4 >= 0) {                     /* 0x00432C bge (move's N flag) */
            if ((int16_t)d6 > 0)                    /* 0x004336 tst.w d6 ; bgt */
                goto next_slot;
        } else {
            d4 = (d4 & 0xFFFF0000u) | (uint32_t)(uint16_t)(0u - (uint16_t)d4);
                                                    /* 0x00432E neg.w d4 */
            if ((int16_t)d6 == 0)                   /* 0x004330 tst.w d6 ; beq */
                goto next_slot;
        }

        d5 = (d5 & 0xFFFF0000u) | (uint16_t)d2;      /* 0x00433A move.w d2,d5 */
        if ((int16_t)d2 < 0) {                      /* 0x00433C bge (move's N flag) */
            d5 = (d5 & 0xFFFF0000u) | (uint32_t)(uint16_t)(0u - (uint16_t)d5);
        }                                           /* 0x00433E neg.w d5 */
        if ((int16_t)d4 >= (int16_t)d5)             /* 0x004340 cmp.w d5,d4 */
            goto next_slot;                         /* 0x004342 bge */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)d3;      /* 0x004344 move.w d3,d2 */

next_slot:
        a0 += 0x100u;                               /* 0x004346 lea $100(a0),a0 */
    }                                               /* 0x00434A dbra d7,0x430A */

    d0 = (d0 & 0xFFFF0000u) | (uint16_t)d2;         /* 0x00434E move.w d2,d0 */

    r->d[2] = rd32(m, r->a[7] + 0u);                /* 0x004350 movem.l (a7)+,d2-d7 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[6] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                              /* the rts pops the caller's PC */
    return 0;
}
