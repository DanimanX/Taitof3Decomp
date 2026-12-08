/* ROM 0x094580: build a 6-argument descriptor from the object frame at A4 and
 * run the shared "read/convert" helper 0x029FF2, storing its two word results
 * back into the frame at $24/$26. */
#include "gl_auto.h"

int Gl_094580(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t b;

    r->a[0] = 0x000C3ECEu;                         /* 0x094580 lea.l $c3ece.l,a0 */

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x094586 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);

    r->d[3] = rd16(m, a4 + 0x46u);                 /* 0x09458C move.w $46(a4),d3 */

    r->d[4] = 0u;                                  /* 0x094590 moveq #$0,d4 */
    b = rd8(m, a4 + 0x44u);                        /* 0x094592 move.b $44(a4),d4 */
    r->d[4] = b;

    r->d[5] = 0u;                                  /* 0x094596 moveq #$0,d5 */
    b = rd8(m, a4 + 0x38u);                        /* 0x094598 move.b $38(a4),d5 */
    r->d[5] = b;
    r->d[5] = (r->d[5] & 0xFF00u) | ((b + 8u) & 0xFFu); /* 0x09459C addq.b #$8,d5 */
    r->d[5] = (r->d[5] & 0xFFFFu) >> 4;            /* 0x09459E lsr.w #$4,d5 */

    push_long(m, r, 0x0945A6u);                    /* 0x0945A0 jsr $29ff2.l */
    Gl_029FF2(m, r);

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);        /* 0x0945A6 move.w d0,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);        /* 0x0945AA move.w d1,$26(a4) */

    r->a[7] = sp + 4u;                             /* 0x0945AE rts */
    return 0;
}
