/* ROM 0x062460: per-frame tick of the 0x413108 object while the two global
 * gates A5-0x34EF and A5-0x5CE4 allow it: decrement the countdown word at
 * (A3) and, unless it went negative, run one animation step. The step is the
 * 0x062420 body (its own functions.tsv entry) entered with a branch, not a
 * call, so no return address is pushed; it ends with a tail jump into
 * 0x02D184, which returns to our caller.
 *
 *   062460  tst.b -$34ef(a5) ; beq rts
 *   062466  tst.b -$5ce4(a5) ; bne rts
 *   06246C  tst.w (a3) ; bmi rts
 *   062470  subq.w #1,(a3) ; bmi rts
 *   062474  moveq #$c,d3 ; move.w (a3),d5
 *   062478  cmpi.w #$11,d5 ; bls 0x062420
 *   06247E  andi.w #$1,d5 ; addi.w #$12,d5 ; bra 0x062420
 */
#include "gl_auto.h"

int Gl_062460(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t v;

    if (rd8(m, a5 - 0x34EFu) == 0u) {               /* 0x062460 tst.b -$34ef(a5) ; 0x062464 beq */
        r->a[7] = sp + 4u;                          /* 0x06245E rts */
        return 0;
    }
    if (rd8(m, a5 - 0x5CE4u) != 0u) {               /* 0x062466 tst.b -$5ce4(a5) ; 0x06246A bne */
        r->a[7] = sp + 4u;                          /* 0x06245E rts */
        return 0;
    }
    if ((rd16(m, a3) & 0x8000u) != 0u) {            /* 0x06246C tst.w (a3) ; 0x06246E bmi */
        r->a[7] = sp + 4u;                          /* 0x06245E rts */
        return 0;
    }
    v = (uint16_t)(rd16(m, a3) - 1u);               /* 0x062470 subq.w #1,(a3) */
    wr16(m, a3, v);
    if ((v & 0x8000u) != 0u) {                      /* 0x062472 bmi */
        r->a[7] = sp + 4u;                          /* 0x06245E rts */
        return 0;
    }

    r->d[3] = 0x0000000Cu;                          /* 0x062474 moveq #$c,d3 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a3); /* 0x062476 move.w (a3),d5 */
    if ((r->d[5] & 0xFFFFu) > 0x0011u) {            /* 0x062478 cmpi.w #$11,d5 ; 0x06247C bls */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0x0001u) + 0x0012u); /* 0x06247E..0x062482 */
    }

    /* ROM 0x062420: draw-queue step (see gl_062420.c), entered by branch */
    {
        uint32_t d0 = r->d[0], d1 = r->d[1];

        v = rd16(m, 0x062488u + (uint32_t)(int32_t)(int16_t)(r->d[5] & 0xFFFFu) * 2u); /* 0x062420..0x062422 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | v;
        /* 0x062424 nop */
        r->a[0] = 0x000C0BB4u;                      /* 0x062426 lea $c0bb4.l,a0 */
        r->a[7] = sp - 8u;                          /* 0x06242C movem.l d0-d1,-(a7) */
        wr32(m, r->a[7] + 0u, d0);
        wr32(m, r->a[7] + 4u, d1);
        push_long(m, r, 0x00062436u);               /* 0x062430 jsr $2d184.l */
        if (Gl_02D184(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x062436 movem.l (a7)+,d0-d1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        v = (uint16_t)(rd16(m, a3 + 0x0002u) + 1u); /* 0x06243A addq.w #1,2(a3) */
        wr16(m, a3 + 0x0002u, v);
        if (v >= 0x000Au) {                         /* 0x06243E cmpi.w #$a,2(a3) ; 0x062444 bcs */
            wr16(m, a3 + 0x0002u, 0u);              /* 0x062446 clr.w 2(a3) */
        }
        r->d[3] = 0x0000000Cu;                      /* 0x06244A moveq #$c,d3 */
        v = rd16(m, a3 + 0x0002u);                  /* 0x06244C move.w 2(a3),d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(v >> 1); /* 0x062450 lsr.w #1,d5 */
        r->a[0] = 0x000C0BF6u;                      /* 0x062452 lea $c0bf6.l,a0 */
        if (Gl_02D184(m, r) < 0) {                  /* 0x062458 jmp $2d184.l (tail) */
            return -1;
        }
        return 0;                                   /* 0x06245E rts, a[7] already popped */
    }
}
