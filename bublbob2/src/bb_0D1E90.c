/* ROM 0x0D1E90: reset the two display objects at 0x401448. */
#include "bb_auto.h"

int Bb_0D1E90(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x0103u);                           /* 0x0D1E90 */
    for (uint32_t object = 0x401448u; object < 0x401488u;
         object += 0x20u) {                             /* 0x0D1E94, 0x0D1E9A, 0x0D1EBE-0x0D1EC2 */
        wr8(m, object, 0x8Cu);                          /* 0x0D1E9E */
        wr16(m, object + 0x12u, 0xF900u);                /* 0x0D1EA2-0x0D1EA8 */
        wr16(m, object + 4u, 0u);                        /* 0x0D1EAE */
        wr8(m, object + 0xEu, 0u);                       /* 0x0D1EB2 */
        wr32(m, object + 6u, 0u);                        /* 0x0D1EB6 */
        wr32(m, object + 0xAu, 0u);                      /* 0x0D1EBA */
    }
    r->a[7] += 12u;                                     /* 0x0D1EC6 */
    r->a[7] += 4u;                                      /* 0x0D1ECA */
    return 0;
}
