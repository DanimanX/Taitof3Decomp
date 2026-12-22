#include "kk_auto.h"

/* ROM 0x089736: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_089736(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00089736u: goto L089736;
    case 0x0008975Au: goto L08975A;
    case 0x00089766u: goto L089766;
    case 0x0008977Au: goto L08977A;
    case 0x0008978Eu: goto L08978E;
    case 0x0008979Cu: goto L08979C;
    case 0x000897A4u: goto L0897A4;
    default: return -1;
    }
L089736:
    /* 0x089736 sf.b -$14(a6) */ wr8(m, r->a[6] - 0x14u, 0u);
    /* 0x08973A move.w (a4)+, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4])); r->a[4] += 2u;
    /* 0x08973C cmpa.l #$897ce, a4 */ take = r->a[4] < 0x000897CEu;
    /* 0x089742 bcs.b $89748 */ if (take) goto L089748;
    /* 0x089744 lea.l $897a8(pc), a4 */ r->a[4] = 0x000897A8u;
L089748:
    /* 0x089748 lea.l $be(a16, d0.w * 2), a0 */ r->a[0] = 0x00089808u + (uint32_t)(int16_t)r->d[0] * 2u;
    /* 0x08974E nop  */ (void)0;
    /* 0x089750 adda.w (a0), a0 */ r->a[0] = r->a[0] + (int16_t)rd16(m, r->a[0]);
    /* 0x089752 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x089756 jsr $87514(pc) */ push_long(m, r, 0x0008975Au); r->pc = 0x00087514u; return 0;
L08975A:
    /* 0x08975A sf.b $760c(a5) */ wr8(m, r->a[5] + 0x760Cu, 0u);
    /* 0x08975E lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x089762 jsr $874ba(pc) */ push_long(m, r, 0x00089766u); r->pc = 0x000874BAu; return 0;
L089766:
    /* 0x089766 tst.w d0 */ take = (uint16_t)r->d[0] == 0u;
    /* 0x089768 beq.b $89736 */ if (take) goto L089736;
    /* 0x08976A tst.b -$14(a6) */ take = rd8(m, r->a[6] - 0x14u) != 0u;
    /* 0x08976E bne.b $89798 */ if (take) goto L089798;
    /* 0x089770 cmpi.l #$8985c, -$6(a6) */ take = rd32(m, r->a[6] - 0x6u) != 0x0008985Cu;
    /* 0x089778 bne.b $89784 */ if (take) goto L089784;
L08977A:
    /* 0x08977A move.b #$1, $760c(a5) */ wr8(m, r->a[5] + 0x760Cu, 0x1u);
    /* 0x089780 st.b -$14(a6) */ wr8(m, r->a[6] - 0x14u, 0xFFu);
L089784:
    /* 0x089784 cmpi.l #$89874, -$6(a6) */ take = rd32(m, r->a[6] - 0x6u) != 0x00089874u;
    /* 0x08978C bne.b $89798 */ if (take) goto L089798;
L08978E:
    /* 0x08978E move.b #$2, $760c(a5) */ wr8(m, r->a[5] + 0x760Cu, 0x2u);
    /* 0x089794 st.b -$14(a6) */ wr8(m, r->a[6] - 0x14u, 0xFFu);
L089798:
    /* 0x089798 jsr $897d6(pc) */ push_long(m, r, 0x0008979Cu); r->pc = 0x000897D6u; return 0;
L08979C:
    /* 0x08979C move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x0897A0 jsr $a86.w */ push_long(m, r, 0x000897A4u); r->pc = 0xA86u; return 0;
L0897A4:
    /* 0x0897A4 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x0897A6 bra.b $8975a */ goto L08975A;
}
