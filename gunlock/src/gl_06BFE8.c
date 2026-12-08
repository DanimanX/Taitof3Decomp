/* ROM 0x06BFE8: when the slot at A3 is in state 4, queue its 0x61 sprite at
 * A3+8/A3+C twice with the pair of 0x3A3B8 calls (the D7 bit 0 chooses the
 * +0x3000/-0x3000 x offset and the 0x480000/0xb80000 or 0x380000/0xc80000
 * pair of widths).  Always returns D0 = 0. */
#include "gl_auto.h"

int Gl_06BFE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a3 = r->a[3];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d7 = r->d[7];

    if (rd16(m, a3) == 4u) {                            /* 0x06BFE8 cmpi.w #$4,(a3) ; 0x06BFEC bne */
        d0 = rd32(m, a3 + 8u);                          /* 0x06BFEE move.l $8(a3),d0 */
        d1 = rd32(m, a3 + 0xCu);                        /* 0x06BFF2 move.l $c(a3),d1 */
        d2 = 0u;                                        /* 0x06BFF6 moveq #$0,d2 */
        d3 = (d3 & 0xFFFF0000u) | 0x0061u;              /* 0x06BFF8 move.w #$61,d3 */
        if ((d7 & 1u) != 0u) {                          /* 0x06BFFC btst.b #$0,d7 ; 0x06C000 beq */
            d0 += 0x00003000u;                          /* 0x06C002 addi.l #$3000,d0 */
            d4 = 0x00480000u;                           /* 0x06C008 move.l #$480000,d4 */
            d5 = 0x00B80000u;                           /* 0x06C00E move.l #$b80000,d5 */
        } else {
            d0 -= 0x00003000u;                          /* 0x06C016 subi.l #$3000,d0 */
            d4 = 0x00380000u;                           /* 0x06C01C move.l #$380000,d4 */
            d5 = 0x00C80000u;                           /* 0x06C022 move.l #$c80000,d5 */
        }
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
        r->d[4] = d4; r->d[5] = d5;
        /* 0x06C028 jsr $3a3b8.l: 0x03A3B8 is not translated (no capture reaches it yet, not counted). */
        return -1;
        r->d[4] = d5;                                   /* 0x06C02E move.l d5,d4 */
        /* 0x06C030 jsr $3a3b8.l: 0x03A3B8 is not translated (no capture reaches it yet, not counted). */
        return -1;
    }

    r->d[0] = 0u;                                       /* 0x06C036 moveq #$0,d0 */
    r->a[7] = sp + 4u;                                  /* 0x06C038 rts */
    return 0;
}
