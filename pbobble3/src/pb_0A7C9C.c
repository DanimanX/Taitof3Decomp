/* ROM 0x0A7C9C: select tertiary pointer table into A1 from flags at 0x40AFD0 and mode word at 0x40B05C. */
#include "pb_auto.h"

int Pb_0A7C9C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mode = rd16(m, 0x0040B05Cu);

    if (rd8(m, 0x0040AFD0u) == 0u) {            /* 0x0A7C9C..0x0A7CA2 tst.b $40afd0.l ; bne.b $a7cd0 */
        if (mode == 0u) {                       /* 0x0A7CA4..0x0A7CAC cmpi.w #$0, $40b05c.l ; bne.b $a7cb6 */
            r->a[1] = 0x000CFBB0u;              /* 0x0A7CAE lea.l $cfbb0.l, a1 */
        } else if (mode == 1u) {                /* 0x0A7CB6..0x0A7CBE cmpi.w #$1, $40b05c.l ; bne.b $a7cc8 */
            r->a[1] = 0x000CFD0Cu;              /* 0x0A7CC0 lea.l $cfd0c.l, a1 */
        } else {
            r->a[1] = 0x000D01F4u;              /* 0x0A7CC8 lea.l $d01f4.l, a1 */
        }
        r->a[7] += 4u;                          /* 0x0A7CCE rts */
        return 0;
    }

    if (mode == 0u) {                           /* 0x0A7CD0..0x0A7CD8 cmpi.w #$0, $40b05c.l ; bne.b $a7ce2 */
        r->a[1] = 0x000CFC54u;                  /* 0x0A7CDA lea.l $cfc54.l, a1 */
    } else if (mode == 1u) {                    /* 0x0A7CE2..0x0A7CEA cmpi.w #$1, $40b05c.l ; bne.b $a7cf4 */
        r->a[1] = 0x000CFF80u;                  /* 0x0A7CEC lea.l $cff80.l, a1 */
    } else {
        r->a[1] = 0x000D048Cu;                  /* 0x0A7CF4 lea.l $d048c.l, a1 */
    }
    r->a[7] += 4u;                              /* 0x0A7CFA rts */
    return 0;
}
