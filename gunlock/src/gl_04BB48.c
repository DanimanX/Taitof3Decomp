/* ROM 0x04BB48: (re)arm the object at A4 for its handler: store the animation
 * vector pair, size/tint $24, clear the flip byte and pick one of the two
 * script blobs at 0x0C564A / 0x0C565C from bit 0 of the global 0x4000F6
 * (i.e. -$7F0A(A5)), then fall into the per-frame dispatcher at 0x04BC7A. */
#include "gl_auto.h"

int Gl_04BB48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t v;

    wr32(m, a4 + 0x0004u, 0x0004BC7Au);            /* 0x04BB48 move.l #$4bc7a,$4(a4) */
    r->d[0] = rd32(m, a4 + 0x0008u);               /* 0x04BB50 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x000Cu);
    wr16(m, a4 + 0x0048u, (uint16_t)r->d[0]);      /* 0x04BB56 movem.w d0-d1,$48(a4) */
    wr16(m, a4 + 0x004Au, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x0046u, 0x0024u);                /* 0x04BB5C move.w #$24,$46(a4) */
    wr8(m, a4 + 0x0044u, 0u);                      /* 0x04BB62 clr.b $44(a4) */

    v = rd16(m, 0x4000F6u);                        /* 0x04BB66 move.w -$7f0a(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (v & 0x0003u); /* 0x04BB6A andi.w #$3,d0 */
    wr16(m, a4 + 0x0034u, (uint16_t)r->d[0]);      /* 0x04BB6E move.w d0,$34(a4) */

    a0 = 0x000C564Au;                              /* 0x04BB72 lea.l $c564a,a0 */
    if ((rd8(m, 0x4000F6u) & 1u) != 0u)            /* 0x04BB78 btst.b #0,-$7f0a(a5) */
        a0 = 0x000C565Cu;                          /* 0x04BB80 lea.l $c565c,a0 */
    wr32(m, a4 + 0x0040u, a0);                     /* 0x04BB86 move.l a0,$40(a4) */
    wr32(m, a4 + 0x0060u, 0x0002A9D4u);            /* 0x04BB8A move.l #$2a9d4,$60(a4) */

    return Gl_04BC7A(m, r);                        /* 0x04BB92 bra.w $4bc7a (tail) */
}
