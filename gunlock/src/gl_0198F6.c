/* ROM 0x0198F6: Draw five tilemap blocks and release the current task. */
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

int Gl_0198F6(const f3mem_t *m, f3regs_t *r)
{
    r->a[3] = 0x616000; /* 0x0198F6 */
    r->a[2] = 0x01990A; /* 0x0198FC */
    push_long(m, r, 0x019904); /* 0x019900 */
    if (Gl_013090(m, r)) return -1;
    push_long(m, r, 0x01990A); /* 0x019904 */
    if (finish_task(m, r)) return -1;
    return 0;
}
