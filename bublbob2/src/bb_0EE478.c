/* ROM 0x0EE478: draw one formatted text record through 0x0EE4A4 in text-tile
 * mode (mode byte 2). A4 = *(A6) (the caller's frame) holds +0xC = format
 * string, +0x10 = inline argument list; the destination is the text cursor
 * global A5-0x78A8 (0x400758), which is advanced and written back.
 *
 *   0EE478  link.w A6,#-0x10 ; movem.l {D0-D2 D6-D7 A0-A4},-(A7)
 *   0EE480  A4 = (A6) ; A0 = 0xC(A4) ; A1 = 0x10(A4)
 *   0EE48A  A2 = A5-0x78A8 ; move.b #2,A6-4 ; bsr 0EE4A4
 *   0EE498  A5-0x78A8 = A2 ; movem.l (A7)+ ; unlk A6 ; rts
 * Fixed: the bsr 0x0EE4A4 return address is 0x0EE498. */
#include "bb_auto.h"

int Bb_0EE478(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2], a3 = r->a[3], a4 = r->a[4];
    uint32_t a6, sp;

    r->a[7] -= 4u;                                /* 0x0EE478 link.w a6,#-0x10 */
    wr32(m, r->a[7], r->a[6]);
    r->a[6] = r->a[7];
    r->a[7] -= 0x10u;
    r->a[7] -= 40u;                               /* 0x0EE47C movem.l -(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d6);
    wr32(m, r->a[7] + 16u, d7);
    wr32(m, r->a[7] + 20u, a0);
    wr32(m, r->a[7] + 24u, a1);
    wr32(m, r->a[7] + 28u, a2);
    wr32(m, r->a[7] + 32u, a3);
    wr32(m, r->a[7] + 36u, a4);

    a6 = r->a[6];
    a4 = rd32(m, a6);                             /* 0x0EE480 movea.l (a6),a4 */
    r->a[0] = rd32(m, a4 + 0x0Cu);                /* 0x0EE482 */
    r->a[1] = a4 + 0x10u;                         /* 0x0EE486 lea 0x10(a4),a1 */
    r->a[2] = rd32(m, r->a[5] - 0x78A8u);         /* 0x0EE48A */
    wr8(m, a6 - 4u, 2u);                          /* 0x0EE48E move.b #2,-4(a6) */

    push_long(m, r, 0x0EE498u);                   /* 0x0EE494 bsr 0EE4A4 */
    Bb_0EE4A4(m, r);

    wr32(m, r->a[5] - 0x78A8u, r->a[2]);          /* 0x0EE498 move.l a2,-0x78A8(a5) */
    r->a[7] = a6 - 0x10u - 40u;                   /* 0x0EE49C movem.l (a7)+ */
    r->a[4] = rd32(m, r->a[7] + 36u);
    r->a[3] = rd32(m, r->a[7] + 32u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->d[7] = rd32(m, r->a[7] + 16u);
    r->d[6] = rd32(m, r->a[7] + 12u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[0] = rd32(m, r->a[7] + 0u);

    sp = r->a[6];                                 /* 0x0EE4A0 unlk a6 */
    r->a[6] = rd32(m, sp);
    r->a[7] = sp + 4u;
    r->a[7] += 4u;                                /* 0x0EE4A2 rts */
    return 0;
}
