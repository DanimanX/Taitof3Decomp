/* ROM 0x024024: if A2+0x58 > 3, queue a 0x002E06 DMA task with palette/dest pointer 0x444740 (A3+0x14 == 6) or 0x4447C0 via Kk_002D50. */
#include "kk_auto.h"

int Kk_024024(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    if ((int16_t)rd16(m, a2 + 0x58u) <= 3) {                       /* 0x024024..0x02402A cmpi.w #$3,$58(a2) ; bgt.b $2402e */
        r->a[7] += 4u;                                             /* 0x02402C rts */
        return 0;
    }

    if (rd16(m, a3 + 0x14u) == 6u) {                               /* 0x02402E..0x024034 cmpi.w #$6,$14(a3) ; bne.b $2403e */
        r->a[1] = 0x00444740u;                                     /* 0x024036..0x02403C movea.l #$444740,a1 ; bra.b $24044 */
    } else {
        r->a[1] = 0x004447C0u;                                     /* 0x02403E movea.l #$4447c0,a1 */
    }

    r->d[0] = 2u;                                                  /* 0x024044 moveq #$2,d0 */
    return Kk_002D50(m, r);                                        /* 0x024046 jmp $2d50.l */
}
