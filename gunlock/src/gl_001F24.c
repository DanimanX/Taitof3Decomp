/* ROM 0x001F24: add 8-digit packed BCD score in D0 to player 1 (A5-0x5D16) and/or player 2 (A5-0x5D12) scores, clamping at 0x99999999 */
#include "gl_auto.h"

static void bcd_add_score(const f3mem_t *m, f3regs_t *r, uint32_t score_end_addr, uint32_t sp_end_addr)
{
    uint32_t a0 = score_end_addr;
    uint32_t a1 = sp_end_addr;
    uint8_t x = 0u;
    int i;

    /* 0x001F40 / 0x001F66 sub.l d0,d0 (clears X); 4x abcd.b -(a1),-(a0) */
    for (i = 0; i < 4; i++) {
        uint8_t src, dst;
        uint16_t lo, sum;

        a1 -= 1u;
        a0 -= 1u;
        src = rd8(m, a1);
        dst = rd8(m, a0);
        lo = (uint16_t)(src & 0x0Fu) + (uint16_t)(dst & 0x0Fu) + x;
        sum = (uint16_t)src + (uint16_t)dst + x;
        if (lo > 9u) {
            sum += 6u;
        }
        if (sum > 0x99u) {
            sum += 0x60u;
            x = 1u;
        } else {
            x = 0u;
        }
        wr8(m, a0, (uint8_t)sum);
    }
    if (x != 0u) {                                 /* 0x001F4A / 0x001F70 bcc */
        wr32(m, a0, 0x99999999u);                  /* 0x001F4C / 0x001F72 clamp */
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = 0u;
}

int Gl_001F24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d1 = r->d[1];

    push_long(m, r, r->d[0]);                      /* 0x001F24 move.l d0,-(a7) */

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) != 0u) {    /* 0x001F26 tst.b -$5d1c(a5) ; 0x001F2A bpl */
        if ((d1 & (1u << 14)) != 0u && rd8(m, a5 - 0x5D1Au) != 0u) { /* 0x001F2C..0x001F36 */
            /* 0x001F38..0x001F4E */
            bcd_add_score(m, r, a5 - 0x5D12u, r->a[7] + 4u);
        }
        if ((d1 & (1u << 15)) != 0u && rd8(m, a5 - 0x5D18u) != 0u) { /* 0x001F52..0x001F5C */
            /* 0x001F5E..0x001F74 */
            bcd_add_score(m, r, a5 - 0x5D0Eu, r->a[7] + 4u);
        }
    }

    r->d[0] = rd32(m, r->a[7]);                    /* 0x001F78 move.l (a7)+,d0 */
    r->a[7] += 8u;                                 /* pop saved d0 (+4) and rts (+4) */
    return 0;
}
