/* ROM 0x0A9790: pick one of two handler tables (0xA9B34 / 0xA9B72) depending on
 * bit 0 of the flag byte at 0x40F04D and run the generic table dispatcher 0x2C50
 * on it (A0 = table, D0 = 0x4A84, D1 = 0x1E). */
#include "gl_auto.h"

int Gl_0A9790(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0];
    uint32_t flag;

    /* 0x0A9790  movem.l d0-d1/a0,-(a7) */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, a0);

    r->d[0] = 0x4A84u;                             /* 0x0A9794 move.w #$4a84,d0 */
    r->d[1] = 0x001Eu;                             /* 0x0A9798 move.w #$1e,d1   */

    /* 0x0A979C  btst.b #$0,$40f04d.l  (bit 0 of the byte at 0x40F04D) */
    flag = rd8(m, 0x0040F04Du) & 1u;

    if (flag == 0u) {
        r->a[0] = 0x000A9B72u;                     /* 0x0A97B2 lea.l $a9b72,a0 */
    } else {
        r->a[0] = 0x000A9B34u;                     /* 0x0A97A8 lea.l $a9b34,a0 */
    }

    /* 0x0A97B8  jsr $2c50.l  (callee pops the return address) */
    push_long(m, r, 0x000A97BEu);
    Gl_002C50(m, r);

    /* 0x0A97BE  movem.l (a7)+,d0-d1/a0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                             /* 0x0A97C2 rts */
    return 0;
}
