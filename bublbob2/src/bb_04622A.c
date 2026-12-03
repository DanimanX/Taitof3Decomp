/* ROM 0x04622A: populate the 16-slot button-code watcher table at A5+0x2203
 * (stride 8) from the NULL-terminated pointer array at A0, clearing remaining slots. */
#include "bb_auto.h"

int Bb_04622A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a4 = r->a[4];
    uint32_t a0 = sv_a0, a4 = a5 + 0x2203u;
    int i;

    r->a[7] = sp - 16u;                        /* 0x04622A movem.l d0/a0-a1/a4,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    wr32(m, r->a[7] + 8u, sv_a1);
    wr32(m, r->a[7] + 12u, sv_a4);

    for (i = 0x0F; i >= 0; i--) {              /* 0x046232..0x046250 */
        uint32_t a1 = rd32(m, a0);             /* 0x046236 movea.l (a0)+,a1 */

        a0 += 4u;
        if (a1 == 0u) {                        /* 0x046238 cmpa.l #0,a1 ; beq */
            for (; i >= 0; i--) {              /* 0x046256..0x04625C */
                wr8(m, a4, 0u);
                a4 += 8u;
            }
            break;
        }
        wr8(m, a4, 0xFFu);                     /* 0x046240 st.b (a4) */
        wr32(m, a4 + 4u, a1);                  /* 0x046242 move.l a1,$4(a4) */
        wr16(m, a4 + 2u, 0u);                  /* 0x046246 move.w #0,$2(a4) */
        a4 += 8u;                              /* 0x04624C */
    }

    r->d[0] = sv_d0;                           /* 0x046260 movem.l (a7)+,d0/a0-a1/a4 */
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[4] = sv_a4;
    r->a[7] = sp + 4u;                         /* 0x046264 rts */
    return 0;
}
