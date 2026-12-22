#include "kk_auto.h"

/* ROM 0x08A632: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_08A632(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x0008A632u: goto L08A632;
    case 0x0008A64Eu: goto L08A64E;
    case 0x0008A65Eu: goto L08A65E;
    case 0x0008A664u: goto L08A664;
    case 0x0008A66Cu: goto L08A66C;
    case 0x0008A686u: goto L08A686;
    default: return -1;
    }
L08A632:
    /* 0x08A632 moveq #$7, d1 */ r->d[1] = 0x7u;
    /* 0x08A634 lea.l $41cd50.l, a4 */ r->a[4] = 0x0041CD50u;
    /* 0x08A63A moveq #$ff, d0 */ r->d[0] = 0xFFFFFFFFu;
L08A63C:
    /* 0x08A63C move.b d0, (a4) */ wr8(m, r->a[4], (uint8_t)r->d[0]);
    /* 0x08A63E lea.l $10(a4), a4 */ r->a[4] = r->a[4] + 0x10u;
    /* 0x08A642 dbra d1, $8a63c */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1] - 1u); if ((uint16_t)r->d[1] != 0xFFFFu) goto L08A63C;
L08A646:
    /* 0x08A646 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08A64A jsr $a86.w */ push_long(m, r, 0x0008A64Eu); r->pc = 0xA86u; return 0;
L08A64E:
    /* 0x08A64E addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08A650 moveq #$7, d7 */ r->d[7] = 0x7u;
    /* 0x08A652 lea.l $41cd50.l, a4 */ r->a[4] = 0x0041CD50u;
L08A658:
    /* 0x08A658 tst.b (a4) */ take = (int8_t)(rd8(m, r->a[4])) < (int8_t)(0u);
    /* 0x08A65A bmi.w $8a686 */ if (take) goto L08A686;
L08A65E:
    /* 0x08A65E lea.l (a4), a2 */ r->a[2] = r->a[4];
    /* 0x08A660 jsr $874e8(pc) */ push_long(m, r, 0x0008A664u); r->pc = 0x000874E8u; return 0;
L08A664:
    /* 0x08A664 beq.b $8a66c */ if (r->sr & 4u) goto L08A66C;
    /* 0x08A666 st.b (a4) */ wr8(m, r->a[4], 0xFFu);
    /* 0x08A668 bra.w $8a686 */ goto L08A686;
L08A66C:
    /* 0x08A66C move.w $a(a4), d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0xAu));
    /* 0x08A670 move.w $6(a4), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x6u));
    /* 0x08A674 move.w $8(a4), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x8u));
    /* 0x08A678 moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x08A67A move.w $e(a4), d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0xEu));
    /* 0x08A67E move.w $c(a4), d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0xCu));
    /* 0x08A682 jsr $87558(pc) */ push_long(m, r, 0x0008A686u); r->pc = 0x00087558u; return 0;
L08A686:
    /* 0x08A686 lea.l $10(a4), a4 */ r->a[4] = r->a[4] + 0x10u;
    /* 0x08A68A dbra d7, $8a658 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); if ((uint16_t)r->d[7] != 0xFFFFu) goto L08A658;
    /* 0x08A68E bra.b $8a646 */ goto L08A646;
}
