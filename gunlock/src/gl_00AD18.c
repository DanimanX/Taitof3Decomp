/* ROM 0x00AD18: compute a table index from D2/D3, read two bytes at A0+index into D0 (+0x80 bias) and D1 (<<5). */
#include "gl_auto.h"

int Gl_00AD18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t a0 = r->a[0];
    uint32_t sp = r->a[7];

    /* 0x00AD18 moveq #$10, d1 */
    d1 = 0x00000010u;
    /* 0x00AD1A add.w d1, d2 */
    d2 = (d2 & 0xFFFF0000u) | ((d2 + d1) & 0xFFFFu);
    /* 0x00AD1C add.w d1, d3 */
    d3 = (d3 & 0xFFFF0000u) | ((d3 + d1) & 0xFFFFu);
    /* 0x00AD1E add.w d3, d3 */
    d3 = (d3 & 0xFFFF0000u) | ((d3 + d3) & 0xFFFFu);
    /* 0x00AD20 add.w d3, d3 */
    d3 = (d3 & 0xFFFF0000u) | ((d3 + d3) & 0xFFFFu);
    /* 0x00AD22 andi.w #$ff80, d3 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d3 & 0xFF80u);
    /* 0x00AD26 lsr.w #$4, d2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) >> 4);
    /* 0x00AD28 andi.w #$fffe, d2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 & 0xFFFEu);
    /* 0x00AD2C add.w d3, d2 */
    d2 = (d2 & 0xFFFF0000u) | ((d2 + d3) & 0xFFFFu);
    /* 0x00AD2E adda.w d2, a0 (sign-extended word) */
    a0 += (int16_t)(uint16_t)d2;
    /* 0x00AD30 move.b (a0)+, d0 (low byte only) */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, a0);
    a0 += 1u;
    /* 0x00AD32 addi.b #$80, d0 (low byte only) */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((d0 & 0xFFu) + 0x80u);
    /* 0x00AD36 moveq #$0, d1 */
    d1 = 0u;
    /* 0x00AD38 move.b (a0), d1 */
    d1 = (uint32_t)rd8(m, a0);
    /* 0x00AD3A lsl.w #$5, d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) << 5);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                              /* 0x00AD3C rts */
    return 0;
}
