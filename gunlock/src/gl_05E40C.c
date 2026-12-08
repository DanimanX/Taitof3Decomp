/* ROM 0x05E40C: index two 16-word tables with (word@$124(A4) >> 6) & $F, put the
 * two words into the LOW words of D0/D1 (high words preserved), bump the counter. */
#include "gl_auto.h"

int Gl_05E40C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t w, idx;

    /* 0x05E40C  move.w $124(a4),d3 -- .w load touches only D3's low word */
    w = rd16(m, a4 + 0x0124u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | w;

    /* 0x05E410  asr.w #$6,d3 -- arithmetic shift of the low word only */
    w = (uint32_t)(uint16_t)(((int16_t)(uint16_t)r->d[3]) >> 6);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | w;

    /* 0x05E412  andi.w #$f,d3 -- table index 0..15 */
    w &= 0x000Fu;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | w;
    idx = w;

    /* 0x05E416  move.w $5e45a(pc,d3.w*2),d0 -- low word only, high preserved */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x0005E45Au + 2u * idx);

    /* 0x05E41C  move.w $5e47a(pc,d3.w*2),d1 -- low word only, high preserved */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, 0x0005E47Au + 2u * idx);

    /* 0x05E422  addq.w #$1,$124(a4) -- memory only, no register change */
    wr16(m, a4 + 0x0124u, (uint16_t)(rd16(m, a4 + 0x0124u) + 1u));

    /* 0x05E426  rts */
    r->a[7] = sp + 4u;
    return 0;
}
