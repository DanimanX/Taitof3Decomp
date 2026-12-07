/* ROM 0x027084: player death wait handler; decrements lives or resets player for respawn */
#include "gl_auto.h"

/* ROM 0x0272C6: check P1/P2 score against 1UP threshold A4+0xD4 */
static int sGl_0272C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    if (rd16(m, r->a[4]) == 0u) {
        d0 = rd32(m, r->a[5] - 0x5D16u);
    } else {
        d0 = rd32(m, r->a[5] - 0x5D12u);
    }
    r->d[0] = d0;
    if (d0 < rd32(m, r->a[4] + 0xD4u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, r->a[5] - 0x5D1Cu) & 0x80u) == 0u) {
        r->a[7] += 4u;
        return 0;
    }
    return -1;
}

int Gl_027084(const f3mem_t *m, f3regs_t *r)
{
    uint16_t lives;

    /* 0x027084 jsr $272c6(pc) */
    push_long(m, r, 0x00027088u);
    if (sGl_0272C6(m, r) < 0) {
        return -1;
    }

    /* 0x027088 tst.l $a4(a4) ; bmi.b $27090 ; rts */
    if ((rd32(m, r->a[4] + 0xA4u) & 0x80000000u) == 0u) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x027090 subq.w #$1,$80(a4) ; beq.b $2709e */
    lives = (uint16_t)(rd16(m, r->a[4] + 0x80u) - 1u);
    wr16(m, r->a[4] + 0x80u, lives);
    if (lives != 0u) {
        /* 0x027096..0x026CDC (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x02709E..0x027120 (no capture reaches it yet, not counted) */
    return -1;
}
