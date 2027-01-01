/* partial 0x0644B0: unreachable sub-routine past 0x0644AE rts; shift D2.w right by 8, and if bit 4 is clear store (D0.w, D1.w, 0x40) at A5-0x60C4..0x60C0 and call 0x003A3A (data table). */
#include "pb_auto.h"

int Pb_0644B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2w;

    push_long(m, r, r->a[0]);                      /* 0x0644B0 movem.l a0, -(a7) */
    d2w = (uint16_t)((uint16_t)r->d[2] >> 8);       /* 0x0644B4 lsr.w #$8, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    if ((d2w & 0x0010u) == 0u) {                    /* 0x0644B6..0x0644BA btst.b #$4, d2 ; bne.b $644d0 */
        /* 0x003A3A is ROM data (3BCC 7566 ...), not code; branch never reached. */
        wr16(m, a5 - 0x60C4u, (uint16_t)r->d[0]);   /* 0x0644BC move.w d0, -$60c4(a5) (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x60C2u, (uint16_t)r->d[1]);   /* 0x0644C0 move.w d1, -$60c2(a5) (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x60C0u, 0x0040u);             /* 0x0644C4 move.w #$40, -$60c0(a5) (no capture reaches it yet, not counted) */
        push_long(m, r, 0x000644D0u);               /* 0x0644CA jsr $3a3a.l (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[0] = rd32(m, r->a[7]);                     /* 0x0644D0 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0644D4 rts */
    return 0;
}
