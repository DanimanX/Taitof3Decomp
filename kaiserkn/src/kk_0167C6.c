/* ROM 0x0167C6: initialize fighter special move (anim 0x54, D6=0x60000, D7=0x50000) and run startup animation loop via 0x016814 */
#include "kk_auto.h"

int Kk_0167C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    const int task = r->pc == 0x0167C6u;                           /* entered by its address: the wait is a real yield */

    /* 0x0167C6 move.l #$60000, d6 */
    r->d[6] = 0x00060000u;
    /* 0x0167CC move.l #$50000, d7 */
    r->d[7] = 0x00050000u;
    /* 0x0167D2 move.w #$54, $5a(a2) */
    wr16(m, a2 + 0x5Au, 0x0054u);
    /* 0x0167D8 bra.b $16814 */

    /* 0x016814 jsr $66d0.w */
    push_long(m, r, 0x00016818u);
    if (Kk_0066D0(m, r) < 0)
        return -1;
    /* 0x016818 movem.l d0, -(a7) */
    push_long(m, r, r->d[0]);
    /* 0x01681C move.w #$27, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0027u;
    /* 0x016820 jsr $7c16.l */
    push_long(m, r, 0x00016826u);
    if (Kk_007C16(m, r) < 0)
        return -1;
    /* 0x016826 movem.l (a7)+, d0 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x01682A clr.l $34(a2) */
    wr32(m, a2 + 0x34u, 0u);
    /* 0x01682E clr.l $38(a2) */
    wr32(m, a2 + 0x38u, 0u);
    /* 0x016832 clr.l $3c(a2) */
    wr32(m, a2 + 0x3Cu, 0u);
    /* 0x016836 clr.l $40(a2) */
    wr32(m, a2 + 0x40u, 0u);
    /* 0x01683A move.w #$8, $5c(a2) */
    wr16(m, a2 + 0x5Cu, 0x0008u);
    /* 0x016840 clr.w $62(a2) */
    wr16(m, a2 + 0x62u, 0u);
    /* 0x016844 clr.w $9a(a2) */
    wr16(m, a2 + 0x9Au, 0u);
    /* 0x016848 jsr $76f0.w */
    push_long(m, r, 0x0001684Cu);
    if (Kk_0076F0(m, r) < 0)
        return -1;

    /* 0x01684C tst.b $6(a4) ; 0x016850 bne.b $16860 */
    while (rd8(m, r->a[4] + 6u) == 0u) {
        uint32_t sp;
        /* 0x016852 movem.l d6, -(a7) */
        push_long(m, r, r->d[6]);
        /* 0x016856 jsr $66de.w */
        sp = r->a[7];
        push_long(m, r, 0x0001685Au);
        r->pc = task ? 0x0066DEu : 0u;
        if (Kk_0066DE(m, r) < 0)
            return !task && r->a[7] == sp - 4u ? 0 : -1;           /* any other caller: it stops at 0x006902, before the yield */
        if (r->pc == 0x000A86u)
            return 0;                                              /* waits one frame; 0x01685A goes on in Kk_0167DA */
        /* 0x01685A movem.l (a7)+, d6 */
        r->d[6] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }

    r->pc = 0x016860u;                                             /* goes on in 0x0167DA */
    return 0;
}
