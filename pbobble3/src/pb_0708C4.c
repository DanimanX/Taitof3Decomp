/* ROM 0x0708C4: return D2.w = 2 if D6.w == D7.w else 8, and increment D6.w. */
#include "pb_auto.h"

int Pb_0708C4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d6w = (uint16_t)r->d[6];
    uint16_t d7w = (uint16_t)r->d[7];

    (void)m;

    if (d6w == d7w) {                               /* 0x0708C4..0x0708C6 cmp.w d6, d7 ; beq.b $708d0 */
        r->d[6] = set_word(r->d[6], (uint16_t)(d6w + 1u)); /* 0x0708D0 addq.w #$1, d6 */
        r->d[2] = set_word(r->d[2], 0x0002u);       /* 0x0708D2 move.w #$2, d2 */
        r->a[7] += 4u;                              /* 0x0708D6 rts */
        return 0;
    }

    r->d[2] = set_word(r->d[2], 0x0008u);           /* 0x0708C8 move.w #$8, d2 */
    r->d[6] = set_word(r->d[6], (uint16_t)(d6w + 1u)); /* 0x0708CC addq.w #$1, d6 */
    r->a[7] += 4u;                                  /* 0x0708CE rts */
    return 0;
}
