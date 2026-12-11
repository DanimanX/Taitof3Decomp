/* ROM 0x013D9E: stop the BGM (0x005A90), wait 0x30 frames by yielding the task
 * (0x0014F2), start BGM track 2 (0x005A6E), then clear the wait word of the
 * current task control block and jump back into the scheduler (0x0016D0 ->
 * 0x001512) so another task runs. */
#include "gl_auto.h"

/* ROM 0x0016D0: mark the current TCB (A6 = [0x413000]) and re-enter the task
 * scheduler loop at 0x001512; it resumes another task's saved register frame. */
static int sched_jump_16d0(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x413000u);                         /* 0x0016D0 movea.l $413000.l,a6 */
    wr16(m, r->a[6] - 2u, 0u);                            /* 0x0016D6 clr.w -$2(a6) */

    for (;;) {                                            /* 0x0016DA bra.w $1512 */
        r->a[6] += 0x1FEu;                                /* 0x001512 */
        if (r->a[6] >= 0x413000u) {                       /* 0x001516..0x00151C */
            r->a[7] = rd32(m, 0x413004u);                 /* 0x001520 */
            break;
        }
        uint16_t status = rd16(m, r->a[6]);               /* 0x0014B6 */
        r->a[6] += 2u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | status;       /* 0x0014B8 */
        if ((status & 0x8000u) == 0u)                     /* 0x0014B8 blt */
            continue;
        r->a[7] = rd32(m, r->a[6]);                       /* 0x0014BC */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(status + 1u);
        if (status == 0xFFFFu) {                          /* 0x0014C0 */
            uint32_t timer = r->a[7] + 0x40u;
            uint16_t remaining = (uint16_t)(rd16(m, timer) - 1u);
            wr16(m, timer, remaining);                    /* 0x0014C2 */
            if (remaining != 0u)                          /* 0x0014C6 */
                continue;
            wr32(m, 0x413000u, r->a[6]);                  /* 0x0014CA */
        } else {
            wr32(m, 0x413000u, r->a[6]);                  /* 0x0014DA */
            wr16(m, r->a[6] + 6u, 0u);                    /* 0x0014E0 */
            wr16(m, r->a[6] - 2u, 0xFFFFu);               /* 0x0014E4 */
        }

        for (unsigned i = 0; i < 8u; ++i) {               /* 0x0014D0, 0x0014E8 */
            r->d[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        for (unsigned i = 0; i < 7u; ++i) {
            r->a[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        break;
    }

    r->sr &= 0xF0FFu;                                     /* 0x0014D4, 0x0014EC, 0x001526 */
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;                 /* 0x0014D8, 0x0014F0, 0x00152A */
    r->a[7] += 4u;
    return 0;
}

int Gl_013D9E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0013DA4u);                          /* 0x013D9E jsr $5a90.l */
    if (Gl_005A90(m, r) < 0)
        return -1;

    push_word(m, r, 0x0030u);                             /* 0x013DA4 move.w #$30,-(a7) */
    push_long(m, r, 0x0013DAEu);                          /* 0x013DA8 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                        /* 0x013DAE addq.l #$2,a7 */

    r->d[0] = 2u;                                         /* 0x013DB0 moveq #$2,d0 */
    push_long(m, r, 0x0013DB8u);                          /* 0x013DB2 jsr $5a6e.l */
    if (Gl_005A6E(m, r) < 0)
        return -1;

    push_long(m, r, 0x0013DBEu);                          /* 0x013DB8 jsr $16d0.l */
    return sched_jump_16d0(m, r);
}
