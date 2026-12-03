/* ROM 0x0A5E74: draw the ending text string at 0x0A60FC via 0x005F16. */
#include "bb_auto.h"

int Bb_0A5E74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d[8], sv_a[7];
    int i;

    for (i = 0; i < 8; i++) {                  /* 0x0A5E74 movem.l d0-d7/a0-a6,-(a7) */
        sv_d[i] = r->d[i];
        wr32(m, sp - 60u + (uint32_t)i * 4u, sv_d[i]);
    }
    for (i = 0; i < 7; i++) {
        sv_a[i] = r->a[i];
        wr32(m, sp - 28u + (uint32_t)i * 4u, sv_a[i]);
    }
    r->a[7] = sp - 60u;
    push_long(m, r, 0x000A60FCu);              /* 0x0A5E78 pea.l $a60fc(pc) */
    push_long(m, r, 0x000A5E82u);              /* 0x0A5E7C jsr $5f16.l */
    if (Bb_005F16(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0A5E82 adda.w #$4,a7 */
    for (i = 0; i < 8; i++)                    /* 0x0A5E86 movem.l (a7)+,d0-d7/a0-a6 */
        r->d[i] = sv_d[i];
    for (i = 0; i < 7; i++)
        r->a[i] = sv_a[i];
    r->a[7] = sp + 4u;                         /* 0x0A5E8A rts */
    return 0;
}
