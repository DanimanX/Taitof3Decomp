/* ROM 0x0D1CE0: restore default music, HUD, and input port table after ending
 * Line-A yield (pops the 2-byte Line-A arg from the stack). */
#include "bb_auto.h"

/* ROM 0x0EDD60: copy 0x50-byte default input port table from 0x0EDD74 to A5-0x791C. */
static void h_0EDD60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x791Cu;
    uint32_t a1 = 0x000EDD74u;
    int i;

    for (i = 0; i < 0x50; i++)
        wr8(m, a0++, rd8(m, a1++));
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[1] = 0x0000FFFFu;
    r->a[7] += 4u;
}

int Bb_0D1CE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                             /* 0x0D1CE0 addq.l #2,a7 */
    if (rd8(m, a5 + 0x021Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) { /* 0x0D1CE2-0x0D1CEE */
        wr16(m, a5 + 0x20C8u, 0xFFFFu);        /* 0x0D1CF0 */
        push_long(m, r, 0x000D1CFCu);          /* 0x0D1CF6 jsr $45b5c */
        if (Bb_045B5C(m, r) < 0)
            return -1;
    }
    wr16(m, a5 + 0x04A0u, 0u);                 /* 0x0D1CFC */
    wr8(m, a5 + 0x01FAu, 0u);                  /* 0x0D1D02 */
    push_long(m, r, 0x000D1D08u + 6u);         /* 0x0D1D08 jsr $edd60 */
    h_0EDD60(m, r);
    push_long(m, r, 0x000D1D14u);              /* 0x0D1D0E jsr $45afa */
    if (Bb_045AFA(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0D1D14 rts */
    return 0;
}
