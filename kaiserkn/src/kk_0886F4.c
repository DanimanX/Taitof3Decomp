#include "kk_auto.h"

/* ROM 0x0886F4: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_0886F4(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x000886F4u: goto L0886F4;
    case 0x0008872Eu: goto L08872E;
    case 0x00088732u: goto L088732;
    case 0x0008873Au: goto L08873A;
    case 0x00088744u: goto L088744;
    case 0x00088766u: goto L088766;
    default: return -1;
    }
L0886F4:
    /* 0x0886F4 link.w a6, #$ffe0 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 32u;
    /* 0x0886F8 move.l #$f00000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, 0x00F00000u);
    /* 0x088700 move.l #$280000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x00280000u);
    /* 0x088708 move.w #$28, -$14(a6) */ wr16(m, r->a[6] - 0x14u, 0x28u);
    /* 0x08870E move.w #$1, -$18(a6) */ wr16(m, r->a[6] - 0x18u, 0x1u);
    /* 0x088714 sf.b -$16(a6) */ wr8(m, r->a[6] - 0x16u, 0u);
    /* 0x088718 move.w #$fffd, -$12(a6) */ wr16(m, r->a[6] - 0x12u, 0xFFFDu);
    /* 0x08871E clr.w -$10(a6) */ wr16(m, r->a[6] - 0x10u, 0u);
    /* 0x088722 lea.l $88946(pc), a0 */ r->a[0] = 0x00088946u;
    /* 0x088726 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08872A jsr $87514(pc) */ push_long(m, r, 0x0008872Eu); r->pc = 0x00087514u; return 0;
L08872E:
    /* 0x08872E jsr $888fa(pc) */ push_long(m, r, 0x00088732u); r->pc = 0x000888FAu; return 0;
L088732:
    /* 0x088732 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x088736 jsr $a86.w */ push_long(m, r, 0x0008873Au); r->pc = 0xA86u; return 0;
L08873A:
    /* 0x08873A addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08873C cmpi.b #$3, $760c(a5) */ take = rd8(m, r->a[5] + 0x760Cu) < 0x3u;
    /* 0x088742 bcs.b $8872e */ if (take) goto L08872E;
L088744:
    /* 0x088744 move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x088748 move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x08874C move.w -$14(a6), d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x14u));
    /* 0x088750 addq.w #$4, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + 0x4u);
    /* 0x088752 addi.w #$40, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] + 0x40u);
    /* 0x088756 move.w #$4, d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(0x4u);
    /* 0x08875A move.w #$20c, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x20Cu);
    /* 0x08875E lea.l $8a6c4(pc), a1 */ r->a[1] = 0x0008A6C4u;
    /* 0x088762 jsr $8a690(pc) */ push_long(m, r, 0x00088766u); r->pc = 0x0008A690u; return 0;
L088766:
    /* 0x088766 st.b -$16(a6) */ wr8(m, r->a[6] - 0x16u, 0xFFu);
    /* 0x08876A moveq #$9, d7 */ r->d[7] = 0x9u;
    /* 0x08876C bra.w $88868 */ { r->pc = 0x00088868u; return 0; }
}
