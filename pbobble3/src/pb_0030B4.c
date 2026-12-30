/* ROM 0x0030B4: pre-alloc branch of 0x0030A4; if Z=1 exit via 0x00310C, else allocate fade slot via Pb_002F36 and continue at Pb_0030BC. */
#include "pb_auto.h"

int Pb_0030B4(const f3mem_t *m, f3regs_t *r)
{
    if ((r->sr & 0x0004u) != 0u) {                 /* 0x0030B4 beq.w $310c */
        for (int i = 0; i < 8; i++) {               /* 0x00310C movem.l (a7)+, d0-d7/a0-a4 */
            r->d[i] = rd32(m, r->a[7] + (uint32_t)(i * 4));
        }
        for (int i = 0; i < 5; i++) {
            r->a[i] = rd32(m, r->a[7] + 32u + (uint32_t)(i * 4));
        }
        r->a[7] = r->a[6];                          /* 0x003110 unlk a6 */
        r->a[6] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->sr &= 0xF0FFu;                           /* 0x003112 andi.w #$f0ff, sr */
        r->a[7] += 4u;                              /* 0x003116 rts */
        return 0;
    }

    push_long(m, r, 0x000030BCu);                   /* 0x0030B8 jsr $2f36(pc) */
    if (Pb_002F36(m, r) < 0) {
        return -1;
    }
    return Pb_0030BC(m, r);                        /* fall through to 0x0030BC */
}
