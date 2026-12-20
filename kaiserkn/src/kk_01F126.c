/* ROM 0x01F126: save D2-D3, set D0.w=D6.w, swap D2/D3, call Kk_003E34 to queue sprite node, restore D2-D3, and yield 1 frame via jsr $A86. */
#include "kk_auto.h"

int Kk_01F126(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d2, d3;

    switch (r->pc) {
    case 0x0001F126u:
        goto L_01F126;
    case 0x0001F140u:
        /* 0x01F140..0x01F142 (no capture reaches it yet, not counted) */
        return -1;
    default:
        return -1;
    }

L_01F126:
    /* 0x01F126  movem.l d2-d3, -(a7) */
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);

    /* 0x01F12A  move.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);

    /* 0x01F12C  swap d2 */
    d2 = r->d[2];
    r->d[2] = (d2 << 16) | (d2 >> 16);

    /* 0x01F12E  swap d3 */
    d3 = r->d[3];
    r->d[3] = (d3 << 16) | (d3 >> 16);

    /* 0x01F130  jsr $3e34.w */
    push_long(m, r, 0x0001F134u);
    if (Kk_003E34(m, r) < 0) {
        return -1;
    }

    /* 0x01F134  movem.l (a7)+, d2-d3 */
    r->d[2] = rd32(m, r->a[7]);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    /* 0x01F138  move.w #$1, -(a7) */
    push_word(m, r, 1u);

    /* 0x01F13C  jsr $a86.w */
    push_long(m, r, 0x0001F140u);
    r->pc = 0x000A86u;
    return 0;
}
