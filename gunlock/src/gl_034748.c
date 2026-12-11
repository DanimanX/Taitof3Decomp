/* ROM 0x034748: build 24 sprite command/tile records backwards from A0 reading words forward from A4+, then append D5|0xB00, D1, D4, (A4). */
#include "gl_auto.h"

int Gl_034748(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t cmd[24] = {
        0x7700u, 0x7F00u, 0x7F00u, 0x7F00u, 0xCF00u,   /* 0x03474A..0x034772 */
        0x7F00u, 0x7F00u, 0x7F00u, 0x7F00u, 0xCF00u,   /* 0x03477C..0x0347A4 */
        0x7F00u, 0x7F00u, 0x7F00u, 0x7F00u, 0xCF00u,   /* 0x0347AE..0x0347D6 */
        0x7F00u, 0x7F00u, 0x7F00u, 0x7F00u, 0xCF00u,   /* 0x0347E0..0x034808 */
        0x7F00u, 0x7F00u, 0x7F00u, 0x7F00u             /* 0x034812..0x034830 */
    };
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint16_t d5w = (uint16_t)r->d[5];
    int i;

    for (i = 0; i < 24; i++) {
        a0 -= 8u;                                      /* subq.l #$8,a0 */
        wr16(m, a0, cmd[i]);                           /* move.w #imm,(a0) */
        a0 -= 8u;                                      /* subq.l #$8,a0 */
        wr16(m, a0, rd16(m, a4));                      /* move.w (a4)+,(a0) */
        a4 += 2u;
    }

    a0 -= 8u;                                          /* 0x034838 subq.l #$8,a0 */
    d5w |= 0x0B00u;                                    /* 0x03483A ori.w #$b00,d5 */
    r->d[5] = set_word(r->d[5], d5w);
    wr16(m, a0, d5w);                                  /* 0x03483E move.w d5,(a0) */
    a0 -= 4u;                                          /* 0x034840 move.l d1,-(a0) */
    wr32(m, a0, r->d[1]);
    a0 -= 2u;                                          /* 0x034842 move.w d4,-(a0) */
    wr16(m, a0, (uint16_t)r->d[4]);
    a0 -= 2u;                                          /* 0x034844 move.w (a4),-(a0) */
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                     /* 0x034846 rts */
    return 0;
}
