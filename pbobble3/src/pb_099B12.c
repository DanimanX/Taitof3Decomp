/* ROM 0x099B12: wait for (A5-0x03EE & 6) == 6 unless A5+0x30E2 != 0, then init object A4 and advance state to 0x099B5A. */
#include "pb_auto.h"

int Pb_099B12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t d0;

    if (rd8(m, a5 + 0x30E2u) != 0u) {               /* 0x099B12..0x099B16 tst.b $30e2(a5) ; bne.w $99cb4 */
        wr32(m, a6, 0u);                            /* 0x099CB4 clr.l (a6) */
        r->a[7] += 4u;                              /* 0x099CB6 rts */
        return 0;
    }

    d0 = rd32(m, a5 - 0x03EEu) & 0x00000006u;       /* 0x099B1A..0x099B1E move.l -$3ee(a5), d0 ; andi.l #$6, d0 */
    r->d[0] = d0;
    if (d0 != 0x00000006u) {                        /* 0x099B24..0x099B2A cmpi.l #$6, d0 ; bne.b $99b0a */
        wr32(m, a6, 0x00099B12u);                   /* 0x099B0A move.l #$99b12, (a6) */
        r->a[7] += 4u;                              /* 0x099B10 rts */
        return 0;
    }

    wr16(m, a4 + 0x08u, 0x00A0u);                   /* 0x099B2C move.w #$a0, $8(a4) */
    wr16(m, a4 + 0x0Cu, 0xFFF0u);                   /* 0x099B32 move.w #$fff0, $c(a4) */
    wr16(m, a4 + 0x0Au, 0u);                        /* 0x099B38 clr.w $a(a4) */
    wr16(m, a4 + 0x0Eu, 0u);                        /* 0x099B3C clr.w $e(a4) */
    wr32(m, a4 + 0x10u, 0u);                        /* 0x099B40 clr.l $10(a4) */
    wr32(m, a4 + 0x14u, 0x00040000u);               /* 0x099B44 move.l #$40000, $14(a4) */
    wr16(m, a4 + 0x22u, 0x01A2u);                   /* 0x099B4C move.w #$1a2, $22(a4) */
    wr32(m, a6, 0x00099B5Au);                       /* 0x099B52 move.l #$99b5a, (a6) */
    r->a[7] += 4u;                                  /* 0x099B58 rts */
    return 0;
}
