/* ROM 0x019E96: wait for four scroll positions and spawn an object at each one. */
#include "gl_auto.h"

/* ROM 0x0016D0: release the current task and resume the scheduler. */
static int finish_task(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x413000u);                        /* 0x0016D0 movea.l */
    wr16(m, r->a[6] - 2u, 0u);                          /* 0x0016D6 clr.w */
    for (;;) {                                           /* 0x0016DA bra.w */
        r->a[6] += 0x1FEu;                               /* 0x001512 lea */
        if (r->a[6] >= 0x413000u) {                      /* 0x001516, 0x00151C */
            r->a[7] = rd32(m, 0x413004u);                /* 0x001520 movea.l */
            break;
        }

        /* 0x0014B6..0x0014F0 (no capture reaches it yet, not counted) */
        uint16_t status = rd16(m, r->a[6]);
        r->a[6] += 2u;
        r->d[1] = set_word(r->d[1], status);
        if ((status & 0x8000u) == 0u)
            continue;
        r->a[7] = rd32(m, r->a[6]);
        r->d[1] = set_word(r->d[1], status + 1u);
        if (status == 0xFFFFu) {
            uint32_t timer = r->a[7] + 0x40u;
            uint16_t remaining = rd16(m, timer) - 1u;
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
        for (unsigned i = 0; i < 8; ++i) {
            r->d[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        for (unsigned i = 0; i < 7; ++i) {
            r->a[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        break;
    }

    r->sr &= 0xF0FFu;                                    /* 0x001526 andi.w */
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;                /* 0x00152A rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_019E96(const f3mem_t *m, f3regs_t *r)
{
    r->d[3] = 6u;                                        /* 0x019E96 moveq */
    r->d[4] = 0u;                                        /* 0x019E98 moveq */
    r->a[3] = 0x019ED2u;                                 /* 0x019E9A lea */
    for (;;) {
        uint16_t threshold = rd16(m, r->a[3]);           /* 0x019E9E move.w */
        r->a[3] += 2u;
        r->d[7] = set_word(r->d[7], threshold);
        if ((int16_t)threshold < 0)                      /* 0x019EA0 bmi */
            break;

        r->d[7] = (uint32_t)(int32_t)(int16_t)threshold << 8; /* 0x019EA2, 0x019EA4 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]) << 8; /* 0x019EA6..0x019EAA */
        r->a[3] += 2u;
        r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]) << 8; /* 0x019EAC..0x019EB0 */
        r->a[3] += 2u;
        do {
            push_word(m, r, 1u);                        /* 0x019EB2 move.w */
            push_long(m, r, 0x019EBCu);                  /* 0x019EB6 jsr */
            if (Gl_0014F2(m, r) < 0 || r->pc != 0x019EBCu)
                return -1;
            r->a[7] += 2u;                               /* 0x019EBC addq.l */
        } while ((int32_t)r->d[7] > (int32_t)rd32(m, r->a[5] - 0x2964u)); /* 0x019EBE, 0x019EC2 */
        push_long(m, r, 0x019ECAu);                      /* 0x019EC4 jsr */
        if (Gl_03A590(m, r) < 0)
            return -1;
    }                                                    /* 0x019ECA bra */

    push_long(m, r, 0x019ED2u);                          /* 0x019ECC jsr */
    return finish_task(m, r);
}
