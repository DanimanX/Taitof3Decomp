/* ROM 0x0015D4: set the high status byte to 0xFF for all active task slots whose ID word (+0x06) matches stack arg1 */
#include "gl_auto.h"

int Gl_0015D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t a6 = r->a[6];
    uint16_t id;
    uint32_t slot;

    /* 0x0015D4 ori.w #$700,sr ; 0x0015D8 movem.l d0/a6,-(a7) */
    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, a6);

    id = rd16(m, r->a[7] + 0x0Cu);              /* 0x0015DC move.w $c(a7),d0 */
    d0 = (d0 & 0xFFFF0000u) | id;

    for (slot = 0x410000u; slot < 0x413000u; slot += 0x200u) { /* 0x0015E0..0x0015FC */
        if (rd16(m, slot) != 0u && rd16(m, slot + 6u) == id) { /* 0x0015E6..0x0015EE */
            wr8(m, slot, 0xFFu);                /* 0x0015F0 st.b (a6) */
        }
    }

    /* 0x0015FE andi.w #$f0ff,sr ; 0x001602 movem.l (a7)+,d0/a6 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                          /* 0x001606 rts */
    return 0;
}
