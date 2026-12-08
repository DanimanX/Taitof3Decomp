/* ROM 0x05E3F0: table lookup driven by the 16-step phase counter at $124(A4):
 * d3 = (word@($124,A4) >> 6) & $F, then d0/d1 get the two words at
 * $5E45A(d3*2) / $5E46A(d3*2), and the counter word is incremented. */
#include "gl_auto.h"

int Gl_05E3F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t idx;
    uint16_t w;
    int16_t  s;

    /* 0x05E3F0  move.w $124(a4),d3  (word op: high word of D3 untouched) */
    w = rd16(m, a4 + 0x0124u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)w;

    /* 0x05E3F4  asr.w #$6,d3  (arithmetic shift of the low word only) */
    s = (int16_t)(uint16_t)r->d[3];
    s >>= 6;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)(uint16_t)s;

    /* 0x05E3F6  andi.w #$f,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | ((uint32_t)r->d[3] & 0x000Fu);

    /* 0x05E3FA  move.w $5e45a(pc,d3.w),d0   EA = 0x05E45A + d3*2 */
    idx = (uint32_t)(uint16_t)r->d[3];
    w = rd16(m, 0x0005E45Au + idx * 2u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)w;

    /* 0x05E400  move.w $5e46a(pc,d3.w),d1   EA = 0x05E46A + d3*2 */
    w = rd16(m, 0x0005E46Au + idx * 2u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)w;

    /* 0x05E406  addq.w #$1,$124(a4) */
    wr16(m, a4 + 0x0124u, (uint16_t)(rd16(m, a4 + 0x0124u) + 1u));

    /* 0x05E40A  rts */
    r->a[7] = sp + 4u;
    return 0;
}
