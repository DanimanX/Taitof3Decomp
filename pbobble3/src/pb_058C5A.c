/* ROM 0x058C5A: emit four sound/FM commands (0x44, 0x45, 0x26, 0x29) via Pb_003E92. */
#include "pb_auto.h"

/* Push 16-bit arg, call Pb_003E92 with ret_pc, and pop the 2-byte arg. */
static int call_003E92(const f3mem_t *m, f3regs_t *r, uint16_t cmd, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, cmd);
    push_long(m, r, ret_pc);
    if ((rc = Pb_003E92(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;
    return 0;
}

int Pb_058C5A(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    if ((rc = call_003E92(m, r, 0x0044u, 0x00058C64u)) < 0) return rc; /* 0x058C5A, 0x058C5E, 0x058C64 */
    if ((rc = call_003E92(m, r, 0x0045u, 0x00058C72u)) < 0) return rc; /* 0x058C68, 0x058C6C, 0x058C72 */
    if ((rc = call_003E92(m, r, 0x0026u, 0x00058C80u)) < 0) return rc; /* 0x058C76, 0x058C7A, 0x058C80 */
    if ((rc = call_003E92(m, r, 0x0029u, 0x00058C8Eu)) < 0) return rc; /* 0x058C84, 0x058C88, 0x058C8E */

    r->a[7] += 4u;                                  /* 0x058C92 rts */
    return 0;
}
