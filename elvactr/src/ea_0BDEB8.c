/* ROM 0x0BDEB8: reset the per-level scratch tables. Sets the two "dirty" words
 * at 0x41B818 / 0x41D920, clears the 64-long table at 0x41B920 (stride 0x80),
 * stores the level's table pointer at 0x41B91C (index = the clamped stage word
 * at A5-0x6104 through the long table at 0x0BE118) and the (NOT v | v) mirror
 * of that word at 0x41B814, clears the 16 words at 0x41D964 (stride 0x20) and
 * the three longs at A5-0x84E..-0x846.
 *
 *   0BDEB8  word 0xFFFF -> 0x41B818
 *   0BDEC0  A0 = 0x41B920 ; D0 = 0x3F ; clr.l (A0) ; A0 += 0x80 ; dbra
 *   0BDED2  jsr 0x0C5778 (clamp A5-0x6104 into 0..9)
 *   0BDED8  A0 = long [0x0BE118 + D0.w*4] ; 0x41B91C = A0
 *   0BDEE6  D0 = (~v << 16) | v (v = word A5-0x6104) ; 0x41B814 = D0
 *   0BDEF8  word 0xFFFF -> 0x41D920 ; 16 words at 0x41D964 stride 0x20 = 0
 *   0BDF12  long 0 -> A5-0x84E, A5-0x84A, A5-0x846 ; rts */
#include "ea_auto.h"

/* ROM 0x0C5778: clamp the stage word into the signed range {0, 9}.
 * cmp2.w 02FA 0000 FFF4: the displacement word sits at 0x0C5780 (after CMP2's
 * own register word), so the bounds pair is at 0x0C5780-12 = 0x0C5774
 * ({0x0000, 0x0009}); a disassembler that bases d16(pc) on opcode+2 prints
 * $c5772, which made every stage but stage 0 come out wrong here. Inside the
 * bounds D0 is kept (bcc); outside, above 0 it becomes 0x0C5776 (9), else
 * 0x0C5774 (0). */
static void s_0C5778(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t v;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x6104u); /* 0x0C5778 */
    v = (int16_t)(uint16_t)r->d[0];
    int16_t lo = (int16_t)rd16(m, 0x00C5774u);
    int16_t hi = (int16_t)rd16(m, 0x00C5776u);

    if (v < lo || v > hi) {                            /* 0x0C577C cmp2.w: carry set */
        uint16_t w = (v > (int16_t)rd16(m, 0x00C5774u)) /* 0x0C5784 cmp.w ; bgt */
                         ? rd16(m, 0x00C5776u)         /* 0x0C5790 */
                         : rd16(m, 0x00C5774u);        /* 0x0C578A */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    }
    r->a[7] += 4u;                                     /* 0x0C5794 rts */
}

int Ea_0BDEB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d0;
    uint16_t n, v;

    wr16(m, 0x0041B818u, 0xFFFFu);                     /* 0x0BDEB8 */

    a0 = 0x0041B920u;                                  /* 0x0BDEC0 */
    d0 = 0x0000003Fu;                                  /* 0x0BDEC6 moveq #$3f (whole D0) */
    n = 0x003Fu;
    do {
        wr32(m, a0, 0u);                               /* 0x0BDEC8 */
        a0 += 0x80u;                                   /* 0x0BDECA */
        n--;                                           /* 0x0BDECE dbra d0 */
    } while (n != 0xFFFFu);
    d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;                 /* dbra leaves d0.w = -1 */
    r->d[0] = d0;

    push_long(m, r, 0x000BDED8u);                      /* 0x0BDED2 jsr $c5778.l */
    s_0C5778(m, r);

    a0 = rd32(m, 0x000BE118u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4));
    r->a[0] = a0;                                      /* 0x0BDED8 movea.l (d,PC,D0.w*4),a0 */
    wr32(m, 0x0041B91Cu, a0);                          /* 0x0BDEE0 move.l a0,$41b91c.l */

    v = rd16(m, a5 - 0x6104u);                         /* 0x0BDEE6..0x0BDEEE */
    d0 = ((uint32_t)(uint16_t)(uint16_t)~v << 16) | (uint32_t)v;
    r->d[0] = d0;
    wr32(m, 0x0041B814u, d0);                          /* 0x0BDEF2 move.l d0,$41b814.l */

    wr16(m, 0x0041D920u, 0xFFFFu);                     /* 0x0BDEF8 */
    a0 = 0x0041D964u;                                  /* 0x0BDF00 */
    d0 = 0x0000000Fu;                                  /* 0x0BDF06 moveq #$f */
    r->d[0] = d0;
    n = 0x000Fu;
    do {
        wr16(m, a0, 0u);                               /* 0x0BDF08 clr.w (a0) */
        a0 += 0x20u;                                   /* 0x0BDF0A */
        n--;                                           /* 0x0BDF0E dbra d0 */
    } while (n != 0xFFFFu);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;       /* dbra leaves d0.w = -1 */
    r->a[0] = a0;

    wr32(m, a5 - 0x84Eu, 0u);                          /* 0x0BDF12 */
    wr32(m, a5 - 0x84Au, 0u);                          /* 0x0BDF16 */
    wr32(m, a5 - 0x846u, 0u);                          /* 0x0BDF1A */

    r->a[7] += 4u;                                     /* 0x0BDF1E rts */
    return 0;
}
