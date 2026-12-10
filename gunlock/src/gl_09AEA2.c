/* ROM 0x09AEA2: initialize the moving object and run its first update. */
#include "gl_auto.h"

int Gl_09AEA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];

    wr32(m, object + 0x0Cu, 0xC800u);    /* 0x09AEA2 move.l #$c800,$c(a4) */
    wr32(m, object + 0x68u, 0x2000u);    /* 0x09AEAA move.l #$2000,$68(a4) */
    wr16(m, object + 0x46u, 0x20u);      /* 0x09AEB2 move.w #$20,$46(a4) */
    wr32(m, object + 0x10u, 0u);         /* 0x09AEB8 clr.l $10(a4) */
    wr32(m, object + 0x04u, 0x09AEC4u);  /* 0x09AEBC move.l #$9aec4,$4(a4) */
    return Gl_09AEC4(m, r);               /* 0x09AEC4 fall through with the caller's stack */
}
