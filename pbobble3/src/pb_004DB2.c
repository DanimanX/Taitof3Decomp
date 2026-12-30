/* ROM 0x004DB2: %P hex-formatting loop tail inside 0x0049C8, finishing via Pb_00504E. */
#include "pb_auto.h"

int Pb_004DB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t d0w = (uint16_t)d0;

    for (;;) {
        d0w = (uint16_t)(d0w - 1u);                 /* 0x004DB2 dbra d0, $4da6 */
        if (d0w == 0xFFFFu) {
            break;
        }
        d1 = set_word(d1, (uint16_t)(d2 & 0x0Fu));  /* 0x004DA6..0x004DA8 move.w d2, d1 ; andi.w #$f, d1 */
        a0 -= 1u;                                   /* 0x004DAC move.b (a1, d1.w), -(a0) */
        wr8(m, a0, rd8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1));
        d2 >>= 4;                                   /* 0x004DB0 lsr.l #$4, d2 */
    }

    d0 = 8u;                                        /* 0x004DB6 moveq #$8, d0 */
    d1 = 0x40u;                                     /* 0x004DB8 moveq #$40, d1 */
    d1 = set_word(d1, (uint16_t)(d1 & d3));         /* 0x004DBA and.w d3, d1 */
    if ((uint16_t)d1 != 0u) {                       /* 0x004DBC beq.w $504e */
        d1 = 2u;                                    /* 0x004DC0 moveq #$2, d1 */
        a1 = 0x00004D68u;                           /* 0x004DC2 lea.l $4d68(pc), a1 */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    return Pb_00504E(m, r);                         /* 0x004DBC / 0x004DC6 bra.w $504e */
}
