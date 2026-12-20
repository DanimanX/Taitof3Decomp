/* ROM 0x0161AA: Set horizontal velocity at 0x34(A2) from facing bit 0xC(A2), step animation via Kk_0066DE, then loop at 0x01615E exiting to 0x005D4A (if 0x54(A2)!=0) or 0x005A70 (if 0x8(A2)<=0). */
#include "kk_auto.h"

int Kk_0161AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    /* 0x0161AA  move.l #$fffb8000, $34(a2) */
    wr32(m, a2 + 0x34u, 0xFFFB8000u);
    /* 0x0161B2  btst.b #$0, $c(a2) */
    /* 0x0161B8  bne.b $161c2 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) {
        /* 0x0161BA  move.l #$48000, $34(a2) */
        wr32(m, a2 + 0x34u, 0x00048000u);
    }

    for (;;) {
        /* 0x0161C2  jsr $66de.w */
        push_long(m, r, 0x000161C6u);
        if (Kk_0066DE(m, r) != 0)
            return -1;
        /* 0x0161C6  bra.b $1615e */
        /* 0x01615E  tst.w $54(a2) */
        if (rd16(m, a2 + 0x54u) != 0u) {
            /* 0x016162  bne.b $161d0 */
            /* 0x0161D0  clr.w $5c(a2) */
            wr16(m, a2 + 0x5Cu, 0u);
            /* 0x0161D4  jmp $5d4a.w */
            r->pc = 0x00005D4Au;
            return 0;
        }
        /* 0x016164  tst.l $8(a2) */
        if ((int32_t)rd32(m, a2 + 8u) <= 0) {
            /* 0x016168  ble.b $161c8 */
            /* 0x0161C8  clr.w $5c(a2) */
            wr16(m, a2 + 0x5Cu, 0u);
            /* 0x0161CC  jmp $5a70.w */
            r->pc = 0x00005A70u;
            return 0;
        }
        /* 0x01616A (no capture reaches it yet, not counted) */
        return -1;
    }
}
