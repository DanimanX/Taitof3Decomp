/* ROM 0x056748: region-gated (ROM 0x1FFFFE == 2) task; on this ROM (0x1FFFFE == 3) it immediately calls 0x000CFE to exit the task. */
#include "kk_auto.h"

int Kk_056748(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x001FFFFEu) != 0x0002u) {                         /* 0x056748..0x056750 cmpi.w #$2, $1ffffe.l ; bne.w $567a6 */
        push_long(m, r, 0x000567AAu);                              /* 0x0567A6 jsr $cfe.w */
        r->pc = 0x00000CFEu;
        return 0;
    }

    /* 0x056754..0x0567A2 (no capture reaches it yet, not counted: ROM 0x1FFFFE is 0x0003) */
    return -1;
}
