/* ROM 0x00EAA6: queue the palette of the fighter: A0 = 0x00EAE0 + 0x40 * character */
#include "kk_auto.h"

int Kk_00EAA6(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x0000EAA6u: goto L_00EAA6;
    case 0x0000EAD0u: goto L_00EAD0;
    default: return -1;
    }

L_00EAA6:
    r->a[0] = 0x0000EAE0u;                                             /* 0x00EAA6 lea.l $eae0(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));             /* 0x00EAAA move.w $56(a2), d0 */
L_00EAAE:
    if ((uint16_t)r->d[0] == 0u) goto L_00EAB8;                        /* 0x00EAAE beq.b $eab8 */
    r->a[0] += 0x40u;                                                  /* 0x00EAB0 lea.l $40(a0), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x00EAB4 subq.w #$1, d0 */
    goto L_00EAAE;                                                     /* 0x00EAB6 bra.b $eaae */
L_00EAB8:
    if (rd16(m, r->a[2] + 0x14u) != 0x0006u) goto L_00EAD0;            /* 0x00EAB8..0x00EABE cmpi.w #$6, $14(a2) ; bne.b $ead0 */
    wr16(m, r->a[2] + 0x12u, 0x003Cu);                                 /* 0x00EAC0 move.w #$3c, $12(a2) */
    r->d[0] = 0x13C0001Fu;                                             /* 0x00EAC6 move.l #$13c0001f, d0 */
    { const uint32_t ret = rd32(m, r->a[7]); if (Kk_0027FA(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x00EACC jmp $27fa.w */
L_00EAD0:
    wr16(m, r->a[2] + 0x12u, 0x003Eu);                                 /* 0x00EAD0 move.w #$3e, $12(a2) */
    r->d[0] = 0x13E0001Fu;                                             /* 0x00EAD6 move.l #$13e0001f, d0 */
    { const uint32_t ret = rd32(m, r->a[7]); if (Kk_0027FA(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x00EADC jmp $27fa.w */
}
