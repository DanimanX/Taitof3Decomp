/* ROM 0x066F60: write 2x2 tile entries from table 0x006FB2 for each byte of NUL-terminated string 8(A6) to tilemap C(A6) with attribute 10(A6). */
#include "pb_auto.h"

int Pb_066F60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t save_sp = a6 - 24u;
    uint32_t a0, a1, a2, a3;
    uint16_t d0_w, d1_w;

    wr32(m, a6, r->a[6]);                               /* 0x066F60 link.w a6, #$0 */
    r->a[7] = save_sp;                                  /* 0x066F64 movem.l d0-d1/a0-a3, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);
    wr32(m, save_sp + 20u, r->a[3]);

    a0 = rd32(m, a6 + 12u);                             /* 0x066F68 movea.l $c(a6), a0 */
    a1 = rd32(m, a6 + 8u);                              /* 0x066F6C movea.l $8(a6), a1 */
    a2 = 0x00006FB2u;                                   /* 0x066F70 lea.l $6fb2.l, a2 */
    d0_w = rd16(m, a6 + 16u);                           /* 0x066F76 move.w $10(a6), d0 */
    d0_w = (uint16_t)(d0_w << 8);                       /* 0x066F7A lsl.w #$8, d0 */
    d0_w = (uint16_t)(d0_w + d0_w);                     /* 0x066F7C add.w d0, d0 */

    for (;;) {
        uint8_t ch = rd8(m, a1++);                      /* 0x066F7E..0x066F80 clr.w d1 ; move.b (a1)+, d1 */
        if (ch == 0u) {                                 /* 0x066F82 beq.w $66faa */
            break;
        }
        d1_w = (uint16_t)((uint16_t)ch << 2);           /* 0x066F86 lsl.w #$2, d1 */
        a3 = rd32(m, a2 + (uint32_t)d1_w);              /* 0x066F88 movea.l (a2, d1.w), a3 */
        d0_w = (uint16_t)((d0_w & 0xFF00u) | rd8(m, a3 + 5u)); /* 0x066F8C move.b $5(a3), d0 */
        wr16(m, a0 + 0x80u, d0_w);                      /* 0x066F90 move.w d0, $80(a0) */
        d0_w = (uint16_t)((d0_w & 0xFF00u) | rd8(m, a3 + 1u)); /* 0x066F94 move.b $1(a3), d0 */
        wr16(m, a0, d0_w);                              /* 0x066F98 move.w d0, (a0)+ */
        a0 += 2u;
        d0_w = (uint16_t)((d0_w & 0xFF00u) | rd8(m, a3 + 7u)); /* 0x066F9A move.b $7(a3), d0 */
        wr16(m, a0 + 0x80u, d0_w);                      /* 0x066F9E move.w d0, $80(a0) */
        d0_w = (uint16_t)((d0_w & 0xFF00u) | rd8(m, a3 + 3u)); /* 0x066FA2 move.b $3(a3), d0 */
        wr16(m, a0, d0_w);                              /* 0x066FA6 move.w d0, (a0)+ */
        a0 += 2u;
    }

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x066FAA movem.l (a7)+, d0-d1/a0-a3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[3] = rd32(m, save_sp + 20u);
    r->a[6] = rd32(m, a6);                              /* 0x066FAE unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x066FB0 rts */
    return 0;
}
