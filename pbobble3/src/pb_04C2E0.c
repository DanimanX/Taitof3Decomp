/* ROM 0x04C2E0: update bits 8..0 (9-bit attribute/palette field composed from SP+8, SP+10, SP+12) on words [start..end] (SP+4, SP+6) at 0x627400 + A5[-0x626] + start. */
#include "pb_auto.h"

int Pb_04C2E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                        /* 0x04C2E0 link.w a6,#$0 */
    uint32_t save_sp = a6_frame - 20u;
    uint16_t d0w, d1w, d2w, d7w;
    uint32_t a0;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                                  /* 0x04C2E4 movem.l d0-d2/d7/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[7]);
    wr32(m, save_sp + 16u, r->a[0]);

    d1w = rd16(m, a6_frame + 8u);                       /* 0x04C2E8 move.w $8(a6),d1 */
    a0 = 0x00627400u;                                   /* 0x04C2EC movea.l #$627400,a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x0626u); /* 0x04C2F2 adda.w -$626(a5),a0 */
    a0 += (uint32_t)(int32_t)(int16_t)d1w;              /* 0x04C2F6 adda.w d1,a0 */
    d7w = (uint16_t)(rd16(m, a6_frame + 0x0Au) - d1w);  /* 0x04C2F8..0x04C2FC move.w $a(a6),d7; sub.w d1,d7 */

    d0w = rd16(m, a6_frame + 0x0Cu);                    /* 0x04C2FE move.w $c(a6),d0 */
    d1w = rd16(m, a6_frame + 0x0Eu);                    /* 0x04C302 move.w $e(a6),d1 */
    d2w = rd16(m, a6_frame + 0x10u);                    /* 0x04C306 move.w $10(a6),d2 */
    d1w = (uint16_t)((d1w & 0xFF0Fu) | ((d0w & 0x0Fu) << 4)); /* 0x04C30A bfins d0,d1{24:4} */
    d1w = (uint16_t)((d1w & 0xFEFFu) | ((d2w & 0x01u) << 8)); /* 0x04C30E bfins d2,d1{23:1} */

    for (;;) {                                          /* 0x04C312..0x04C31A */
        d2w = rd16(m, a0);
        d2w = (uint16_t)((d2w & 0xFE00u) | (d1w & 0x01FFu)); /* 0x04C314 bfins d1,d2{23:9} */
        wr16(m, a0, d2w);                               /* 0x04C318 move.w d2,(a0)+ */
        a0 += 2u;
        if (d7w-- == 0u) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x04C31E movem.l (a7)+,d0-d2/d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[7] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[6] = rd32(m, a6_frame);                        /* 0x04C322 unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x04C324 rts */
    return 0;
}
