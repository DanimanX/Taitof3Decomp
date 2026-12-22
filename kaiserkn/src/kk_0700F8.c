/* ROM 0x0700F8: decode a signed 16-bit value from a table at A0, indexed by D0*D3*128 */
#include "kk_auto.h"

int Kk_0700F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t a0 = r->a[0];
    uint32_t byte_val;

    /* DATA 0x0700E6-0x070165: 64 word offsets read by 0x0700DE move.w $700e6(pc,d0.w),d0 ; jmp $700e6(pc,d0.w) with
     * index (max + 0x20) >> 6 below 0x1000 >> 6; the entry 0x0700F8 is inside it, the code of scale 1 starts at 0x070166 */
    /* 0x070166  lsl.w #$6, d3 */
    d3 = (d3 << 6) & 0xFFFFu;

    /* 0x070168  add.w d3, d2 */
    d2 = (d2 + d3) & 0xFFFFu;

    /* 0x07016A  add.w d2, d2 */
    d2 = (d2 << 1) & 0xFFFFu;

    /* 0x07016C  adda.w d2, a0 */
    a0 = (a0 + (int16_t)d2) & 0xFFFFFFFFu;

    /* 0x07016E  move.b (a0)+, d0 */
    byte_val = rd8(m, a0);
    d0 = byte_val;
    a0 = (a0 + 1u) & 0xFFFFFFFFu;

    /* 0x070170  addi.b #$80, d0 */
    d0 = (d0 + 0x80u) & 0xFFu;

    /* 0x070174  neg.b d0 */
    d0 = (uint32_t)(-(int8_t)d0) & 0xFFu;

    /* 0x070176  moveq #$0, d1 */
    r->d[1] = 0u;

    /* 0x070178  move.b (a0), d1 */
    r->d[1] = rd8(m, a0);

    /* 0x07017A  rts */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)d0;
    r->d[2] = set_word(r->d[2], (uint16_t)d2);
    r->d[3] = set_word(r->d[3], (uint16_t)d3);
    r->a[0] = a0;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
