/* ROM 0x01F126: save D2-D3, set D0.w=D6.w, swap D2/D3, call Kk_003E34 to queue sprite node, restore D2-D3, and yield 1 frame via jsr $A86. */
#include "kk_auto.h"

int Kk_01F126(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x01F140u: goto L_01F140;
    default: goto L_01F126;
    }
L_01F126:
    push_long(m, r, r->d[3]);                                          /* 0x01F126 movem.l d2-d3, -(a7) */
    push_long(m, r, r->d[2]);
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                    /* 0x01F12A move.w d6, d0 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                       /* 0x01F12C swap d2 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);                       /* 0x01F12E swap d3 */
    push_long(m, r, 0x01F134u);                                        /* 0x01F130 jsr $3e34.w */
    if (Kk_003E34(m, r) < 0) return -1;
    r->d[2] = rd32(m, r->a[7]);                                        /* 0x01F134 movem.l (a7)+, d2-d3 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    push_word(m, r, 0x0001u);                                          /* 0x01F138 move.w #$1, -(a7) */
    push_long(m, r, 0x01F140u);                                        /* 0x01F13C jsr $a86.w (yield) */
    r->pc = 0x000A86u;
    return 0;
L_01F140:
    r->a[7] += 0x2u;                                                   /* 0x01F140 addq.l #$2, a7 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x01F142 rts */
    r->a[7] += 4u;
    return 0;
}
