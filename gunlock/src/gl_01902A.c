/* ROM 0x01902A: coroutine task to clear two tilemap layers across yields, then release task. */
#include "gl_auto.h"

/* ROM 0x0016D0: release the current task and resume the scheduler. */
static int finish_task(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x413000u);                        /* 0x0016D0 movea.l $413000.l,a6 */
    wr16(m, r->a[6] - 2u, 0u);                          /* 0x0016D6 clr.w -$2(a6) */
    for (;;) {                                           /* 0x0016DA bra.w $1512 */
        r->a[6] += 0x1FEu;                               /* 0x001512 lea.l $1fe(a6),a6 */
        if (r->a[6] >= 0x413000u) {                      /* 0x001516, 0x00151C */
            r->a[7] = rd32(m, 0x413004u);                /* 0x001520 movea.l $413004.l,a7 */
            break;
        }

        /* 0x0014B6..0x0014F0 (no capture reaches it yet, not counted) */
        uint16_t status = rd16(m, r->a[6]);
        r->a[6] += 2u;
        r->d[1] = set_word(r->d[1], status);
        if ((status & 0x8000u) == 0u)
            continue;
        r->a[7] = rd32(m, r->a[6]);
        r->d[1] = set_word(r->d[1], (uint16_t)(status + 1u));
        if (status == 0xFFFFu) {
            uint32_t timer = r->a[7] + 0x40u;
            uint16_t remaining = (uint16_t)(rd16(m, timer) - 1u);
            wr16(m, timer, remaining);
            if (remaining != 0u)
                continue;
            wr32(m, 0x413000u, r->a[6]);
        } else {
            wr32(m, 0x413000u, r->a[6]);
            wr16(m, r->a[6] + 6u, 0u);
            r->a[6] -= 2u;
            wr16(m, r->a[6], 0xFFFFu);
        }
        for (unsigned i = 0; i < 8u; ++i) {
            r->d[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        for (unsigned i = 0; i < 7u; ++i) {
            r->a[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        break;
    }

    r->sr &= 0xF0FFu;                                    /* 0x001526 andi.w #$f0ff,sr */
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;                /* 0x00152A rts */
    r->a[7] += 4u;
    return 0;
}

static int yield_one(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    push_word(m, r, 1u);                                 /* move.w #$1,-(a7) */
    push_long(m, r, ret_pc);                             /* jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0 || r->pc != ret_pc)
        return -1;
    r->a[7] += 2u;                                       /* addq.l #$2,a7 */
    return 0;
}

int Gl_01902A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (yield_one(m, r, 0x019034u) < 0)                  /* 0x01902A..0x019034 */
        return -1;
    r->d[0] = 0u;                                        /* 0x019036 moveq #$0,d0 */
    r->a[0] = rd32(m, a5 - 0x5CC4u);                     /* 0x019038 movea.l -$5cc4(a5),a0 */
    push_long(m, r, 0x019042u);                          /* 0x01903C jsr $133fc.l */
    if (Gl_0133FC(m, r) < 0)
        return -1;

    if (yield_one(m, r, 0x01904Cu) < 0)                  /* 0x019042..0x01904C */
        return -1;
    r->d[0] = 0u;                                        /* 0x01904E moveq #$0,d0 */
    r->a[0] = rd32(m, a5 - 0x5CC4u);                     /* 0x019050 movea.l -$5cc4(a5),a0 */
    push_long(m, r, 0x01905Au);                          /* 0x019054 jsr $133fc.l */
    if (Gl_0133FC(m, r) < 0)
        return -1;

    if (yield_one(m, r, 0x019064u) < 0)                  /* 0x01905A..0x019064 */
        return -1;
    r->d[0] = set_word(r->d[0], 0x003Fu);                /* 0x019066 move.w #$3f,d0 */
    r->a[0] = rd32(m, a5 - 0x5CB4u);                     /* 0x01906A movea.l -$5cb4(a5),a0 */
    push_long(m, r, 0x019074u);                          /* 0x01906E jsr $133fc.l */
    if (Gl_0133FC(m, r) < 0)
        return -1;

    if (yield_one(m, r, 0x01907Eu) < 0)                  /* 0x019074..0x01907E */
        return -1;
    r->d[0] = set_word(r->d[0], 0x003Fu);                /* 0x019080 move.w #$3f,d0 */
    r->a[0] = rd32(m, a5 - 0x5CB4u);                     /* 0x019084 movea.l -$5cb4(a5),a0 */
    push_long(m, r, 0x01908Eu);                          /* 0x019088 jsr $133fc.l */
    if (Gl_0133FC(m, r) < 0)
        return -1;

    push_long(m, r, 0x019094u);                          /* 0x01908E jsr $16d0.l */
    return finish_task(m, r);
}
