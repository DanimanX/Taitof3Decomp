/* ROM 0x028C52: scan the (count+1) entries of the 32-bit table at A5+0x45CC
 * for the first entry below A4+0x10 and fold a 0x40 step into D1 for each
 * such entry below it; then replace the low 6 bits of A4+0x46 with D1's. */
#include "gl_auto.h"

int Gl_028C52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2, a0;
    uint16_t w;

    d1 = 0u;                                            /* 0x028C52 moveq #0,d1 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x45CAu); /* 0x028C54 move.w $45ca(a5),d0 */
    if ((d0 & 0x8000u) == 0u) {                         /* 0x028C58 bmi.b $28c70 */
        a0 = a5 + 0x45CCu;                              /* 0x028C5A lea.l $45cc(a5),a0 */
        d2 = rd32(m, a4 + 0x10u);                       /* 0x028C5E move.l $10(a4),d2 */
        for (;;) {                                      /* 0x028C62 cmp.l (a0),d2 */
            if ((int32_t)d2 > (int32_t)rd32(m, a0))
                d1 = (d1 & 0xFFFFFF00u) |
                     (uint8_t)((uint8_t)d1 + 0x40u);    /* 0x028C66 addi.b #$40,d1 */
            a0 += 8u;                                   /* 0x028C6A addq.l #8,a0 */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - 1u); /* 0x028C6C dbra d0 */
            if ((uint16_t)d0 == 0xFFFFu)
                break;
        }
        r->d[2] = d2;
        r->a[0] = a0;
    }
    w = (uint16_t)(rd16(m, a4 + 0x46u) & 0x003Fu);      /* 0x028C70 andi.w #$3f,$46(a4) */
    wr16(m, a4 + 0x46u, w);
    w = (uint16_t)(w | (uint16_t)d1);                   /* 0x028C76 or.w d1,$46(a4) */
    wr16(m, a4 + 0x46u, w);

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                      /* 0x028C7A rts */
    return 0;
}
