/* ROM 0x083A64: bump the frame counter at A4+0x3A; while it is still < 20,
 * call the 0x02D784 helper with (D0,D1) = A4+0x64/A4+0x68, D3 = 12 and
 * D5 = counter>>2, using the ROM table at 0x0C056C as A0. */
#include "gl_auto.h"

int Gl_083A64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t cnt;

    /* 0x083A64  addq.w #$1,$3a(a4) */
    cnt = (uint16_t)(rd16(m, a4 + 0x003Au) + 1u);
    wr16(m, a4 + 0x003Au, cnt);

    /* 0x083A68  cmpi.w #$14,$3a(a4) ; 0x083A6E bpl.b $83A8C (skip when >= 20) */
    if ((int16_t)(uint16_t)(cnt - 20u) >= 0) {
        r->a[7] = sp + 4u;                         /* 0x083A8C rts */
        return 0;
    }

    /* 0x083A70  move.l $64(a4),d0 */
    r->d[0] = rd32(m, a4 + 0x0064u);
    /* 0x083A74  move.l $68(a4),d1 */
    r->d[1] = rd32(m, a4 + 0x0068u);
    /* 0x083A78  moveq #$c,d3 */
    r->d[3] = 0x0000000Cu;
    /* 0x083A7A  move.w $3a(a4),d5 (sign-extended) */
    r->d[5] = (uint32_t)(int32_t)(int16_t)cnt;
    /* 0x083A7E  asr.w #$2,d5 : only the low word shifts, high word untouched */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((int16_t)(uint16_t)(cnt) >> 2);
    /* 0x083A80  lea.l $c056c.l,a0 */
    r->a[0] = 0x000C056Cu;
    /* 0x083A86  jsr $2d784.l */
    push_long(m, r, 0x083A8Cu);
    Gl_02D784(m, r);

    /* 0x083A8C  rts */
    r->a[7] = sp + 4u;
    return 0;
}
