/* ROM 0x0B5160: serialise the caller's 16-bit stack argument bit-by-bit (LSB first,
 * 10 bits) onto the hardware byte at 0x40017E — bit0 = data, bit1 = strobe —
 * mirroring every value written there into the port byte at 0x4A0013. */
#include "gl_auto.h"

int Gl_0B5160(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0, a1, d0, d1;
    uint8_t  b;
    int      i;

    /* 0x0B5160  lea.l -$7e82(a5),a0   -> 0x408000-0x7E82 = 0x40017E */
    r->a[0] = a0 = r->a[5] - 0x7E82u;
    /* 0x0B5164  lea.l $4a0013.l,a1 */
    r->a[1] = a1 = 0x004A0013u;
    /* 0x0B516A  move.w $4(a7),d0      (first stack argument) */
    d0 = (uint32_t)rd16(m, sp + 4u);
    r->d[0] = d0;
    /* 0x0B516E  moveq #$9,d1          (10 loop passes) */
    d1 = 9u;
    r->d[1] = d1;

    for (i = 0; i < 10; i++) {
        uint32_t lo    = d0 & 0xFFFFu;
        uint32_t carry = lo & 1u;

        /* 0x0B5170  lsr.w #1,d0  (word shift: high word untouched, C = old bit0) */
        d0 = (d0 & 0xFFFF0000u) | (lo >> 1);
        r->d[0] = d0;

        /* 0x0B5172  bcs.b $b517c */
        b = rd8(m, a0);
        if (carry) b = (uint8_t)(b | 0x01u);   /* 0x0B517C bset.b #0,(a0) */
        else       b = (uint8_t)(b & ~0x01u);  /* 0x0B5174 bclr.b #0,(a0) */
        wr8(m, a0, b);
        wr8(m, a1, rd8(m, a0));                /* 0x0B5178 / 0x0B5180 move.b (a0),(a1) */

        b = (uint8_t)(rd8(m, a0) & ~0x02u);
        wr8(m, a0, b);                         /* 0x0B5182 bclr.b #1,(a0) */
        wr8(m, a1, rd8(m, a0));                /* 0x0B5186 move.b (a0),(a1) */

        b = (uint8_t)(rd8(m, a0) | 0x02u);
        wr8(m, a0, b);                         /* 0x0B5188 bset.b #1,(a0) */
        wr8(m, a1, rd8(m, a0));                /* 0x0B518C move.b (a0),(a1) */

        /* 0x0B518E  dbra d1,$b5170  (word decrement, exit when the word is -1) */
        d1 = (d1 & 0xFFFF0000u) | ((d1 - 1u) & 0xFFFFu);
        r->d[1] = d1;
        if ((int16_t)(d1 & 0xFFFFu) == -1) break;
    }

    /* 0x0B5192  rts */
    r->a[7] = sp + 4u;
    return 0;
}
