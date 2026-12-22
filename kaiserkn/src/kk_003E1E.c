/* ROM 0x003E1E: sprite error indicators and adjacent early return. */
#include "kk_auto.h"

int Kk_003E1E(const f3mem_t *m, f3regs_t *r)
{
    /* Stop at the loop PC. A further iteration leaves the same PC and state. */
    switch (r->pc) {
    case 0x003E1Eu:
        wr16(m, 0x0061C128u, 0xC540u);                 /* 0x003E1E */
        /* fall through */
    case 0x003E26u:
        r->pc = 0x003E26u;                             /* 0x003E26 bra.s * */
        return 0;
    case 0x003E28u:
        wr16(m, 0x0061C128u, 0xC541u);                 /* 0x003E28 */
        /* fall through */
    case 0x003E30u:
        r->pc = 0x003E30u;                             /* 0x003E30 bra.s * */
        return 0;
    case 0x003E32u:
        r->pc = rd32(m, r->a[7]);                      /* 0x003E32 rts */
        r->a[7] += 4u;
        return 0;
    default:
        return -1;
    }
}
