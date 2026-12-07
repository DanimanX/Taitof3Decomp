/* ROM 0x002D44: Queue palette fade-down command (cmd 2) */
#include "gl_auto.h"

int Gl_002D44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1;

    push_long(m, r, r->a[1]);                    /* 0x002D44 move.l a1, -(a7) */
    wr8(m, a5 - 0x6A68u, 0xFFu);                 /* 0x002D46 st.b -$6a68(a5) */
    a1 = rd32(m, a5 - 0x5DA4u);                  /* 0x002D4A movea.l -$5da4(a5), a1 */
    if (a1 > 0x00402254u) {                      /* 0x002D4E..0x002D5C (no capture reaches it yet, not counted) */
        wr8(m, a5 - 0x6A68u, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }

    wr16(m, a1, 2u);                             /* 0x002D5E move.w #2, (a1)+ */
    wr16(m, a1 + 2u, (uint16_t)r->d[1]);         /* 0x002D62 move.w d1, (a1)+ */
    wr16(m, a1 + 4u, (uint16_t)r->d[0]);         /* 0x002D64 move.w d0, (a1)+ */
    wr16(m, a1 + 6u, (uint16_t)r->d[2]);         /* 0x002D66 move.w d2, (a1)+ */
    wr32(m, a5 - 0x5DA4u, a1 + 8u);              /* 0x002D68 move.l a1, -$5da4(a5) */
    wr8(m, a5 - 0x6A68u, 0u);                    /* 0x002D6C sf.b -$6a68(a5) */
    r->a[7] = sp + 4u;                           /* 0x002D70..0x002D72 movea.l (a7)+,a1; rts */
    return 0;
}
