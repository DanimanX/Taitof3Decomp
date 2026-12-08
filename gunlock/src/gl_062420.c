/* ROM 0x062420: replay one "spin" step of the 0x413108 object: the D5 entry
 * selects a word from the 0x062488 table, the 0x0C0BB4 stream is fed to the
 * draw queue 0x02D184 for 0/1 frame, A3+2 (a 0..9 counter) is bumped and the
 * 0x0C0BF6 stream is played at half the counter. Ends with a tail jump into
 * 0x02D184, so the callee's rts returns straight to our caller.
 *
 *   062420  move.w $62488(pc,d5.w),d5   brief ext 0x5266: D5.w*2, disp 0x66
 *   062426  lea $c0bb4,a0 ; movem.l d0-d1,-(a7) ; jsr $2d184 ; movem pop
 *   06243A  addq.w #1,2(a3) ; cmpi.w #$a,2(a3) ; bcs ; clr.w 2(a3)
 *   06244A  moveq #$c,d3 ; move.w 2(a3),d5 ; lsr.w #1,d5
 *   062452  lea $c0bf6,a0 ; jmp $2d184
 *   06245E  rts   (reached from 0x062460's beq/bne/bmi exits)
 */
#include "gl_auto.h"

int Gl_062420(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint16_t v;

    v = rd16(m, 0x062488u + (uint32_t)(int32_t)(int16_t)(r->d[5] & 0xFFFFu) * 2u); /* 0x062420..0x062422 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | v;
    /* 0x062424 nop */

    r->a[0] = 0x000C0BB4u;                          /* 0x062426 lea $c0bb4.l,a0 */

    sp -= 8u;                                       /* 0x06242C movem.l d0-d1,-(a7) */
    r->a[7] = sp;
    wr32(m, sp + 0u, d0);
    wr32(m, sp + 4u, d1);

    push_long(m, r, 0x00062436u);                   /* 0x062430 jsr $2d184.l */
    if (Gl_02D184(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x062436 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    sp = r->a[7] + 8u;
    r->a[7] = sp;

    v = (uint16_t)(rd16(m, a3 + 0x0002u) + 1u);     /* 0x06243A addq.w #1,2(a3) */
    wr16(m, a3 + 0x0002u, v);
    if (v >= 0x000Au) {                             /* 0x06243E cmpi.w #$a,2(a3) ; 0x062444 bcs (below -> skip) */
        wr16(m, a3 + 0x0002u, 0u);                  /* 0x062446 clr.w 2(a3) */
        v = 0u;
    }
    r->d[3] = 0x0000000Cu;                          /* 0x06244A moveq #$c,d3 */
    v = rd16(m, a3 + 0x0002u);                      /* 0x06244C move.w 2(a3),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(v >> 1); /* 0x062450 lsr.w #1,d5 */

    r->a[0] = 0x000C0BF6u;                          /* 0x062452 lea $c0bf6.l,a0 */
    if (Gl_02D184(m, r) < 0) {                      /* 0x062458 jmp $2d184.l (tail) */
        return -1;
    }
    return 0;                                       /* 0x06245E rts, a[7] already popped */
}
