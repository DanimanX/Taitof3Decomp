#include "kk_auto.h"

/* ROM 0x084BA4: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_084BA4(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00084BA4u: goto L084BA4;
    case 0x00084BBEu: goto L084BBE;
    case 0x00084BC6u: goto L084BC6;
    case 0x00084BD6u: goto L084BD6;
    case 0x00084BE4u: goto L084BE4;
    default: return -1;
    }
L084BA4:
    /* 0x084BA4 move.l $615e(a5), d0 */ r->d[0] = rd32(m, r->a[5] + 0x615Eu);
    /* 0x084BA8 asl.l #$3, d0 */ r->d[0] = (uint32_t)r->d[0] << 0x3u;
    /* 0x084BAA swap d0 */ r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x084BAC mulu.w #$145d, d0 */ r->d[0] = (uint32_t)(uint16_t)(uint16_t)r->d[0] * (uint16_t)0x145Du;
    /* 0x084BB0 add.l d0, d0 */ r->d[0] = r->d[0] + r->d[0];
    /* 0x084BB2 swap d0 */ r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x084BB4 move.w d0, $6172(a5) */ wr16(m, r->a[5] + 0x6172u, (uint16_t)r->d[0]);
    /* 0x084BB8 subq.w #$1, $e(a2) */ wr16(m, r->a[2] + 0xEu, rd16(m, r->a[2] + 0xEu) - 0x1u); take = rd16(m, r->a[2] + 0xEu) != 0u;
    /* 0x084BBC bne.b $84bea */ if (take) goto L084BEA;
L084BBE:
    /* 0x084BBE move.w #$5d, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x5Du);
    /* 0x084BC2 jsr $c4c.w */ push_long(m, r, 0x00084BC6u); r->pc = 0xC4Cu; return 0;
L084BC6:
    /* 0x084BC6 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x084BC8 addi.w #$3c, $e(a2) */ wr16(m, r->a[2] + 0xEu, rd16(m, r->a[2] + 0xEu) + 0x3Cu);
    /* 0x084BCE cmpi.w #$64, $c(a2) */ take = rd16(m, r->a[2] + 0xCu) >= 0x64u;
    /* 0x084BD4 bcc.b $84bdc */ if (take) goto L084BDC;
L084BD6:
    /* 0x084BD6 addi.w #$64, $e(a2) */ wr16(m, r->a[2] + 0xEu, rd16(m, r->a[2] + 0xEu) + 0x64u);
L084BDC:
    /* 0x084BDC cmpi.w #$190, $c(a2) */ take = rd16(m, r->a[2] + 0xCu) >= 0x190u;
    /* 0x084BE2 bcc.b $84bea */ if (take) goto L084BEA;
L084BE4:
    /* 0x084BE4 addi.w #$1e, $e(a2) */ wr16(m, r->a[2] + 0xEu, rd16(m, r->a[2] + 0xEu) + 0x1Eu);
L084BEA:
    /* 0x084BEA rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
