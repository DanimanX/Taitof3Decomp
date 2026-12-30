/* ROM 0x0AE036: advance sprite animation frame (D3.b) and delay timer (D4.b) in table 0x0C80DC[D2.w] -> A1, D2.w. */
#include "pb_auto.h"

int Pb_0AE036(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint32_t a1;
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint16_t d2w;
    uint8_t d0b, d1b, d3b, d4b;

    r->a[7] = save_sp;                              /* 0x0AE036 movem.l d0-d1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);

    a1 = rd32(m, (uint32_t)(0x000C80DC + (int32_t)(int16_t)(uint16_t)d2 * 4)); /* 0x0AE03A..0x0AE040 */
    d2w = rd16(m, a1);                              /* 0x0AE044 move.w (a1)+, d2 */
    a1 += 2u;
    if (d2w == 0xFFFFu) {                           /* 0x0AE046..0x0AE04A cmpi.w #$ffff, d2 ; bne */
        d2w = (uint16_t)((uint16_t)rd8(m, r->a[0] + 2u) - 1u + 0x0108u); /* 0x0AE04C..0x0AE056 */
        d2 = (uint32_t)d2w;
    } else {
        d2 = set_word(d2, d2w);
    }

    d0b = rd8(m, a1++);                             /* 0x0AE05A move.b (a1)+, d0 */
    if (d0b == 0u) {                                /* 0x0AE05C beq.b $ae088 */
        d2 = set_word(d2, 0xFFFFu);                 /* 0x0AE088 move.w #$ffff, d2 */
    } else {
        d1b = rd8(m, a1++);                         /* 0x0AE05E move.b (a1)+, d1 */
        d3b = (uint8_t)d3;
        d4b = (uint8_t)d4;
        if (d1b == 0u || d1b <= d4b) {              /* 0x0AE060..0x0AE066 beq/bcs */
            d4b = 0u;                               /* 0x0AE06E clr.b d4 */
            d3b = (uint8_t)(d3b + 1u);              /* 0x0AE070 addi.b #$1, d3 */
        } else {
            d4b = (uint8_t)(d4b + 1u);              /* 0x0AE068 addi.b #$1, d4 */
        }
        if (d0b == d3b || d0b < d3b) {              /* 0x0AE074..0x0AE078 cmp.b d3,d0 ; beq ; bcc */
            d4b = 0u;                               /* 0x0AE07A clr.b d4 */
            d3b = 0u;                               /* 0x0AE07C clr.b d3 */
        }
        d3 = (d3 & 0xFFFFFF00u) | d3b;
        d4 = (d4 & 0xFFFFFF00u) | d4b;
        a1 = rd32(m, a1 + (uint32_t)d3b * 4u);      /* 0x0AE07E..0x0AE082 */
    }

    r->a[1] = a1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0AE08C movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;                              /* 0x0AE090 rts */
    return 0;
}
