/* ROM 0x070098: sample 2-byte cell in table A0 at coordinates (D2.w+D1.w, D3.w+D1.w), returning D0.b+0x80 and next byte<<6 in D1.w. */
#include "kk_auto.h"

int Kk_070098(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)(r->d[2] + d1w);                      /* 0x070098 add.w d1,d2 */
    uint16_t d3w = (uint16_t)(r->d[3] + d1w);                      /* 0x07009A add.w d1,d3 */
    uint32_t a0;
    uint8_t d0b;
    uint32_t d1;

    d3w = (uint16_t)((d3w + d3w) & 0xFF80u);                       /* 0x07009C..0x07009E add.w d3,d3 ; andi.w #$ff80,d3 */
    d2w = (uint16_t)((d2w >> 5) & 0xFFFEu);                        /* 0x0700A2..0x0700A4 lsr.w #$5,d2 ; andi.w #$fffe,d2 */
    d2w = (uint16_t)(d2w + d3w);                                   /* 0x0700A8 add.w d3,d2 */
    a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)d2w;                /* 0x0700AA adda.w d2,a0 */

    d0b = (uint8_t)(rd8(m, a0) + 0x80u);                           /* 0x0700AC..0x0700AE move.b (a0)+,d0 ; addi.b #$80,d0 */
    a0 += 1u;
    d1 = (uint32_t)rd8(m, a0);                                     /* 0x0700B2..0x0700B4 moveq #$0,d1 ; move.b (a0),d1 */
    d1 = set_word(d1, (uint16_t)(d1 << 6));                        /* 0x0700B6 lsl.w #$6,d1 */

    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                                 /* 0x0700B8 rts */
    return 0;
}
