/* ROM 0x0D1296: enter mode 4 via 0x01BE54, select script 0x0CDE6C, clear state fields, set timer +0x60 = 0xC8. */
#include "bb_auto.h"

int Bb_0D1296(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, a6);                       /* 0x0D1296 pea (a6) */
    push_word(m, r, 4u);                       /* 0x0D1298 move.w #4,-(a7) */
    push_long(m, r, 0x0D12A2u);                /* 0x0D129C jsr $1be54.l */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0D12A2 */
    wr32(m, a6 + 0x26u, 0x000CDE6Cu);          /* 0x0D12A6 */
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));  /* 0x0D12AE */
    wr32(m, a6 + 0x2Eu, 0u);                   /* 0x0D12B4 clr.l $2e(a6) */
    wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));  /* 0x0D12B8 */
    wr8(m, a6 + 0x0Eu, 0u);                    /* 0x0D12BE */
    wr8(m, a6 + 0x6Au, 0u);                    /* 0x0D12C2 */
    wr8(m, a6 + 0x6Bu, 0u);                    /* 0x0D12C6 */
    wr8(m, a6 + 0x70u, 0u);                    /* 0x0D12CA */
    wr8(m, a6 + 0x72u, 0u);                    /* 0x0D12CE */
    wr16(m, a6 + 0x60u, 0x00C8u);              /* 0x0D12D2 */
    r->a[7] += 4u;                             /* 0x0D12D8 rts */
    return 0;
}
