/* ROM 0x00F900: set fighter A2 action table 0x00F946, anim 0x11, priority 0x0C, and run state loop 0x00605A exiting via jmp ($78(A2)).
 * ROM 0x00F90A: Ghidra's separate entry for the immediate word ($11) of the move.w #$11,$5a(a2) at 0x00F908 inside this routine (covered by this translation). */
#include "kk_auto.h"

/* ROM 0x00605A: init anim/task 0x10, clear velocity/frame counter, run facing helper 0x0076F6, loop 0x007B8A+0x0066DE until A2+0x5E!=0, then jmp ($78(A2)). */
static int sKk_00605A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x0000605Eu);                                  /* 0x00605A jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_word(m, r, 0x0010u);                                      /* 0x00605E move.w #$10,-(a7) */
    push_long(m, r, 0x00006066u);                                  /* 0x006062 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                 /* 0x006066 addq.l #$2,a7 */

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
        /* 0x006088..0x006090 (no capture reaches it yet, not counted) */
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
    }

    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x006092 clr.w $5e(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x006096 movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                              /* 0x00609A jmp (a0) (stack untouched) */
}

int Kk_00F900(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr32(m, a2 + 0xB8u, 0x0000F946u);                              /* 0x00F900 move.l #$f946,$b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0011u);                                  /* 0x00F908 move.w #$11,$5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                  /* 0x00F90E move.w #$c,$10(a2) */
    return sKk_00605A(m, r);                                       /* 0x00F914 jmp $605a.w */
}
