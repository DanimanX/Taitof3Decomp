#include "kk_auto.h"

/* ROM 0x089438: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_089438(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00089438u: goto L089438;
    case 0x00089464u: goto L089464;
    case 0x00089472u: goto L089472;
    case 0x00089478u: goto L089478;
    case 0x0008948Au: goto L08948A;
    case 0x0008949Cu: goto L08949C;
    case 0x0008949Eu: goto L08949E;
    case 0x000894A2u: goto L0894A2;
    case 0x000894AAu: goto L0894AA;
    default: return -1;
    }
L089438:
    /* 0x089438 link.w a6, #$ffe0 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 32u;
    /* 0x08943C move.l #$1f00000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, 0x01F00000u);
    /* 0x089444 move.l #$280000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x00280000u);
    /* 0x08944C move.w #$2, -$18(a6) */ wr16(m, r->a[6] - 0x18u, 0x2u);
    /* 0x089452 move.w #$314, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x314u);
    /* 0x089458 lea.l $89510(pc), a0 */ r->a[0] = 0x00089510u;
    /* 0x08945C lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x089460 jsr $87514(pc) */ push_long(m, r, 0x00089464u); r->pc = 0x00087514u; return 0;
L089464:
    /* 0x089464 move.w #$214, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x214u);
    /* 0x08946A lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08946E jsr $874ba(pc) */ push_long(m, r, 0x00089472u); r->pc = 0x000874BAu; return 0;
L089472:
    /* 0x089472 cmpi.w #$4000, d0 */ take = (uint16_t)r->d[0] < 0x4000u;
    /* 0x089476 bcs.b $89482 */ if (take) goto L089482;
L089478:
    /* 0x089478 andi.w #$3fff, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & 0x3FFFu);
    /* 0x08947C move.w #$314, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x314u);
L089482:
    /* 0x089482 cmpi.b #$1, $760c(a5) */ take = rd8(m, r->a[5] + 0x760Cu) != 0x1u;
    /* 0x089488 bne.b $8949e */ if (take) goto L08949E;
L08948A:
    /* 0x08948A move.b #$10, $760c(a5) */ wr8(m, r->a[5] + 0x760Cu, 0x10u);
    /* 0x089490 lea.l $894ec(pc), a0 */ r->a[0] = 0x000894ECu;
    /* 0x089494 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x089498 jsr $87514(pc) */ push_long(m, r, 0x0008949Cu); r->pc = 0x00087514u; return 0;
L08949C:
    /* 0x08949C bra.b $89464 */ goto L089464;
L08949E:
    /* 0x08949E jsr $894b6(pc) */ push_long(m, r, 0x000894A2u); r->pc = 0x000894B6u; return 0;
L0894A2:
    /* 0x0894A2 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x0894A6 jsr $a86.w */ push_long(m, r, 0x000894AAu); r->pc = 0xA86u; return 0;
L0894AA:
    /* 0x0894AA addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x0894AC bra.b $89464 */ goto L089464;
}
