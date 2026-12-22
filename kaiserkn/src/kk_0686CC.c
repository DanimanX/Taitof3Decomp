/* ROM 0x0686CC, 0x06873C: two tasks that slide a title picture into place, one frame at a time.
 * 0x0686CC: X (A5+0x6A4C) goes from 0xC0 to the left, 1.5 pixels per frame, while the counter A5-0x7ED4 is below 0xB0; then it
 * stays at 0x0F. 0x06873C: X (A5+0x6A48) goes 1.75 pixels per frame to the right up to 0xD0 and stays there.
 * A5+0x677E is the X offset of the drawing routines 0x05FB48 / 0x0687D2 / 0x068788: set for the call, then 0.
 * Every call ends the run: return address pushed, r->pc = callee; the routine goes on at that return address. */
#include "kk_auto.h"

static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret, uint32_t callee)
{
    push_long(m, r, ret);
    r->pc = callee;
    return 0;
}

int Kk_0686CC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t offset = r->a[5] + 0x677Eu, left = r->a[5] + 0x6A4Cu, right = r->a[5] + 0x6A48u, counter = r->a[5] - 0x7ED4u;

    switch (r->pc) {
    case 0x0686E6u: goto L_0686E6;
    case 0x06870Eu: goto L_06870E;
    case 0x06871Cu: goto L_06871C;
    case 0x06872Au: goto L_06872A;
    case 0x068738u: goto L_068738;
    case 0x06873Cu: goto L_06873C;
    case 0x06874Eu: goto L_06874E;
    case 0x06875Cu: goto L_06875C;
    case 0x068770u: goto L_068770;
    case 0x06877Eu: goto L_06877E;
    default: break;
    }
    wr32(m, left, 0x00C08000u);                                        /* 0x0686CC move.l #$c08000, $6a4c(a5) */
    wr16(m, offset, rd16(m, left));                                    /* 0x0686D4 move.w $6a4c(a5), $677e(a5) */
    r->d[0] = 0x00010005u;                                             /* 0x0686DA move.l #$10005, d0 */
    return call(m, r, 0x0686E6u, 0x05FB48u);                           /* 0x0686E0 jsr $5fb48.l */
L_0686E6:
    wr16(m, offset, 0u);                                               /* 0x0686E6 move.w #$0, $677e(a5) */
L_0686EC:
    wr32(m, left, rd32(m, left) - 0x00018000u);                        /* 0x0686EC subi.l #$18000, $6a4c(a5) */
    wr32(m, counter, rd32(m, counter) + 0x00018000u);                  /* 0x0686F4 addi.l #$18000, -$7ed4(a5) */
    if ((int16_t)rd16(m, counter) >= 0x00B0) goto L_068720;            /* 0x0686FC..0x068702 cmpi.w #$b0, -$7ed4(a5) ; bge.b $68720 */
    wr16(m, offset, rd16(m, left));                                    /* 0x068704 move.w $6a4c(a5), $677e(a5) */
    return call(m, r, 0x06870Eu, 0x0687D2u);                           /* 0x06870A jsr $687d2(pc) */
L_06870E:
    wr16(m, offset, 0u);                                               /* 0x06870E move.w #$0, $677e(a5) */
    push_word(m, r, 1u);                                               /* 0x068714 move.w #$1, -(a7) */
    return call(m, r, 0x06871Cu, 0x000A86u);                           /* 0x068718 jsr $a86.w (one frame) */
L_06871C:
    r->a[7] += 2u;                                                     /* 0x06871C addq.l #$2, a7 */
    goto L_0686EC;                                                     /* 0x06871E bra.b $686ec */

L_068720:
    wr16(m, offset, 0x000Fu);                                          /* 0x068720 move.w #$f, $677e(a5) */
    return call(m, r, 0x06872Au, 0x0687D2u);                           /* 0x068726 jsr $687d2(pc) */
L_06872A:
    wr16(m, offset, 0u);                                               /* 0x06872A move.w #$0, $677e(a5) */
    push_word(m, r, 1u);                                               /* 0x068730 move.w #$1, -(a7) */
    return call(m, r, 0x068738u, 0x000A86u);                           /* 0x068734 jsr $a86.w */
L_068738:
    r->a[7] += 2u;                                                     /* 0x068738 addq.l #$2, a7 */
    goto L_068720;                                                     /* 0x06873A bra.b $68720 */

L_06873C:
    wr32(m, right, rd32(m, right) + 0x0001C000u);                      /* 0x06873C addi.l #$1c000, $6a48(a5) */
    wr16(m, offset, rd16(m, right));                                   /* 0x068744 move.w $6a48(a5), $677e(a5) */
    return call(m, r, 0x06874Eu, 0x068788u);                           /* 0x06874A jsr $68788(pc) */
L_06874E:
    wr16(m, offset, 0u);                                               /* 0x06874E move.w #$0, $677e(a5) */
    push_word(m, r, 1u);                                               /* 0x068754 move.w #$1, -(a7) */
    return call(m, r, 0x06875Cu, 0x000A86u);                           /* 0x068758 jsr $a86.w */
L_06875C:
    r->a[7] += 2u;                                                     /* 0x06875C addq.l #$2, a7 */
    if (rd16(m, right) != 0x00D0u) goto L_06873C;                      /* 0x06875E..0x068764 cmpi.w #$d0, $6a48(a5) ; bne.b $6873c */
L_068766:
    wr16(m, offset, rd16(m, right));                                   /* 0x068766 move.w $6a48(a5), $677e(a5) */
    return call(m, r, 0x068770u, 0x068788u);                           /* 0x06876C jsr $68788(pc) */
L_068770:
    wr16(m, offset, 0u);                                               /* 0x068770 move.w #$0, $677e(a5) */
    push_word(m, r, 1u);                                               /* 0x068776 move.w #$1, -(a7) */
    return call(m, r, 0x06877Eu, 0x000A86u);                           /* 0x06877A jsr $a86.w */
L_06877E:
    r->a[7] += 2u;                                                     /* 0x06877E addq.l #$2, a7 */
    goto L_068766;                                                     /* 0x068780 bra.w $68766 */
}
