/* ROM 0x090DC2: load three palette/tile blocks via Pb_0053A0 (0x612000, 0x613000, 0x613480). */
#include "pb_auto.h"

int Pb_090DC2(const f3mem_t *m, f3regs_t *r)
{
    /* 0x090DC2..0x090DD8: Pb_0053A0(0x24350, 0x612000, 0x20, 0, 0, 0) */
    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, 0x0020u);
    push_long(m, r, 0x00612000u);
    push_long(m, r, 0x00024350u);
    push_long(m, r, 0x00090DDEu);
    if (Pb_0053A0(m, r) < 0) return -1;
    r->a[7] += 16u;                                 /* 0x090DDE lea $10(a7), a7 */

    /* 0x090DE2..0x090DF8: Pb_0053A0(0x24420, 0x613000, 0x24, 0, 0, 0) */
    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, 0x0024u);
    push_long(m, r, 0x00613000u);
    push_long(m, r, 0x00024420u);
    push_long(m, r, 0x00090DFEu);
    if (Pb_0053A0(m, r) < 0) return -1;
    r->a[7] += 16u;                                 /* 0x090DFE lea $10(a7), a7 */

    /* 0x090E02..0x090E18: Pb_0053A0(0x244D0, 0x613480, 0x28, 0, 0, 0) */
    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, 0x0028u);
    push_long(m, r, 0x00613480u);
    push_long(m, r, 0x000244D0u);
    push_long(m, r, 0x00090E1Eu);
    if (Pb_0053A0(m, r) < 0) return -1;
    r->a[7] += 16u;                                 /* 0x090E1E lea $10(a7), a7 */

    r->a[7] += 4u;                                  /* 0x090E22 rts */
    return 0;
}
