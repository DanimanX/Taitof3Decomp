/* ROM 0x006066: pop word arg, clear fighter A2 velocities/frame counter, update facing via Kk_0076F6, run sound/anim loop via Kk_007B8A/Kk_0066DE until +0x5E is set, then tail-jump to (A2+0x78). */
#include "kk_auto.h"

int Kk_006066(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x006090u) goto L_006090;                           /* back from the call, which yielded */
    r->a[7] += 2u;                                                 /* 0x006066 addq.l #$2, a7 */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x006068 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x00606C clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x006070 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x006074 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x006078 clr.w $62(a2) */

    push_long(m, r, 0x00006080u);                                  /* 0x00607C jsr $76f6.w */
    if (Kk_0076F6(m, r) < 0) {
        return -1;
    }

    while (rd16(m, a2 + 0x5Eu) == 0u) {                            /* 0x006080..0x006084 tst.w $5e(a2) ; bne.w $6092 */
        push_long(m, r, 0x0000608Cu);                              /* 0x006088 jsr $7b8a.w */
        if (Kk_007B8A(m, r) < 0) {
            return -1;
        }
        push_long(m, r, 0x00006090u);                              /* 0x00608C jsr $66de(pc) */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x006090 */
L_006090: ;
    }

    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x006092 clr.w $5e(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x006096 movea.l $78(a2), a0 */
    { r->pc = r->a[0]; return 0; }                              /* 0x00609A jmp (a0) (stack untouched) */
}
