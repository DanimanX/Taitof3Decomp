/* ROM 0x007B5C: Pop word arg, clear bit 4 of 0x2(A2), set 0x12(A3) to 0x10 (or 0x12 if 0x14(A3) != 6), and resolve animation pointer in A1 via table 0x08B250[D0][0x56(A3)] up to 0x007B88 (RTS). */
#include "kk_auto.h"

int Kk_007B5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1, a2 = r->a[2], a3 = r->a[3];
    int32_t idx;
    uint16_t d0w;

    /* 0x007B5C  addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x007B5E  bclr.b #$4, $2(a2) */
    wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & ~0x10u));
    /* 0x007B64  move.w #$10, $12(a3) */
    wr16(m, a3 + 0x12u, 0x0010u);
    /* 0x007B6A  cmpi.w #$6, $14(a3) */
    /* 0x007B70  beq.b $7b76 */
    if (rd16(m, a3 + 0x14u) != 0x0006u) {
        /* 0x007B72  addq.w #$2, $12(a3) */
        wr16(m, a3 + 0x12u, (uint16_t)(rd16(m, a3 + 0x12u) + 2u));
    }
    /* 0x007B76  lea.l $8b250.l, a1 */
    a1 = 0x0008B250u;
    /* 0x007B7C  movea.l (a1, d0.w * 4), a1 */
    idx = (int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4;
    a1 = rd32(m, (uint32_t)((int32_t)a1 + idx));
    /* 0x007B80  move.w $56(a3), d0 */
    d0w = rd16(m, a3 + 0x56u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x007B84  movea.l (a1, d0.w * 4), a1 */
    idx = (int32_t)(int16_t)d0w * 4;
    r->a[1] = rd32(m, (uint32_t)((int32_t)a1 + idx));
    /* 0x007B88  rts (capture stops at 0x007B88) */
    return 0;
}
