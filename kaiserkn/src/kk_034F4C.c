/* ROM 0x034F4C: AI handlers 0x034F4C-0x034F63 (reached by call 0x034F4C), ending in 0x0337C8, 0x034CF0, 0x034F6E */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_034F4C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034F52u: goto L_034F52;
    case 0x034F5Cu: goto L_034F5C;
    default: goto L_034F4C;
    }

L_034F4C:
    push_long(m, r, 0x034F52u);                                        /* 0x034F4C jsr $34ed2.l */
    return leave(r, 0x034ED2u);
L_034F52:
    if ((r->sr & 4u) != 0u) return leave(r, 0x034CF0u);                /* 0x034F52 beq.w $34cf0 */
    push_long(m, r, 0x034F5Cu);                                        /* 0x034F56 jsr $34bea.l */
    return leave(r, 0x034BEAu);
L_034F5C:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0337C8u);                /* 0x034F5C beq.w $337c8 */
    return leave(r, 0x034F6Eu);                                        /* 0x034F60 bra.w $34f6e */
}
