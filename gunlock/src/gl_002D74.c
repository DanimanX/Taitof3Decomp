/* ROM 0x002D74: Queue palette copy command (cmd 0) converting RGB555 entries minus bias D2.b */
#include "gl_auto.h"

int Gl_002D74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d1 = r->d[1] & 0xFFFFu;             /* 0x002D7C andi.l #$ffff, d1 */
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t d2, d3, d4;
    uint16_t d7;

    r->a[7] = sp - 36u;                          /* 0x002D74 movem.l d0-d5/d7/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[7]);
    wr32(m, r->a[7] + 28u, r->a[0]);
    wr32(m, r->a[7] + 32u, r->a[1]);

    wr8(m, a5 - 0x6A68u, 0xFFu);                 /* 0x002D78 st.b -$6a68(a5) */
    a1 = rd32(m, a5 - 0x5DA4u);                  /* 0x002D88 movea.l -$5da4(a5), a1 */
    d4 = a1 + (d1 * 4u);                         /* 0x002D82..0x002D8E */
    if (d4 > 0x00402250u) {                      /* 0x002D90..0x002DA0 (no capture reaches it yet, not counted) */
        wr8(m, a5 - 0x6A68u, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }

    wr16(m, a1, 0u);                             /* 0x002DA2 move.w #0, (a1)+ */
    wr16(m, a1 + 2u, (uint16_t)d1);              /* 0x002DA6 move.w d1, (a1)+ */
    wr16(m, a1 + 4u, (uint16_t)r->d[0]);         /* 0x002DA8 move.w d0, (a1)+ */
    a1 += 8u;                                    /* 0x002DAA addq.l #2, a1 */

    d7 = (uint16_t)d1;                           /* 0x002DAC move.w d1, d7 */
    d2 = r->d[2] & 0xFFu;                        /* 0x002DAE andi.l #$ff, d2 */
    d3 = d2 << 8;                                /* 0x002DB4..0x002DBA */
    d4 = d2;
    d2 <<= 16;                                   /* 0x002DB8 swap d2 */

    do {                                         /* 0x002DBC..0x002DF8 */
        uint16_t w = rd16(m, a0);
        uint32_t r_val, g_val, b_val;

        a0 += 2u;
        r_val = rd32(m, 0x0029A8u + (uint32_t)((w & 0x7C00u) >> 10) * 4u) - d2;
        if ((int32_t)r_val < 0) {
            r_val = 0u;
        }
        g_val = rd32(m, 0x002A28u + (uint32_t)((w & 0x03E0u) >> 5) * 4u) - d3;
        if ((int32_t)g_val >= 0) {
            r_val += g_val;
        }
        b_val = rd32(m, 0x002AA8u + (uint32_t)(w & 0x001Fu) * 4u) - d4;
        if ((int32_t)b_val >= 0) {
            r_val += b_val;
        }
        wr32(m, a1, r_val);
        a1 += 4u;
    } while (d7-- != 0u);

    wr32(m, a5 - 0x5DA4u, a1);                   /* 0x002DFC move.l a1, -$5da4(a5) */
    wr8(m, a5 - 0x6A68u, 0u);                    /* 0x002E00 sf.b -$6a68(a5) */
    r->a[7] = sp + 4u;                           /* 0x002E04..0x002E08 movem.l; rts */
    return 0;
}
