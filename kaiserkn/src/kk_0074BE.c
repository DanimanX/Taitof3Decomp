/* ROM 0x0074BE: test bits 7 and 4 of the byte at [A2+0x6C]; return 0 if bit 4 is clear, else 1 */
#include "kk_auto.h"

int Kk_0074BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3;
    uint8_t  byte;

    /* 0x0074BE  movea.l $6c(a2), a3 */
    a3 = rd32(m, a2 + 0x6Cu);
    r->a[3] = a3;

    /* 0x0074C2  btst.b #$7, (a3) */
    byte = rd8(m, a3);
    /* 0x0074C8  bne.b $74EA — not taken when bit 7 is clear */
    if (byte & 0x80u) {
        /* 0x0074EA  moveq #0, d0 ; rts */
        r->d[0] = 0u;
        r->a[7] = r->a[7] + 4u;
        return 0;
    }

    /* 0x0074CA  btst.b #$4, (a3) */
    /* 0x0074D0  beq.b $74EA — taken when bit 4 is clear */
    if (!(byte & 0x10u)) {
        /* 0x0074EA  moveq #0, d0 ; rts */
        r->d[0] = 0u;
        r->a[7] = r->a[7] + 4u;
        return 0;
    }

    /* 0x0074D4  move.l #1, d0 ; rts */
    r->d[0] = 1u;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
