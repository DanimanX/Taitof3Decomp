/* ROM 0x0059C4: write 2x2 tile entries from table 0x005A16 for each byte of NUL-terminated string 8(A6) to tilemap C(A6) with attribute 10(A6). */
#include "pb_auto.h"

int Pb_0059C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t save_sp = a6 - 24u;
    uint32_t a0, a1, a2, a3;
    uint16_t d0_w, d1_w;

    wr32(m, a6, r->a[6]);                               /* 0x0059C4 link.w a6, #$0 */
    r->a[7] = save_sp;                                  /* 0x0059C8 movem.l d0-d1/a0-a3, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);
    wr32(m, save_sp + 20u, r->a[3]);

    a0 = rd32(m, a6 + 12u);                             /* 0x0059CC movea.l $c(a6), a0 */
    a1 = rd32(m, a6 + 8u);                              /* 0x0059D0 movea.l $8(a6), a1 */
    a2 = 0x00005A16u;                                   /* 0x0059D4 lea.l $5a16.l, a2 */
    d0_w = rd16(m, a6 + 16u);                           /* 0x0059DA move.w $10(a6), d0 */
    d0_w = (uint16_t)(d0_w << 8);                       /* 0x0059DE lsl.w #$8, d0 */
    d0_w = (uint16_t)(d0_w + d0_w);                     /* 0x0059E0 add.w d0, d0 */

    for (;;) {
        uint8_t ch = rd8(m, a1++);                      /* 0x0059E2..0x0059E4 clr.w d1 ; move.b (a1)+, d1 */
        if (ch == 0u) {                                 /* 0x0059E6 beq.w $5a0e */
            break;
        }
        d1_w = (uint16_t)((uint16_t)ch << 2);           /* 0x0059EA lsl.w #$2, d1 */
        a3 = rd32(m, a2 + (uint32_t)d1_w);              /* 0x0059EC movea.l (a2, d1.w), a3 */
        d0_w = (uint16_t)((d0_w & 0xFF00u) | rd8(m, a3 + 5u)); /* 0x0059F0 move.b $5(a3), d0 */
        wr16(m, a0 + 0x80u, d0_w);                      /* 0x0059F4 move.w d0, $80(a0) */
        d0_w = (uint16_t)((d0_w & 0xFF00u) | rd8(m, a3 + 1u)); /* 0x0059F8 move.b $1(a3), d0 */
        wr16(m, a0, d0_w);                              /* 0x0059FC move.w d0, (a0)+ */
        a0 += 2u;
        d0_w = (uint16_t)((d0_w & 0xFF00u) | rd8(m, a3 + 7u)); /* 0x0059FE move.b $7(a3), d0 */
        wr16(m, a0 + 0x80u, d0_w);                      /* 0x005A02 move.w d0, $80(a0) */
        d0_w = (uint16_t)((d0_w & 0xFF00u) | rd8(m, a3 + 3u)); /* 0x005A06 move.b $3(a3), d0 */
        wr16(m, a0, d0_w);                              /* 0x005A0A move.w d0, (a0)+ */
        a0 += 2u;
    }

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x005A0E movem.l (a7)+, d0-d1/a0-a3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[3] = rd32(m, save_sp + 20u);
    r->a[6] = rd32(m, a6);                              /* 0x005A12 unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x005A14 rts */
    return 0;
}
