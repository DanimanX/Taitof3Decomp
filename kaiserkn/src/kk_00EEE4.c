/* ROM 0x00EEE4: tail-jump thunk to fighter walk-forward state 0x005690 (sets anim 1 and velocity A2+0x44, then runs 0x005708..0x005766). */
#include "kk_auto.h"

/* ROM 0x005708: shared walk tail — update facing via 0x0076F0, apply signed X velocity D0 to A2+0x34, tick anim via 0x0066D0/0x0066DE with counter A2+0x98, and exit via jmp ($78(A2)). */
static int sKk_005708(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x00575Cu) goto L_00575C;                           /* back from 0x0066DE, which yielded */
    uint32_t d0;

    push_long(m, r, r->d[0]);                                      /* 0x005708 movem.l d0,-(a7) */
    push_long(m, r, 0x00005710u);                                  /* 0x00570C jsr $76f0(pc) */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }
    d0 = rd32(m, r->a[7]);                                         /* 0x005710 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                      /* 0x005714..0x00571A btst.b #$0,$c(a2) ; beq.b $571e */
        d0 = (uint32_t)(0u - d0);                                  /* 0x00571C neg.l d0 */
    }
    r->d[0] = d0;
    wr32(m, a2 + 0x34u, d0);                                       /* 0x00571E move.l d0,$34(a2) */

    push_long(m, r, 0x00005726u);                                  /* 0x005722 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x38u, 0u);                                       /* 0x005726 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x00572A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x00572E clr.l $40(a2) */
    wr16(m, a2 + 0x96u, 0u);                                       /* 0x005732 clr.w $96(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x005736 clr.w $9a(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                       /* 0x00573A clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                       /* 0x00573E clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x005742 clr.w $a2(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x005746 move.w #$a,$10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x00574C move.w $20(a2),$1e(a2) */
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x98u));                      /* 0x005752 move.w $98(a2),$62(a2) */

    push_long(m, r, 0x0000575Cu);                                  /* 0x005758 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x00575C */

L_00575C:
    wr16(m, a2 + 0x98u, rd16(m, a2 + 0x62u));                      /* 0x00575C move.w $62(a2),$98(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x005762 movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                              /* 0x005766 jmp (a0) (stack untouched) */
}

int Kk_00EEE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x00575Cu) return sKk_005708(m, r);

    wr16(m, a2 + 0x5Au, 0x0001u);                                  /* 0x00EEE4 jmp $5690.w ; 0x005690 move.w #$1,$5a(a2) */
    r->d[0] = rd32(m, a2 + 0x44u);                                 /* 0x005696 move.l $44(a2),d0 */
    return sKk_005708(m, r);                                       /* 0x00569A bra.b $5708 */
}
