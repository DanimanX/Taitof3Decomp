/* ROM 0x06B806: increment counter at A3+0x28 and fall into 0x06B80A explosion/shot spawner. */
#include "gl_auto.h"

int Gl_06B806(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];

    wr16(m, a3 + 0x0028u, (uint16_t)(rd16(m, a3 + 0x0028u) + 1u)); /* 0x06B806 addq.w #$1, $28(a3) */
    return Gl_06B80A(m, r);                             /* fall through to 0x06B80A */
}
