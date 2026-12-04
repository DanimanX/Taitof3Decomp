/* ROM 0x0DDB78: advance the boss's timed orbit and blink as the timer runs down. */
#include "bb_auto.h"

int Bb_0DDB78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t boss = r->a[6];
    uint16_t timer = rd16(m, boss + 0x66u) - 1u; /* 0x0DDB78 */
    wr16(m, boss + 0x66u, timer);
    if (timer & 0x8000u) /* 0x0DDB7C */
        return -1; /* 0x0DDB7E calls 0x0DC7EE, which executes Line-A $A01F. */

    if (timer <= 0x78u) /* 0x0DDBB4–0x0DDBBA */
        wr8(m, boss, rd8(m, boss) ^ 4u); /* 0x0DDBBC */
    r->d[0] = rd8(m, boss + 0x68u); /* 0x0DDBC0–0x0DDBC2 */
    push_word(m, r, (uint16_t)r->d[0]); /* 0x0DDBC6 */
    push_word(m, r, 0x18u); /* 0x0DDBC8 */
    push_long(m, r, 0u); /* 0x0DDBCC */
    push_long(m, r, 0u); /* 0x0DDBD2 */
    push_long(m, r, 0x0DDBDEu); /* 0x0DDBD8 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7] + 4u); /* 0x0DDBDE */
    r->d[1] = rd32(m, r->a[7]); /* 0x0DDBE2 */
    r->a[7] += 0xCu; /* 0x0DDBE4 */
    wr32(m, boss + 6u, rd32(m, boss + 6u) + r->d[0]); /* 0x0DDBE8 */
    wr32(m, boss + 0xAu, rd32(m, boss + 0xAu) + r->d[1]); /* 0x0DDBEC */
    wr8(m, boss + 0x68u, rd8(m, boss + 0x68u) + 1u); /* 0x0DDBF0 */
    r->a[7] += 4u; /* 0x0DDBF4 */
    return 0;
}
