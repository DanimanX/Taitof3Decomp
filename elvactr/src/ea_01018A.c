/* ROM 0x01018A: first leg of the boot RAM test — it clears 0x1000 bytes of
 * gfx/playfield RAM at 0x620000 by running the write/verify pattern loop at
 * 0x102C2 (0xFFFF, 0xAAAA, 0x5555, 0x0000 per word, checking the readback
 * each time; the final pass leaves 0). It returns through the continuation
 * address in A6 (here 0x101A4, the next boot test block), which is the
 * capture exit.
 *
 *   01018A  A0 = 0x620000 ; A1 = 0x1039D (unused ROM pointer)
 *   010194  D0 = 0x1000 (bytes) ; A6 = 0x101A4
 *   01019E  jmp 0x102C2
 *   102C2   D3 = 3 ; D1.w = 0xFFFF
 *   102C8   byte 0x4A0000 = 0 (port write, unmapped in the model)
 *   102D0   write.w D1 to (A0), read it back into D2.w, compare
 *   102E4   D1.w -= 0x5555 ; dbra D3 -> 0x102C8
 *   102EC   A0 += 2 ; D0 -= 2 ; bne 0x102C2
 *   102F2   jmp (A6)
 *
 * Capture: injected at 0x0105B8 with A6 = 0x101A4, F3_EXIT=a6, F3_NOIRQ=1
 * (the 0x1000-byte loop spans a frame; without the mask the VBlank writes
 * land in the post image). Post: D0=0, D1=0x7777AAAB, D2=0, D3=0x0000FFFF,
 * A0=0x621000, and 0x620000..0x620FFF zeroed. */
#include "ea_auto.h"

int Ea_01018A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x620000u;                       /* 0x01018A */
    uint32_t a1 = 0x1039Du;                        /* 0x010190 */
    uint32_t d0 = 0x1000u;                         /* 0x010194 */
    uint32_t a6 = 0x101A4u;                        /* 0x01019A */
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3;

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->a[6] = a6;
    do {
        d3 = 3u;                                   /* 0x102C2 moveq #3,d3 */
        d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;         /* 0x102C4 move.w #$ffff,d1 */
        do {
            /* 0x102C8 move.b #0,$4a0000 is an I/O write (discarded) */
            wr16(m, a0, (uint16_t)d1);             /* 0x102D0 */
            d2 = (d2 & 0xFFFF0000u) | rd16(m, a0); /* 0x102D2 move.w (a0),d2 */
            /* 0x102D4 cmp.w d1,d2 ; beq 0x102E4 — a failed verify would take
             * the error path at 0x102D8/0x1032A, which never happens on RAM */
            d1 = (d1 & 0xFFFF0000u)
               | (uint16_t)((uint16_t)d1 - 0x5555u); /* 0x102E4 subi.w */
            d3 = (d3 - 1u) & 0xFFFFu;              /* 0x102E8 dbra d3 */
        } while (d3 != 0xFFFFu);
        a0 += 2u;                                  /* 0x102EC addq.l #2,a0 */
        d0 -= 2u;                                  /* 0x102EE subq.l #2,d0 */
    } while (d0 != 0u);                            /* 0x102F0 bne 0x102C2 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    /* 0x102F2 jmp (a6): tail jump to the next boot block; the capture's post
     * is that entry, so the translation stops here (stack untouched). */
    return 0;
}
