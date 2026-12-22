#include "kk_auto.h"

/* ROM 0x089EE2: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_089EE2(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00089EE2u: goto L089EE2;
    case 0x00089EEAu: goto L089EEA;
    case 0x00089F04u: goto L089F04;
    case 0x00089F0Au: goto L089F0A;
    case 0x00089F12u: goto L089F12;
    case 0x00089F38u: goto L089F38;
    case 0x00089F40u: goto L089F40;
    case 0x00089F44u: goto L089F44;
    case 0x00089F48u: goto L089F48;
    default: return -1;
    }
L089EE2:
    /* 0x089EE2 move.w #$28, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x28u);
    /* 0x089EE6 jsr $a86.w */ push_long(m, r, 0x00089EEAu); r->pc = 0xA86u; return 0;
L089EEA:
    /* 0x089EEA addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x089EEC st.b $5797(a5) */ wr8(m, r->a[5] + 0x5797u, 0xFFu);
    /* 0x089EF0 move.l #$ff0000, d6 */ r->d[6] = 0x00FF0000u;
L089EF6:
    /* 0x089EF6 move.l #$fff80000, d0 */ r->d[0] = 0xFFF80000u;
    /* 0x089EFC sub.l d6, d0 */ r->d[0] = r->d[0] - r->d[6];
    /* 0x089EFE asr.l #$3, d0 */ r->d[0] = (int32_t)r->d[0] >> 0x3u;
    /* 0x089F00 add.l d0, d6 */ r->d[6] = r->d[6] + r->d[0]; take = (int32_t)r->d[6] >= 0;
    /* 0x089F02 bpl.b $89f06 */ if (take) goto L089F06;
L089F04:
    /* 0x089F04 moveq #$0, d6 */ r->d[6] = 0x0u;
L089F06:
    /* 0x089F06 jsr $89f48(pc) */ push_long(m, r, 0x00089F0Au); r->pc = 0x00089F48u; return 0;
L089F0A:
    /* 0x089F0A move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x089F0E jsr $a86.w */ push_long(m, r, 0x00089F12u); r->pc = 0xA86u; return 0;
L089F12:
    /* 0x089F12 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x089F14 tst.b $760c(a5) */ take = rd8(m, r->a[5] + 0x760Cu) == 0u;
    /* 0x089F18 beq.b $89ef6 */ if (take) goto L089EF6;
    /* 0x089F1A sf.b $5797(a5) */ wr8(m, r->a[5] + 0x5797u, 0u);
    /* 0x089F1E move.l #$10000, d7 */ r->d[7] = 0x00010000u;
L089F24:
    /* 0x089F24 addi.l #$20000, d7 */ r->d[7] = r->d[7] + 0x00020000u;
    /* 0x089F2A add.l d7, d6 */ r->d[6] = r->d[6] + r->d[7];
    /* 0x089F2C cmpi.l #$ff0000, d6 */ take = r->d[6] >= 0x00FF0000u;
    /* 0x089F32 bcc.b $89f44 */ if (take) goto L089F44;
    /* 0x089F34 jsr $89f48(pc) */ push_long(m, r, 0x00089F38u); r->pc = 0x00089F48u; return 0;
L089F38:
    /* 0x089F38 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x089F3C jsr $a86.w */ push_long(m, r, 0x00089F40u); r->pc = 0xA86u; return 0;
L089F40:
    /* 0x089F40 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x089F42 bra.b $89f24 */ goto L089F24;
L089F44:
    /* 0x089F44 jsr $cfe.w */ push_long(m, r, 0x00089F48u); r->pc = 0xCFEu; return 0;
L089F48:
    /* 0x089F48 move.w #$28, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x28u);
    /* 0x089F4C move.l #$f0, d2 */ r->d[2] = 0xF0u;
    /* 0x089F52 move.w d1, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1]);
    /* 0x089F54 move.l d6, d4 */ r->d[4] = r->d[6];
    /* 0x089F56 move.w #$1, d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(0x1u);
    /* 0x089F5A move.w #$312, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x312u);
    /* 0x089F5E move.w #$1311, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x1311u);
    /* 0x089F62 bra.w $87558 */ { r->pc = 0x00087558u; return 0; }
}
