/* ROM 0x005FA4: reset fighter motion/state fields, update facing via Kk_0076F0, select anim 0x0B (bit 1 of A2+0x67 set) or 0x0D (clear), tick animation once via Kk_0066D0/Kk_0066DE with counter A2+0x9C, and exit via jmp ($78(A2)).
 * ROM 0x006000: Ghidra's separate entry for the destination displacement word ($009C) of the move.w $62(a2),$9c(a2) at 0x005FFC, mid-instruction inside this routine (covered by this translation).
 */
#include "kk_auto.h"

int Kk_005FA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x005FFCu) goto L_005FFC;                           /* back from the call, which yielded */
    push_long(m, r, 0x00005FA8u);                                  /* 0x005FA4 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x005FA8 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x005FAC clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x005FB0 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x005FB4 clr.l $40(a2) */
    wr16(m, a2 + 0x98u, 0u);                                       /* 0x005FB8 clr.w $98(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x005FBC clr.w $9a(a2) */
    wr16(m, a2 + 0x9Eu, 0u);                                       /* 0x005FC0 clr.w $9e(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                       /* 0x005FC4 clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x005FC8 clr.w $a2(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005FCC clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x005FD0 move.w #$a, $10(a2) */

    push_long(m, r, 0x00005FDAu);                                  /* 0x005FD6 jsr $76f0(pc) */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    wr16(m, a2 + 0x5Au, 0x000Bu);                                  /* 0x005FDA move.w #$b, $5a(a2) */
    if ((rd8(m, a2 + 0x67u) & 0x02u) == 0u) {                      /* 0x005FE0..0x005FE6 btst.b #$1, $67(a2) ; bne.b $5fee */
        wr16(m, a2 + 0x5Au, 0x000Du);                              /* 0x005FE8 move.w #$d, $5a(a2) */
    }

    push_long(m, r, 0x00005FF2u);                                  /* 0x005FEE jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x9Cu));                      /* 0x005FF2 move.w $9c(a2), $62(a2) */

    push_long(m, r, 0x00005FFCu);                                  /* 0x005FF8 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x005FFC */

L_005FFC:
    wr16(m, a2 + 0x9Cu, rd16(m, a2 + 0x62u));                      /* 0x005FFC move.w $62(a2), $9c(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x006002 movea.l $78(a2), a0 */
    { r->pc = r->a[0]; return 0; }                              /* 0x006006 jmp (a0) (stack untouched) */
}
