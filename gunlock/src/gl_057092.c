/* ROM 0x057092: 4-way dispatch on (byte at A5-0x34EF) & 3 through the jump
 * table at 0x570A4; each case fills object A4+0x110 with a Work RAM pointer. */
#include "gl_auto.h"

int Gl_057092(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t idx, off;
    uint16_t w;

    /* 0x057092  move.b -$34ef(a5),d0  (byte op: only the low byte changes) */
    w = (uint16_t)((r->d[0] & 0xFFFF0000u) >> 16);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)rd8(m, a5 - 0x34EFu);
    (void)w;

    /* 0x057096  andi.w #$3,d0 */
    idx = r->d[0] & 3u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | idx;

    /* 0x05709A  move.w $570a4(pc,d0.w),d0 : jump-table offset word
     * (ext word 0x0208: word index, scale 2 -> base 0x5709C+8, index*2) */
    off = rd16(m, 0x0570A4u + idx * 2u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | off;

    /* 0x0570A0  jmp $570a4(pc,d0.w)  (ext word 0x0002: scale 1, byte offset;
     * tail jump, SP unchanged) */
    switch (idx) {
    case 1:
        /* 0x0570AC  lea -$34ec(a5),a1 ; 0x0570B0 move.l a1,$110(a4) */
        r->a[1] = a5 - 0x34ECu;
        wr32(m, a4 + 0x0110u, r->a[1]);
        break;
    case 2:
        /* 0x0570B6  lea -$33ec(a5),a1 ; 0x0570BA move.l a1,$110(a4) */
        r->a[1] = a5 - 0x33ECu;
        wr32(m, a4 + 0x0110u, r->a[1]);
        break;
    default:
        /* 0x05710C (inside 0x057118): tail jump, no capture reaches it yet
         * and 0x057118 is not translated -> 0x0570A4 (index 0/3) */
        return -1;
    }

    /* 0x0570B0/0x0570BA followed by 0x0570B4/0x0570BE rts */
    r->a[7] = sp + 4u;
    return 0;
}
