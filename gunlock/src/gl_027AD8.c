/* ROM 0x027AD8: clear the 16-entry table at A5-0x30BC (0x10 bytes apart) by
 * storing the word 0xFFFF in each entry, then clear the flag byte at
 * A5-0x30C2. */
#include "gl_auto.h"

int Gl_027AD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t c;

    r->a[0] = a5 - 0x30BCu;                     /* 0x027AD8 lea -$30bc(a5),a0 */
    r->d[0] = 0xFFFFFFFFu;                      /* 0x027ADC moveq #$ff,d0 (sign-extended) */
    r->d[7] = 0x0000000Fu;                      /* 0x027ADE moveq #$f,d7 */

    c = 0x000Fu;
    do {
        wr16(m, r->a[0], (uint16_t)r->d[0]);    /* 0x027AE0 move.w d0,(a0) */
        r->a[0] += 0x10u;                       /* 0x027AE2 lea $10(a0),a0 */
        c = (uint16_t)(c - 1u);                 /* 0x027AE6 dbra d7,$27ae0 */
    } while (c != 0xFFFFu);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | c;

    wr8(m, a5 - 0x30C2u, 0x00u);                /* 0x027AEA sf -$30c2(a5) */
    r->a[7] += 4u;                              /* 0x027AEE rts */
    return 0;
}
