/* ROM 0x0026FA: clear d0.w sprite-table entries starting at index d1.w
 * in the table pointed to by A5-0x7EA4 (words/longs +0 and +8 per 16-byte slot). */
#include "kk_auto.h"

int Kk_0026FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, r->a[5] - 0x7EA4u);          /* 0x0026FA movea.l -$7ea4(a5), a0 */
    int16_t d1s = (int16_t)((uint16_t)r->d[1] << 4);   /* 0x0026FE asl.w #4, d1 */
    uint16_t cnt;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)d1s;
    a0 = (uint32_t)((int32_t)a0 + (int32_t)d1s);       /* 0x002700 adda.w d1, a0 */
    r->d[1] = 0u;                                      /* 0x002702 moveq #0, d1 */
    cnt = (uint16_t)((uint16_t)r->d[0] - 1u);          /* 0x002704 subq.w #1, d0 */

    do {
        wr32(m, a0, 0u);                               /* 0x002706 move.l d1, (a0) */
        wr32(m, a0 + 8u, 0u);                          /* 0x002708 move.l d1, $8(a0) */
        a0 += 0x10u;                                   /* 0x00270C lea $10(a0), a0 */
    } while (cnt-- != 0u);                             /* 0x002710 dbra d0, $2706 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)cnt;
    r->a[0] = a0;
    r->a[7] += 4u;                                     /* 0x002714 rts */
    return 0;
}
