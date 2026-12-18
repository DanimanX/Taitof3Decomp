/* ROM 0x050FD0: unpack tile index D5 (0x300 + (A5[-0x7EF2] & 0x3F)) and sprite code D0 (0x123C + (A5[-0x7EF2] & 3)) and queue sprite at (D2>>16, D3>>16) via Kk_003E34. */
#include "kk_auto.h"

int Kk_050FD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x7EF2u);                          /* 0x050FD4 move.w -$7ef2(a5),d0 */
    uint16_t d5w;

    push_long(m, r, r->d[3]);                                      /* 0x050FD0 movem.l d2-d3,-(a7) */
    push_long(m, r, r->d[2]);

    d5w = (uint16_t)((d0w & 0x003Fu) + 0x0300u);                   /* 0x050FD8..0x050FDE move.w d0,d5 ; andi.w #$3f,d5 ; addi.w #$300,d5 */
    r->d[5] = set_word(r->d[5], d5w);
    r->d[4] = 0x00000018u;                                         /* 0x050FE2 moveq #$18,d4 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                   /* 0x050FE4 swap d2 */
    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);                   /* 0x050FE6 swap d3 */
    d0w = (uint16_t)((d0w & 0x0003u) + 0x123Cu);                   /* 0x050FE8..0x050FEC andi.w #$3,d0 ; addi.w #$123c,d0 */
    r->d[0] = set_word(r->d[0], d0w);

    push_long(m, r, 0x00050FF4u);                                  /* 0x050FF0 jsr $3e34.w */
    if (Kk_003E34(m, r) < 0) {
        return -1;
    }

    r->d[2] = rd32(m, r->a[7] + 0u);                               /* 0x050FF4 movem.l (a7)+,d2-d3 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                                 /* 0x050FF8 rts */
    return 0;
}
