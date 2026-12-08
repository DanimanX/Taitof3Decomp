/* ROM 0x05E428: D0/D1 = two ROM word tables indexed by bits 6-9 of the counter word at A4+$124, then that counter is incremented. */
#include "gl_auto.h"

int Gl_05E428(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4  = r->a[4];
    uint32_t sp  = r->a[7];
    uint32_t cnt = rd16(m, a4 + 0x0124u);
    uint32_t idx;

    /* 0x05E428  move.w $124(a4),d3 : word load, only the low half of D3 changes */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | cnt;

    /* 0x05E42C  asr.w #$6,d3 : arithmetic word shift, high half of D3 untouched */
    r->d[3] = (r->d[3] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((int16_t)(uint16_t)r->d[3] >> 6);

    /* 0x05E42E  andi.w #$f,d3 : keep bits 0-3 of the low half -> index 0..15 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) |
              ((r->d[3] & 0x0000FFFFu) & 0x000Fu);

    idx = r->d[3] & 0x000Fu;

    /* 0x05E432  move.w $5e45a(pc,d3.w),d0 : D0 = table0[index], index scaled by 2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x0005E45Au + idx * 2u);

    /* 0x05E438  move.w $5e48a(pc,d3.w),d1 : D1 = table1[index], index scaled by 2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, 0x0005E48Au + idx * 2u);

    /* 0x05E43E  addq.w #$1,$124(a4) : memory read-modify-write, no register touched */
    wr16(m, a4 + 0x0124u, (uint16_t)(cnt + 1u));

    /* 0x05E442  rts : the return address at (SP) is popped */
    r->a[7] = sp + 4u;
    return 0;
}
