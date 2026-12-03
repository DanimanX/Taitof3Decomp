/* ROM 0x0B08B4: pick an initial target player from the RNG and reload the timer. */
#include "bb_auto.h"

/* ROM 0x0B0926: save the previous target and select a player in state 2. */
static void select_player(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t slot = rd8(m, a5 + 0x6D09u);
    wr8(m, a5 + 0x6D0Au, slot);                /* 0x0B0926 */
    wr32(m, a5 + 0x6D00u, rd32(m, a5 + 0x6CFCu)); /* 0x0B092C */
    wr8(m, a5 + 0x6D09u, (uint8_t)(slot ^ 1u)); /* 0x0B0932 */
    r->d[0] = rd8(m, a5 + 0x6D0Au);            /* 0x0B0938 bfextu {8:8} */
    if (rd8(m, a5 - 0x3280u + r->d[0]) != 2u) { /* 0x0B093E-0x0B0946 */
        r->d[0] ^= 1u;                         /* 0x0B0948 */
        if (rd8(m, a5 - 0x3280u + r->d[0]) != 2u) { /* 0x0B094C-0x0B0954 */
            wr32(m, a5 + 0x6CFCu, 0xFFFFFFFFu); /* 0x0B0964 */
            r->a[7] += 4u;                     /* 0x0B096C */
            return;
        }
        wr8(m, a5 + 0x6D09u, (uint8_t)r->d[0]); /* 0x0B0956 */
    }
    wr32(m, a5 + 0x6CFCu, rd32(m, 0x0B089Cu + 4u * r->d[0])); /* 0x0B095A */
    r->a[7] += 4u;                             /* 0x0B0962 */
}

int Bb_0B08B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    push_long(m, r, 0x0B08BAu);                /* 0x0B08B4 */
    if (Bb_00657A(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, a5 - 0xAFAu) & 1u;     /* 0x0B08BA bfextu {31:1} */
    wr8(m, a5 + 0x6D09u, (uint8_t)r->d[0]);    /* 0x0B08C0 */
    push_long(m, r, 0x0B08C8u);                /* 0x0B08C4 */
    select_player(m, r);
    wr16(m, a5 + 0x6D04u, rd16(m, a5 + 0x6D06u)); /* 0x0B08C8 */
    r->a[7] += 4u;                             /* 0x0B08CE */
    return 0;
}
