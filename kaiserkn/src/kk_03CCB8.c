/* ROM 0x03CCB8: add speed-table step from 0x03CCAE[(D7<0 ? 4 : D7&3)] to A2+0xEA and A2+0xEC when active. */
#include "kk_auto.h"

int Kk_03CCB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint32_t d7 = r->d[7];
    uint8_t sum;
    uint16_t d0w, d1w;

    if ((d7 & 0x80000000u) != 0u) {                                /* 0x03CCB8..0x03CCBC btst #$1f, d7 ; bne.b $3cce4 */
        r->a[7] += 4u;                                             /* 0x03CCE4 rts */
        return 0;
    }
    sum = (uint8_t)(rd8(m, a4 + 0x14u) + rd8(m, a4 + 0x15u));      /* 0x03CCBE..0x03CCC2 move.b $14(a4), d0 ; add.b $15(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | sum;
    if (sum == 0u) {                                               /* 0x03CCC6 beq.b $3cce4 */
        r->a[7] += 4u;                                             /* 0x03CCE4 rts */
        return 0;
    }

    d0w = (uint16_t)(d7 & 0x0003u);                                /* 0x03CCC8..0x03CCCA move.w d7, d0 ; andi.w #3, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)(uint16_t)d7 < 0) {                               /* 0x03CCCE..0x03CCD0 tst.w d7 ; bpl.b $3ccd4 */
        r->d[0] = 4u;                                              /* 0x03CCD2 moveq #4, d0 */
        d0w = 4u;
    }

    d1w = rd16(m, 0x0003CCAEu + (int32_t)(int16_t)d0w * 2);        /* 0x03CCD4 move.w $3ccae(pc, d0.w*2), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a2 + 0xEAu, (uint16_t)(rd16(m, a2 + 0xEAu) + d1w));    /* 0x03CCD8 add.w d1, $ea(a2) */

    d1w = rd16(m, 0x0003CCAEu + (int32_t)(int16_t)d0w * 2);        /* 0x03CCDC move.w $3ccae(pc, d0.w*2), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a2 + 0xECu, (uint16_t)(rd16(m, a2 + 0xECu) + d1w));    /* 0x03CCE0 add.w d1, $ec(a2) */

    r->a[7] += 4u;                                                 /* 0x03CCE4 rts */
    return 0;
}
