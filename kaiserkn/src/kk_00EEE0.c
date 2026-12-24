/* ROM 0x00EEE0: tail-jump thunk to fighter idle state 0x005606. */
#include "kk_auto.h"

/* ROM 0x005606: run fighter idle state (dispatching stand-up, turn-around, and crouch-exit substates), exiting via jmp ($78(A2)). */
int Kk_00EEE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    if (r->pc == 0x005680u) goto L_005680;                           /* back from the call, which yielded */
    if (r->pc == 0x005670u) goto L_005670;                           /* back from the call, which yielded */
    if ((rd8(m, a2 + 0u) & 0x10u) != 0u) {                         /* 0x00EEE0 jmp $5606.w ; 0x005606..0x00560C btst.b #$4,$0(a2) ; bne.w $6008 */
        return (r->pc = 0x006008u, Kk_006008(m, r));
    }
    if ((rd8(m, a2 + 0u) & 0x08u) != 0u) {                         /* 0x005610..0x005616 btst.b #$3,$0(a2) ; bne.w $5a0e */
        return (r->pc = 0x005A0Eu, Kk_005A0E(m, r));
    }
    if (rd16(m, a2 + 0xA4u) != 0u) {                               /* 0x00561A..0x00561E tst.w $a4(a2) ; bne.w $5854 */
        return Kk_005854(m, r);
    }
    if (rd16(m, a2 + 0x9Au) != 0u) {                               /* 0x005622..0x005626 tst.w $9a(a2) ; bne.w $5854 */
        return Kk_005854(m, r);
    }

    wr16(m, a2 + 0x5Au, 0u);                                       /* 0x00562A clr.w $5a(a2) */
    push_long(m, r, 0x00005632u);                                  /* 0x00562E jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x005632 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x005636 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x00563A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x00563E clr.l $40(a2) */
    wr16(m, a2 + 0x98u, 0u);                                       /* 0x005642 clr.w $98(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x005646 clr.w $9a(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                       /* 0x00564A clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                       /* 0x00564E clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x005652 clr.w $a2(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x005656 move.w #$a,$10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x00565C move.w $20(a2),$1e(a2) */

    if (rd8(m, a5 + 0x139Au) != 0u) {                              /* 0x005662..0x005666 tst.b $139a(a5) ; beq.b $5676 */
        wr16(m, a2 + 0x62u, 0u);                                   /* 0x005668 clr.w $62(a2) */
        push_long(m, r, 0x00005670u);                              /* 0x00566C jsr $66de(pc) */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x005670 */
L_005670:
        r->a[0] = rd32(m, a2 + 0x78u);                             /* 0x005670 movea.l $78(a2),a0 */
        { r->pc = r->a[0]; return 0; }                          /* 0x005674 jmp (a0) (stack untouched) */
    }

    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x96u));                      /* 0x005676 move.w $96(a2),$62(a2) */
    push_long(m, r, 0x00005680u);                                  /* 0x00567C jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x005680 */
L_005680:
    wr16(m, a2 + 0x96u, rd16(m, a2 + 0x62u));                      /* 0x005680 move.w $62(a2),$96(a2) */
    push_long(m, r, 0x0000568Au);                                  /* 0x005686 jsr $765c(pc) */
    if (Kk_00765C(m, r) < 0) {
        return -1;
    }
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x00568A movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                              /* 0x00568E jmp (a0) (stack untouched) */
}
