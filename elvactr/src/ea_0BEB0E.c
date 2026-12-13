/* ROM 0x0BEB0E: pick the current animation/resource record of the task at A4.
 * The row selector comes from 0x0C5778 (clamped A5-0x6104) and the column from
 * word A4+0x4E, indexing the 16-byte record table at 0x0BF38A; the record is
 * stored at A4+0x72 and its +8 field at A4+0x76. */
#include "ea_auto.h"

/* ROM 0x0C5778: clamp the word at A5-0x6104 into the signed range {0, 9}:
 * the cmp2's d16(pc) is based on its displacement word 0x0C5780, so the
 * bounds pair is {0, 9} at 0x0C5774/0x0C5776; a disassembler's $c5772 is 2 too low.
 * D0 gets the value in its low word only. */
static void h_0c5778(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t v = (int16_t)rd16(m, a5 - 0x6104u);         /* 0x0C5778 move.w -$6104(a5),d0 */

    if (v < 0 || v > 9) {                               /* 0x0C577C cmp2.w $c5774(pc),d0 */
        if (v > 0)                                      /* 0x0C5784 cmp.w $c5774(pc),d0 / bgt */
            v = 0x0009;                                 /* 0x0C5790 move.w $c5776(pc),d0 */
        else
            v = 0x0000;                                 /* 0x0C578A move.w $c5774(pc),d0 */
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)(uint16_t)v;
}

int Ea_0BEB0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint16_t w;
    int32_t idx;
    uint32_t a0;

    h_0c5778(m, r);                                     /* 0x0BEB0E jsr $c5778.l */
    d0 = r->d[0];
    w = (uint16_t)((uint16_t)d0 << 2);                  /* 0x0BEB14 lsl.w #$2,d0 */
    r->d[0] = (d0 & 0xFFFF0000u) | (uint32_t)w;
    w = (uint16_t)(w + rd16(m, a4 + 0x004Eu));          /* 0x0BEB16 add.w $4e(a4),d0 */
    r->d[0] = (d0 & 0xFFFF0000u) | (uint32_t)w;

    /* 0x0BEB1A movea.l $86e(pc,d0.w*4),a0 - PC base = the extension word
     * 0x0BEB1C, so the long table sits at 0x0BEB1C + 0x86E = 0x0BF38A. */
    idx = (int32_t)(int16_t)w;
    a0 = rd32(m, 0x000BF38Au + (uint32_t)idx * 4u);
    r->a[0] = a0;
    wr32(m, a4 + 0x0072u, a0);                          /* 0x0BEB22 move.l a0,$72(a4) */
    wr32(m, a4 + 0x0076u, rd32(m, a0 + 0x0008u));       /* 0x0BEB26 move.l $8(a0),$76(a4) */
    r->a[7] += 4u;                                      /* 0x0BEB2C rts */
    return 0;
}
