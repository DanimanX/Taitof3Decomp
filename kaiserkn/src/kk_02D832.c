/* ROM 0x02D832: task segment; pop return address into A4, pick move/action ID from opponent state ([[A2+0x2C]+0x58]) and distance D2.w (0x07 if nonzero; else 0x3E for D2<=0x60, 0x41 for D2<=0xA0, 0x42 otherwise), then call 0x02A96A (yields via 0x000A86). */
#include "kk_auto.h"

int Kk_02D832(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ptr;
    uint16_t d2w = (uint16_t)r->d[2];

    switch (r->pc) {
    case 0x02D832u:
        break;
    default:
        return -1;
    }

    r->a[4] = rd32(m, r->a[7]);                        /* 0x02D832 movem.l (a7)+, a4 */
    r->a[7] += 4u;

    ptr = rd32(m, r->a[2] + 0x2Cu);                    /* 0x02D836 tst.w ([$2c, a2], $58) */
    if (rd16(m, ptr + 0x58u) != 0u) {                  /* 0x02D83E bne.b $2d860 */
        r->d[0] = 0x00000007u;                         /* 0x02D860 moveq #$7, d0 */
        push_long(m, r, 0x0002D868u);                  /* 0x02D862 jsr $2a96a.l */
        r->pc = 0x02A96Au;
        return Kk_02A96A(m, r);
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x003Eu;       /* 0x02D840 move.w #$3e, d0 */
    if (d2w > 0x0060u) {                               /* 0x02D844..0x02D848 cmpi.w #$60, d2 ; bls.b $2d858 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0041u;   /* 0x02D84A move.w #$41, d0 */
        if (d2w > 0x00A0u) {                           /* 0x02D84E..0x02D852 cmpi.w #$a0, d2 ; bls.b $2d858 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0042u; /* 0x02D854 move.w #$42, d0 */
        }
    }
    push_long(m, r, 0x0002D85Eu);                      /* 0x02D858 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    return Kk_02A96A(m, r);
}
