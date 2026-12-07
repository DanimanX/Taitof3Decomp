/* ROM 0x04D760: A4 timer-block step.  If the block's word at $64(a4) is zero the
 * routine is a pure no-op (straight to rts, no register or memory change).
 * Otherwise:
 *   - the counter word at $60(a4) is bucketed (signed) into the level word at
 *     $62(a4):  >= $12 -> 3, >= $0C -> 2, >= $06 -> 1, else 0
 *   - $60(a4) is then advanced by +1, or by -1 when $6c(a4) != 0
 *   - if the new counter is exactly $18 the block is rearmed ($64=0, $60=$17)
 *   - if the new counter went negative the block is cleared ($64=0, $60=0)
 *
 *   04D760 tst.w $64(a4)          04D78A move.w d0,$62(a4)
 *   04D764 beq.b $4d7be           04D78E moveq #$1,d0
 *   04D766 move.w $60(a4),d1      04D790 tst.w $6c(a4)
 *   04D76A move.w #$3,d0          04D794 beq.b $4d798
 *   04D76E cmpi.w #$12,d1         04D796 neg.w d0
 *   04D772 bge.b $4d78a           04D798 add.w d0,$60(a4)
 *   04D774 move.w #$2,d0          04D79C move.w $60(a4),d0
 *   04D778 cmpi.w #$c,d1          04D7A0 cmpi.w #$18,d0
 *   04D77C bge.b $4d78a           04D7A4 bne.b $4d7b2
 *   04D77E move.w #$1,d0          04D7A6 clr.w $64(a4)
 *   04D782 cmpi.w #$6,d1          04D7AA move.w #$17,$60(a4)
 *   04D786 bge.b $4d78a           04D7B0 rts
 *   04D788 moveq #$0,d0           04D7B2 tst.w d0 / bpl.b $4d7be
 *                                 04D7B6 clr.w $64(a4) ; clr.w $60(a4)
 *                                 04D7BE rts
 *
 * Every .w data-register op here touches only the LOW word (D1's high word and
 * D0's high word survive), while moveq writes the whole 32-bit register. */
#include "gl_auto.h"

int Gl_04D760(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint16_t cnt;
    int16_t  v;
    uint16_t bucket;

    if (rd16(m, a4 + 0x0064u) != 0) {                 /* 0x04D760 tst.w $64(a4) */
        cnt = rd16(m, a4 + 0x0060u);
        d1 = (d1 & 0xFFFF0000u) | (uint32_t)cnt;      /* 0x04D766 move.w $60(a4),d1 */
        v = (int16_t)cnt;

        if (v >= 0x12)      bucket = 3u;              /* 0x04D76A move.w #$3,d0   */
        else if (v >= 0x0C) bucket = 2u;              /* 0x04D774 move.w #$2,d0   */
        else if (v >= 0x06) bucket = 1u;              /* 0x04D77E move.w #$1,d0   */
        else                bucket = 0u;              /* 0x04D788 moveq #$0,d0    */

        d0 = (d0 & 0xFFFF0000u) | (uint32_t)bucket;   /* 0x04D76A..0x04D788 (low word) */
        wr16(m, a4 + 0x0062u, bucket);                /* 0x04D78A move.w d0,$62(a4) */

        d0 = 1u;                                      /* 0x04D78E moveq #$1,d0 (full 32) */
        if (rd16(m, a4 + 0x006Cu) != 0) {             /* 0x04D790 tst.w $6c(a4) */
            d0 = (d0 & 0xFFFF0000u) |                 /* 0x04D796 neg.w d0 (low word) */
                 (uint32_t)(uint16_t)(0u - (uint16_t)d0);
        }

        cnt = (uint16_t)(rd16(m, a4 + 0x0060u) + (uint16_t)d0); /* 0x04D798 add.w d0,$60(a4) */
        wr16(m, a4 + 0x0060u, cnt);

        d0 = (d0 & 0xFFFF0000u) | (uint32_t)cnt;      /* 0x04D79C move.w $60(a4),d0 */

        if ((int16_t)cnt == 0x18) {                   /* 0x04D7A0 cmpi.w #$18,d0 ; bne */
            wr16(m, a4 + 0x0064u, 0u);                /* 0x04D7A6 clr.w $64(a4) */
            wr16(m, a4 + 0x0060u, 0x17u);             /* 0x04D7AA move.w #$17,$60(a4) */
        } else if ((int16_t)cnt < 0) {                /* 0x04D7B2 tst.w d0 ; bpl.b */
            wr16(m, a4 + 0x0064u, 0u);                /* 0x04D7B6 clr.w $64(a4) */
            wr16(m, a4 + 0x0060u, 0u);                /* 0x04D7BA clr.w $60(a4) */
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] = sp + 4u;                                /* 0x04D7B0 / 0x04D7BE rts */
    return 0;
}
