#include "kk_auto.h"

/* ROM 0x089884: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_089884(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00089884u: goto L089884;
    case 0x000898B0u: goto L0898B0;
    case 0x000898B2u: goto L0898B2;
    case 0x000898C0u: goto L0898C0;
    case 0x000898C8u: goto L0898C8;
    case 0x000898CEu: goto L0898CE;
    case 0x000898D2u: goto L0898D2;
    case 0x000898DAu: goto L0898DA;
    case 0x000898DEu: goto L0898DE;
    case 0x000898E6u: goto L0898E6;
    case 0x00089900u: goto L089900;
    default: return -1;
    }
L089884:
    /* 0x089884 link.w a6, #$ffe0 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 32u;
    /* 0x089888 move.l #$2500000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, 0x02500000u);
    /* 0x089890 move.l #$300000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x00300000u);
    /* 0x089898 move.w #$3, -$18(a6) */ wr16(m, r->a[6] - 0x18u, 0x3u);
    /* 0x08989E move.w #$210, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x210u);
    /* 0x0898A4 lea.l $89926(pc), a0 */ r->a[0] = 0x00089926u;
L0898A8:
    /* 0x0898A8 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x0898AC jsr $87514(pc) */ push_long(m, r, 0x000898B0u); r->pc = 0x00087514u; return 0;
L0898B0:
    /* 0x0898B0 bra.b $898ce */ goto L0898CE;
L0898B2:
    /* 0x0898B2 cmpi.b #$1, $760c(a5) */ take = rd8(m, r->a[5] + 0x760Cu) != 0x1u;
    /* 0x0898B8 bne.b $898c0 */ if (take) goto L0898C0;
    /* 0x0898BA lea.l $8991e(pc), a0 */ r->a[0] = 0x0008991Eu;
    /* 0x0898BE bra.b $898a8 */ goto L0898A8;
L0898C0:
    /* 0x0898C0 cmpi.b #$2, $760c(a5) */ take = rd8(m, r->a[5] + 0x760Cu) != 0x2u;
    /* 0x0898C6 bne.b $898ce */ if (take) goto L0898CE;
L0898C8:
    /* 0x0898C8 lea.l $8992c(pc), a0 */ r->a[0] = 0x0008992Cu;
    /* 0x0898CC bra.b $898a8 */ goto L0898A8;
L0898CE:
    /* 0x0898CE jsr $898de(pc) */ push_long(m, r, 0x000898D2u); r->pc = 0x000898DEu; return 0;
L0898D2:
    /* 0x0898D2 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x0898D6 jsr $a86.w */ push_long(m, r, 0x000898DAu); r->pc = 0xA86u; return 0;
L0898DA:
    /* 0x0898DA addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x0898DC bra.b $898b2 */ goto L0898B2;
L0898DE:
    /* 0x0898DE lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x0898E2 jsr $874ba(pc) */ push_long(m, r, 0x000898E6u); r->pc = 0x000874BAu; return 0;
L0898E6:
    /* 0x0898E6 move.w #$30, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x30u);
    /* 0x0898EA move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x0898EE move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x0898F2 moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x0898F4 move.w -$18(a6), d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x18u));
    /* 0x0898F8 move.w -$16(a6), d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x16u));
    /* 0x0898FC jsr $87558(pc) */ push_long(m, r, 0x00089900u); r->pc = 0x00087558u; return 0;
L089900:
    /* 0x089900 move.w #$30, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x30u);
    /* 0x089904 move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x089908 addq.w #$6, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + 0x6u);
    /* 0x08990A move.w d1, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1]);
    /* 0x08990C move.l #$80600000, d4 */ r->d[4] = 0x80600000u;
    /* 0x089912 move.w #$30a, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x30Au);
    /* 0x089916 move.w #$12ae, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x12AEu);
    /* 0x08991A bra.w $87558 */ { r->pc = 0x00087558u; return 0; }
}
