/* ROM 0x001BAA: apply tile-edge auto-shading over the 40x26 padded block-map
 * Fixed (stack pass 2): writes its movem.l d0-d3/a0-a2 frame.
 * buffer at SP+4: replace tile 2 or >= 9 based on a 3-bit neighbor mask
 * (left, down-left, down < 2) via the 8-byte table at 0x001C1C. */
#include "bb_auto.h"

int Bb_001BAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2], sv_d3 = r->d[3];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2];
    uint32_t a0 = rd32(m, sp + 0x04u) + 2u;    /* 0x001BAE-0x001BB6 */
    uint32_t a2 = 0x00001C1Cu;                 /* 0x001BB2 lea $1c1c(pc),a2 */
    uint16_t d0 = 0x19u;                       /* 0x001BBA move.w #$19,d0 */

    /* Whalefix: write the movem.l d0-d3/a0-a2 frame this routine pushes. */
    r->a[7] = sp - 28u;                        /* 0x001BAA movem.l d0-d3/a0-a2,-(a7) */
    wr32(m, sp - 28u, sv_d0);
    wr32(m, sp - 24u, sv_d1);
    wr32(m, sp - 20u, sv_d2);
    wr32(m, sp - 16u, sv_d3);
    wr32(m, sp - 12u, sv_a0);
    wr32(m, sp - 8u, sv_a1);
    wr32(m, sp - 4u, sv_a2);

    for (;;) {
        uint32_t a1 = a0;                      /* 0x001BBE movea.l a0,a1 */
        uint16_t d1 = 0x23u;                   /* 0x001BC0 move.w #$23,d1 */

        for (;;) {
            uint8_t cur = rd8(m, a1);
            if (cur == 2u || ((uint8_t)(cur - 9u) & 0x80u) == 0u) { /* 0x001BC4-0x001BCE */
                uint8_t d3 = ((uint8_t)(rd8(m, a1 - 1u) - 2u) & 0x80u) ? 0xFFu : 0u; /* 0x001BD0-0x001BD8 */
                d3 = (uint8_t)(d3 << 2);       /* 0x001BDA lsl.b #$2,d3 */
                if (d0 == 0u) {                /* 0x001BDC-0x001BDE tst.w d0 ; bne */
                    uint8_t d2 = (uint8_t)((int8_t)d3 >> 1); /* 0x001BE0-0x001BE2 asr.b #1,d2 */
                    d3 = (uint8_t)(d3 + d2);   /* 0x001BE4 add.b d2,d3 */
                } else {
                    uint8_t d2 = ((uint8_t)(rd8(m, a1 + 0x27u) - 2u) & 0x80u) ? 0xFFu : 0u; /* 0x001BE8-0x001BEE */
                    d2 = (uint8_t)(d2 + d2);   /* 0x001BF0 add.b d2,d2 */
                    d3 = (uint8_t)(d3 + d2);   /* 0x001BF2 add.b d2,d3 */
                    d2 = ((uint8_t)(rd8(m, a1 + 0x28u) - 2u) & 0x80u) ? 0xFFu : 0u; /* 0x001BF4-0x001BFA */
                    d3 = (uint8_t)(d3 + d2);   /* 0x001BFC add.b d2,d3 */
                }
                d3 = (uint8_t)(-(int8_t)d3);   /* 0x001BFE neg.b d3 */
                if (d3 != 0u) {                /* 0x001C00 beq */
                    wr8(m, a1, rd8(m, a2 + (uint32_t)d3)); /* 0x001C02 move.b (a2,d3.w),(a1) */
                }
            }
            a1 += 1u;                          /* 0x001C06 adda.w #$1,a1 */
            if (d1-- == 0u)                    /* 0x001C0A dbra d1,$1bc4 */
                break;
        }
        a0 += 0x28u;                           /* 0x001C0E adda.w #$28,a0 */
        if (d0-- == 0u)                        /* 0x001C12 dbra d0,$1bbe */
            break;
    }

    r->d[0] = sv_d0;                           /* 0x001C16 movem.l (a7)+,d0-d3/a0-a2 */
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->d[3] = sv_d3;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[2] = sv_a2;
    r->a[7] = sp + 4u;                         /* 0x001C1A rts */
    return 0;
}
