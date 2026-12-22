/* ROM 0x00272C: draw the tile block A1 (width-1, height-1, tiles) at A0 with attribute D0. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

int Kk_00272C(const f3mem_t *m, f3regs_t *r)
{
    r->d[2] = 0u;                                                    /* 0x00272C moveq #$0, d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]);                  /* 0x00272E move.w d2, d1 */
    push_long(m, r, r->a[2]);                                        /* 0x002730 movem.l d3/a2, -(a7) */
    push_long(m, r, r->d[3]);
    r->d[2] = set_byte(r->d[2], (uint8_t)(rd8(m, r->a[1])));         /* 0x002734 move.b (a1)+, d2 */
    r->a[1] += 1u;
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[1])));         /* 0x002736 move.b (a1)+, d1 */
    r->a[1] += 1u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x1FFu));       /* 0x002738 andi.w #$1ff, d0 */
L_00273C:
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[2]);                  /* 0x00273C move.w d2, d3 */
    r->a[2] = r->a[0];                                               /* 0x00273E movea.l a0, a2 */
L_002740:
    wr16(m, r->a[2], (uint16_t)r->d[0]);                             /* 0x002740 move.w d0, (a2)+ */
    r->a[2] += 2u;
    wr16(m, r->a[2], rd16(m, r->a[1]));                              /* 0x002742 move.w (a1)+, (a2)+ */
    r->a[1] += 2u;
    r->a[2] += 2u;
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));           /* 0x002744 dbra d3, $2740 */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_002740;
    r->a[0] = r->a[0] + 0x80u;                                       /* 0x002748 lea.l $80(a0), a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x00274C dbra d1, $273c */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_00273C;
    r->d[3] = rd32(m, r->a[7]);                                      /* 0x002750 movem.l (a7)+, d3/a2 */
    r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);                                        /* 0x002754 rts */
    r->a[7] += 4u;
    return 0;
}
