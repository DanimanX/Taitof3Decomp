/* ROM 0x0974C0: copy scroll offsets A5+0x3064 and A5+0x3068 into A5-0x650 and A5-0x648 with screen origin bias. */
#include "pb_auto.h"

int Pb_0974C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0;

    /* 0x0974C0..0x0974C8 move.w $3064(a5), d0 ; subi.w #$a0, d0 ; move.w d0, -$650(a5) */
    d0 = (uint16_t)(rd16(m, a5 + 0x3064u) - 0x00A0u);
    wr16(m, a5 - 0x0650u, d0);

    /* 0x0974CC..0x0974D6 move.w $3068(a5), d0 ; neg.w d0 ; subi.w #$100, d0 ; move.w d0, -$648(a5) */
    d0 = (uint16_t)(0u - rd16(m, a5 + 0x3068u) - 0x0100u);
    wr16(m, a5 - 0x0648u, d0);

    /* 0x0974DA rts */
    r->d[0] = set_word(r->d[0], d0);
    r->a[7] += 4u;
    return 0;
}
