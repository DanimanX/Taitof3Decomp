/* ROM 0x16442C: store the word 0xFFFD into the script/state cell at A5+0x1C10 and return. */
#include "ea_auto.h"

int Ea_16442C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr16(m, r->a[5] + 0x1C10u, 0xFFFDu);           /* 0x16442C */
    r->a[7] = sp + 4u;                              /* 0x164432 rts */
    return 0;
}
