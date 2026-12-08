/* ROM 0x0B545E: advance the byte cursor at A5-0x7E7E (0x400182) by one entry of
 * the table at A5-0x7F02, wraps at 0x80, and pushes the mapped word
 * (0x200 | table[old]*2) through 0x0B5160. Returns 1 when it advanced, 0 when
 * the cursor already equalled the limit at A5-0x7E80. */
#include "gl_auto.h"

int Gl_0B545E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t cur, d0w;

    /* 0x0B545E move.w -$7e7e(a5),d0 ; 0x0B5462 cmp.w -$7e80(a5),d0 ; 0x0B5466 beq */
    cur = rd16(m, a5 - 0x7E7Eu);
    if (cur == rd16(m, a5 - 0x7E80u)) {
        r->d[0] = 0u;                              /* 0x0B5494 moveq #$0,d0 (whole long) */
        r->a[7] = sp + 4u;                         /* 0x0B5496 rts */
        return 0;
    }

    /* 0x0B5468 move.w d0,-(a7) ; 0x0B546A lea.l -$7f02(a5),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | cur;
    push_word(m, r, cur);
    /* 0x0B546E move.b (a0,d0.w),d0 */
    d0w = (uint16_t)((r->d[0] & 0xFFFFFF00u) | rd8(m, a5 - 0x7F02u + cur));
    /* 0x0B5472 asl.w #$1,d0 ; 0x0B5474 ori.w #$200,d0 */
    d0w = (uint16_t)((uint16_t)(d0w << 1) | 0x0200u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x0B5478 move.w d0,-(a7) ; 0x0B547A bsr.w $b5160 */
    push_word(m, r, d0w);
    push_long(m, r, 0x0B547Eu);
    Gl_0B5160(m, r);

    /* 0x0B547E addq.l #$2,a7 ; 0x0B5480 move.w (a7)+,d0 */
    r->a[7] += 2u;
    d0w = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x0B5482 addq.w #$1,d0 ; 0x0B5484 cmpi.w #$80,d0 ; 0x0B5488 bne ; 0x0B548A moveq #$0,d0 */
    d0w = (uint16_t)(d0w + 1u);
    if (d0w == 0x0080u)
        d0w = 0u;
    /* 0x0B548C move.w d0,-$7e7e(a5) ; 0x0B5490 moveq #$1,d0 */
    wr16(m, a5 - 0x7E7Eu, d0w);
    r->d[0] = 1u;
    /* 0x0B5492 bra.b $b5496 ; 0x0B5496 rts */
    r->a[7] = sp + 4u;
    return 0;
}
