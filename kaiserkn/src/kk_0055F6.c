/* ROM 0x0055F6: task: fade the palette, set A5+0x13CB, end. */
#include "kk_auto.h"

int Kk_0055F6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x0055FCu: goto L_0055FC;          /* resumed after a call */
    case 0x005600u: goto L_005600;          /* resumed after a call */
    default: break;
    }
    push_long(m, r, 0x0055FCu);                                      /* 0x0055F6 jsr $a8fe.l */
    r->pc = 0x00A8FEu;
    return 0;
L_0055FC:
    push_long(m, r, 0x005600u);                                      /* 0x0055FC jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
L_005600:
    wr8(m, r->a[5] + 0x13CBu, 0xFFu);                                /* 0x005600 st.b $13cb(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x005604 rts */
    r->a[7] += 4u;
    return 0;
}
