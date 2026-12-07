/* ROM 0x026DB2: player respawn ascent phase; updates velocity and position via 0x026EB4 */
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
    return -1; /* 0x0272E0..0x027310 (no capture reaches it yet, not counted) */
}

int Gl_026DB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t v;

    /* 0x026DB2 addi.l #$a,$18(a4) */
    wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) + 0x0Au);
    /* 0x026DBA subi.l #$14,$1c(a4) */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) - 0x14u);
    /* 0x026DC2 subi.l #$1c,$20(a4) ; bpl.w $26eb4 */
    v = rd32(m, r->a[4] + 0x20u) - 0x1Cu;
    wr32(m, r->a[4] + 0x20u, v);
    if ((v & 0x80000000u) != 0u) {
        /* 0x026DCE..0x026EE2 fallthrough to 0x026DDE (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x026EB4 jsr $272c6(pc) */
    push_long(m, r, 0x00026EB8u);
    if (sGl_0272C6(m, r) < 0) {
        return -1;
    }
    /* 0x026EB8 tst.w (a4) ; bne.b $26ed0 */
    {
        uint32_t d0 = rd32(m, r->a[4] + 0x18u);
        uint32_t d1 = rd32(m, r->a[4] + 0x1Cu);
        uint32_t d2 = rd32(m, r->a[4] + 0x20u);
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        if (rd16(m, r->a[4]) == 0u) {
            wr32(m, r->a[4] + 0x08u, rd32(m, r->a[4] + 0x08u) + d0);
        } else {
            wr32(m, r->a[4] + 0x08u, rd32(m, r->a[4] + 0x08u) - d0);
        }
        wr32(m, r->a[4] + 0x0Cu, rd32(m, r->a[4] + 0x0Cu) + d1);
        wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) + d2);
    }
    /* 0x026ECE / 0x026EE2 rts */
    r->a[7] += 4u;
    return 0;
}
