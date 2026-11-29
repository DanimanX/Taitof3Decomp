/* ROM 0x0BEB68: run the panel update 0xBEB9A twice, on the A5-0x842 panel and
 * on the A5+0x9A panel; the order flips when the A5-0x7F4 flag is clear or the
 * A5+0xE8 mode word is 1. Every register except A4 (last lea) is untouched. */
#include "ea_auto.h"

int Ea_0BEB68(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];

    /* 0x0BEB68 tst.w -$7f4(a5) ; beq $beb88 */
    if (rd16(m, a5 - 0x07F4u) == 0u)
        goto second_first;
    /* 0x0BEB6E cmpi.w #$1,$e8(a5) ; beq $beb88 */
    if (rd16(m, a5 + 0x00E8u) == 1u)
        goto second_first;

    /* 0x0BEB76 lea.l -$842(a5),a4 ; bsr $beb9a */
    r->a[4] = a5 - 0x0842u;
    push_long(m, r, 0x0BEB7Eu);
    Ea_0BEB9A(m, r);
    /* 0x0BEB7E lea.l $9a(a5),a4 ; bsr $beb9a */
    r->a[4] = a5 + 0x009Au;
    push_long(m, r, 0x0BEB86u);
    Ea_0BEB9A(m, r);
    r->a[7] = sp + 4u;                              /* 0x0BEB86 rts */
    return 0;

second_first:
    /* 0x0BEB88 lea.l $9a(a5),a4 ; bsr $beb9a */
    r->a[4] = a5 + 0x009Au;
    push_long(m, r, 0x0BEB90u);
    Ea_0BEB9A(m, r);
    /* 0x0BEB90 lea.l -$842(a5),a4 ; bsr $beb9a */
    r->a[4] = a5 - 0x0842u;
    push_long(m, r, 0x0BEB98u);
    Ea_0BEB9A(m, r);
    r->a[7] = sp + 4u;                              /* 0x0BEB98 rts */
    return 0;
}
