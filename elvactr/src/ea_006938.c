/* ROM 0x006938: expand a word stream into a fixed-pitch byte-pair buffer.
 *
 * arg0 = 8(A6)   pointer to {word rows, word width} followed by the word stream
 * arg1 = 0xC(A6) destination pointer
 * arg2 = 0x10(A6) fill byte (a WORD argument)
 *
 * For each of `rows` rows it writes `width` pairs of (fill byte, low byte of
 * the next source word), then advances the destination by 0x80 - 2*width
 * bytes, i.e. the next row starts 0x80 bytes after the previous one. Both
 * loop counters are DBcc counters reached *before* the body, so a value of N
 * runs the body N times (0 runs it none).
 *
 *   006938  link.w a6,#0 ; movem.l d1-d5/d7/a0-a1,-(a7)
 *   006940  a0 = 8(a6) ; a1 = 0xc(a6) ; d3 = 0x10(a6).w
 *   00694C  d2 = (a0)+ (rows) ; d7 = (a0)+ (width)
 *   006950  d5 = 0x80 - 2*width
 *   00695A  bra 0x696C                       (the outer "test" is the dbra)
 *   00695C  d1 = d7 ; bra 0x6966             (the inner "test" is the dbra)
 *   006960  (a1)+ = d3.b ; d0 = (a0)+ ; (a1)+ = d0.b
 *   006966  dbra d1,0x6960
 *   00696A  a1 += d5.w
 *   00696C  dbra d2,0x695C
 *   006970  movem.l (a7)+,d1-d5/d7/a0-a1 ; unlk a6 ; rts
 *
 * D0 is not in the movem list: it keeps its high word and its low word ends up
 * as the last source word read. Every other data/address register is restored,
 * so the visible effect is D0, the destination bytes and the popped stack.
 *
 * No jsr/bsr/pointer to 0x6938 exists anywhere in the 2 MiB image (the only
 * "69 38" bytes are data at 0x10B49D), so the capture calls it synthetically
 * with a source buffer, a destination and a fill word on the stack. */
#include "ea_auto.h"

int Ea_006938(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;                              /* 0x006938 link.w a6,#0 */
    uint32_t sv = a6 - 32u;                             /* 0x00693C movem.l, 8 regs */
    uint32_t a0, a1;
    uint16_t d0 = (uint16_t)r->d[0], d1, d2, d3, d5, d7;

    wr32(m, a6, r->a[6]);
    wr32(m, sv + 0u, r->d[1]);
    wr32(m, sv + 4u, r->d[2]);
    wr32(m, sv + 8u, r->d[3]);
    wr32(m, sv + 12u, r->d[4]);
    wr32(m, sv + 16u, r->d[5]);
    wr32(m, sv + 20u, r->d[7]);
    wr32(m, sv + 24u, r->a[0]);
    wr32(m, sv + 28u, r->a[1]);
    r->a[7] = sv;

    a0 = rd32(m, a6 + 0x0008u);                         /* 0x006940 movea.l 8(a6),a0 */
    a1 = rd32(m, a6 + 0x000Cu);                         /* 0x006944 movea.l 0xc(a6),a1 */
    d3 = rd16(m, a6 + 0x0010u);                         /* 0x006948 move.w 0x10(a6),d3 */
    d2 = rd16(m, a0);                                   /* 0x00694C move.w (a0)+,d2 */
    a0 += 2u;
    d7 = rd16(m, a0);                                   /* 0x00694E move.w (a0)+,d7 */
    a0 += 2u;

    d5 = (uint16_t)(d7 + d7);                           /* 0x006950/0x006952 add.w */
    d5 = (uint16_t)(0u - d5);                           /* 0x006954 neg.w */
    d5 = (uint16_t)(d5 + 0x0080u);                      /* 0x006956 addi.w #$80 */

    for (;;) {                                          /* 0x00695A bra 0x696C */
        d2 = (uint16_t)(d2 - 1u);                       /* 0x00696C dbra d2 */
        if (d2 == 0xFFFFu)
            break;
        d1 = d7;                                        /* 0x00695C move.w d7,d1 */
        for (;;) {                                      /* 0x00695E bra 0x6966 */
            d1 = (uint16_t)(d1 - 1u);                   /* 0x006966 dbra d1 */
            if (d1 == 0xFFFFu)
                break;
            wr8(m, a1, (uint8_t)(d3 & 0xFFu));          /* 0x006960 move.b d3,(a1)+ */
            a1 += 1u;
            d0 = rd16(m, a0);                           /* 0x006962 move.w (a0)+,d0 */
            a0 += 2u;
            wr8(m, a1, (uint8_t)(d0 & 0xFFu));          /* 0x006964 move.b d0,(a1)+ */
            a1 += 1u;
        }
        a1 += (uint32_t)(int32_t)(int16_t)d5;           /* 0x00696A adda.w d5,a1 */
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;             /* D0 is outside the movem list */

    r->d[1] = rd32(m, sv + 0u);                         /* 0x006970 movem.l (a7)+ */
    r->d[2] = rd32(m, sv + 4u);
    r->d[3] = rd32(m, sv + 8u);
    r->d[4] = rd32(m, sv + 12u);
    r->d[5] = rd32(m, sv + 16u);
    r->d[7] = rd32(m, sv + 20u);
    r->a[0] = rd32(m, sv + 24u);
    r->a[1] = rd32(m, sv + 28u);
    r->a[6] = rd32(m, a6);                              /* 0x006974 unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x006976 rts */
    return 0;
}
