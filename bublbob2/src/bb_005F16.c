/* ROM 0x005F16: draw null-terminated text strings (0xFF end, 0x0A newline)
 * from script pointer SP+4: each record gives column, row, palette/attr
 * byte, and characters (8x8 tiles from 0x0F5480 into 0x630000 and attr
 * Stack fix: movem.l save at entry.
 * words into 0x61C000). */
#include "bb_auto.h"

int Bb_005F16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2], sv_d3 = r->d[3];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2], sv_a3 = r->a[3];
    uint32_t a0 = rd32(m, sp + 4u);            /* 0x005F1A movea.l $24(a7),a0 */
    uint32_t a1, a2, a3, d1, d3;
    uint16_t attr, d0w, d2w, d3w;
    uint8_t b, ch;
    int i;

    push_movem(m, r, 0x0F0Fu);                 /* 0x005F16 movem.l d0-d3/a0-a3,-(a7) */
    for (;;) {
        b = rd8(m, a0++);                      /* 0x005F1E-0x005F24 */
        if (b == 0xFFu)                        /* 0x005F26 cmpi.b #$ff,d0 ; beq */
            break;
        d2w = (uint16_t)(b & 0x3Fu);           /* 0x005F2E-0x005F32 */
        d0w = (uint16_t)(d2w << 5);            /* 0x005F34 */
        d3w = (uint16_t)(rd8(m, a0++) & 0x3Fu); /* 0x005F36-0x005F38 */
        d0w = (uint16_t)((d0w + (d3w & 0x1Fu)) << 5); /* 0x005F3C-0x005F44 */
        a1 = 0x00630000u | d0w;                /* 0x005F46 movea.l d0,a1 */
        d1 = a1;                               /* 0x005F48 move.l a1,d1 */
        d3w = (uint16_t)((d3w << 6) + d2w);    /* 0x005F4A-0x005F4C */
        a3 = 0x0061C000u + (uint32_t)d3w * 2u; /* 0x005F4E lea $61c000(d3.w*2),a3 */
        d3 = a3;                               /* 0x005F56 move.l a3,d3 */
        attr = (uint16_t)((uint16_t)rd8(m, a0++) << 9); /* 0x005F58-0x005F5C */

        for (;;) {
            ch = rd8(m, a0++);                 /* 0x005F5E move.b (a0)+,d2 */
            if (ch == 0u)                      /* 0x005F60 beq */
                break;
            if (ch == 0x0Au) {                 /* 0x005F62 cmpi.b #$a,d2 ; bne */
                d1 += 0x20u;                   /* 0x005F68 */
                a1 = d1;                       /* 0x005F6E */
                d3 += 0x80u;                   /* 0x005F70 */
                a3 = d3;                       /* 0x005F76 */
            } else {
                a2 = 0x000F5480u + ((uint32_t)ch << 5); /* 0x005F7A-0x005F80 */
                for (i = 0; i < 8; i++) {      /* 0x005F88-0x005F96 */
                    wr32(m, a1, rd32(m, a2));
                    a2 += 4u;
                    a1 += 4u;
                }
                a1 += 0x3E0u;                  /* 0x005F98 adda.w #$3e0,a1 */
                wr16(m, a3, attr);             /* 0x005F9C move.w d0,(a3)+ */
                a3 += 2u;
            }
        }
    }

    {   /* 0x005FA0 movem.l (a7)+,d0-d3/a0-a3 */
        uint32_t base = r->a[7];
        r->d[0] = rd32(m, base + 0x00u); r->d[1] = rd32(m, base + 0x04u);
        r->d[2] = rd32(m, base + 0x08u); r->d[3] = rd32(m, base + 0x0Cu);
        r->a[0] = rd32(m, base + 0x10u); r->a[1] = rd32(m, base + 0x14u);
        r->a[2] = rd32(m, base + 0x18u); r->a[3] = rd32(m, base + 0x1Cu);
    }
    (void)sv_d0; (void)sv_d1; (void)sv_d2; (void)sv_d3;
    (void)sv_a0; (void)sv_a1; (void)sv_a2; (void)sv_a3;
    r->a[7] = sp + 4u;                         /* 0x005FA4 rts */
    return 0;
}
