/* ROM 0x0C0D5C: dispatch the enemy handler selected by the state byte at +0x6B. */
#include "bb_auto.h"

int Bb_0C0D5C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[6] + 0x6Bu);                       /* 0x0C0D5C-0x0C0D5E */
    uint32_t handler = rd32(m, 0x000C0D6Cu + r->d[0] * 4u); /* 0x0C0D62 */
    push_long(m, r, 0x000C0D68u);

    int result = 0;
    switch (handler) {
    case 0x000C0D7Cu:                                         /* ROM 0x0C0D7C: idle state. */
        r->a[7] += 4u;                                        /* 0x0C0D7C rts */
        break;
    case 0x000C0D7Eu:
        result = Bb_0C0D7E(m, r);
        break;
    case 0x000C0D98u:
        result = Bb_0C0D98(m, r);
        break;
    case 0x000C0DBAu:
        result = Bb_0C0DBA(m, r);
        break;
    default:
        return -1;
    }
    if (result < 0)
        return result;
    r->a[7] += 4u;                                            /* 0x0C0D68 nop; 0x0C0D6A rts */
    return 0;
}
