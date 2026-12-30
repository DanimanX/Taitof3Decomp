/* ROM 0x006D08: adjust D0.w by -1/+1 according to bits 2 and 3 of A5-0x6AB. */
#include "pb_auto.h"

int Pb_006D08(const f3mem_t *m, f3regs_t *r)
{
    uint8_t flags = rd8(m, r->a[5] - 0x06ABu);

    if ((flags & (1u << 2)) != 0u) {                /* 0x006D08..0x006D0E btst.b #$2,-$6ab(a5) ; beq */
        uint16_t d0 = (uint16_t)(r->d[0] - 1u);     /* 0x006D12 subq.w #$1,d0 */
        r->d[0] = set_word(r->d[0], d0);
    }
    if ((flags & (1u << 3)) != 0u) {                /* 0x006D14..0x006D1A btst.b #$3,-$6ab(a5) ; beq */
        uint16_t d0 = (uint16_t)(r->d[0] + 1u);     /* 0x006D1E addq.w #$1,d0 */
        r->d[0] = set_word(r->d[0], d0);
    }

    r->a[7] += 4u;                                  /* 0x006D20 rts */
    return 0;
}
