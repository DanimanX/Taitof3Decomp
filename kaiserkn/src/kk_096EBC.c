/* ROM 0x096EBC: shared routine (was private in 3 files) */
#include "kk_auto.h"

/* ROM 0x096EBC: copy (A0)+ count bytes from A0 into DPRAM ring A1 + (D1.w & 0x3FF). */
int Kk_096EBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w = (uint16_t)rd8(m, a0);                           /* 0x096EBC..0x096EBE moveq #$0,d0 ; move.b (a0)+,d0 */
    a0 += 1u;

    for (;;) {                                                     /* 0x096EC0 bra.b $96ecc */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x096ECC dbra d0,$96ec2 */
        if (d0w == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, rd8(m, a0));  /* 0x096EC2 move.b (a0)+,(a1,d1.w) */
        a0 += 1u;
        d1w = (uint16_t)((d1w + 1u) & 0x03FFu);                    /* 0x096EC6..0x096EC8 addq.w #$1,d1 ; andi.w #$3ff,d1 */
    }

    r->a[0] = a0;
    r->d[0] = 0x0000FFFFu;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x096ED0 rts */
    return 0;
}
