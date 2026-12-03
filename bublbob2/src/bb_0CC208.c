/* ROM 0x0CC208: load the round's boss parameter from the word table. */
#include "bb_auto.h"

int Bb_0CC208(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t round = rd16(m, a5 + 0x6D3Cu);          /* 0x0CC208-0x0CC20A */
    uint32_t entry = 0x000CC21Au + (uint32_t)((int32_t)(int16_t)round * 2);

    r->d[0] = round;
    wr16(m, a5 + 0x6EDEu, rd16(m, entry));           /* 0x0CC20E */
    r->a[7] += 4u;                                  /* 0x0CC214-0x0CC218 nop; nop; rts */
    return 0;
}
