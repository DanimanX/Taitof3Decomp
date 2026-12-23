/* ROM 0x00EDE0: queue the black palette 0x00EE0C of the fighter */
#include "kk_auto.h"

int Kk_00EDE0(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x0000EDE0u: goto L_00EDE0;
    case 0x0000EDFCu: goto L_00EDFC;
    default: return -1;
    }

L_00EDE0:
    r->a[0] = 0x0000EE0Cu;                                             /* 0x00EDE0 lea.l $ee0c(pc), a0 */
    if (rd16(m, r->a[2] + 0x14u) != 0x0006u) goto L_00EDFC;            /* 0x00EDE4..0x00EDEA cmpi.w #$6, $14(a2) ; bne.b $edfc */
    wr16(m, r->a[2] + 0x12u, 0x003Cu);                                 /* 0x00EDEC move.w #$3c, $12(a2) */
    r->d[0] = 0x13C0001Fu;                                             /* 0x00EDF2 move.l #$13c0001f, d0 */
    { const uint32_t ret = rd32(m, r->a[7]); if (Kk_0027FA(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x00EDF8 jmp $27fa.w */
L_00EDFC:
    wr16(m, r->a[2] + 0x12u, 0x003Eu);                                 /* 0x00EDFC move.w #$3e, $12(a2) */
    r->d[0] = 0x13E0001Fu;                                             /* 0x00EE02 move.l #$13e0001f, d0 */
    { const uint32_t ret = rd32(m, r->a[7]); if (Kk_0027FA(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x00EE08 jmp $27fa.w */
}
