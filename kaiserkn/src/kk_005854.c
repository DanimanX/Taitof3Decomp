/* ROM 0x005854: set anim 4 on fighter A2, advance anim script via Kk_0066D0/Kk_0066DE with frame counter A2+0xA4, clear A2+0xA4/A2+0x5E if finished, and tail-jump to (A2+0x78). */
#include "kk_auto.h"

int Kk_005854(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x005888u) goto L_005888;                           /* back from the call, which yielded */
    wr16(m, a2 + 0x5Au, 0x0004u);                                   /* 0x005854 move.w #$4,$5a(a2) */
    push_long(m, r, 0x0000585Eu);                                   /* 0x00585A jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                        /* 0x00585E clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                        /* 0x005862 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                        /* 0x005866 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                        /* 0x00586A clr.l $40(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                        /* 0x00586E clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                   /* 0x005872 move.w #$a,$10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                       /* 0x005878 move.w $20(a2),$1e(a2) */
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA4u));                       /* 0x00587E move.w $a4(a2),$62(a2) */
    push_long(m, r, 0x00005888u);                                   /* 0x005884 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x005888 */

L_005888:
    wr16(m, a2 + 0xA4u, rd16(m, a2 + 0x62u));                       /* 0x005888 move.w $62(a2),$a4(a2) */
    if (rd16(m, a2 + 0x5Eu) != 0u) {                                /* 0x00588E..0x005892 tst.w $5e(a2) ; beq.b $589c */
        wr16(m, a2 + 0xA4u, 0u);                                    /* 0x005894 clr.w $a4(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                    /* 0x005898 clr.w $5e(a2) */
    }
    r->a[0] = rd32(m, a2 + 0x78u);                                  /* 0x00589C movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                               /* 0x0058A0 jmp (a0) (stack untouched) */
}
