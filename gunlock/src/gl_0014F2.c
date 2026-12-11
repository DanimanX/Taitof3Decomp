/* ROM 0x0014F2: save the yielding task and switch to the next runnable task. */
#include "gl_auto.h"

/* ROM 0x000824: load the diagnostic character graphics. */
static void load_diagnostic_font(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[7]);                          /* 0x000824 */
    r->a[7] += 4u;
    r->a[2] = 0x0D857Cu;                                 /* 0x000826 */
    r->a[1] = 0x61E000u;                                 /* 0x00082C */
    for (unsigned i = 0; i < 0x800u; ++i) {             /* 0x000832, 0x000838 */
        wr32(m, r->a[1], rd32(m, r->a[2]));             /* 0x000836 */
        r->a[1] += 4u;
        r->a[2] += 4u;
    }
    r->d[0] |= 0xFFFFu;
                                                        /* 0x00083C */
}

/* ROM 0x001D58: print an inline diagnostic string. */
static void print_inline(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);                          /* 0x001D58 */
    for (;;) {
        uint8_t glyph = rd8(m, r->a[1]++);              /* 0x001D5A */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | glyph;
        if (glyph == 0u)                               /* 0x001D5C */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);           /* 0x001D5E */
        r->a[0] += 0x80u;                               /* 0x001D60, 0x001D64 */
    }
    r->d[0] = (r->a[1] + 1u) & ~1u;                    /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]);                          /* 0x001D6E */
    r->a[7] += 4u;                                      /* 0x001D70 */
}

/* ROM 0x001A0A: display the task control block warning. */
static void warn_task_control_block(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001A10u);                          /* 0x001A0A */
    load_diagnostic_font(m, r);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0200u;        /* 0x001A10 */
    r->a[0] = 0x61C4B2u;                                 /* 0x001A14 */
    push_long(m, r, 0x001A20u);                          /* 0x001A1A */
    print_inline(m, r);
    r->a[7] += 4u;                                      /* 0x001A2C */
}

int Gl_0014F2(const f3mem_t *m, f3regs_t *r)
{
    r->sr |= 0x0700u;                                    /* 0x0014F2 */
    for (unsigned i = 7; i > 0; --i)                   /* 0x0014F6 */
        push_long(m, r, r->a[i - 1]);
    for (unsigned i = 8; i > 0; --i)
        push_long(m, r, r->d[i - 1]);
    r->a[6] = rd32(m, 0x413000u);                        /* 0x0014FA */
    wr32(m, r->a[6], r->a[7]);                           /* 0x001500 */
    uint16_t marker = rd16(m, r->a[6] + 0x10u);         /* 0x001502 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | marker;
    if (marker != rd16(m, r->a[6] + 0x12u)) {           /* 0x001506, 0x00150A */
        push_long(m, r, 0x001512u);                      /* 0x00150C */
        warn_task_control_block(m, r);
    }

    for (;;) {
        r->a[6] += 0x1FEu;                               /* 0x001512 */
        if (r->a[6] >= 0x413000u) {                      /* 0x001516, 0x00151C */
            r->a[7] = rd32(m, 0x413004u);                /* 0x001520 */
            break;
        }

        uint16_t status = rd16(m, r->a[6]);              /* 0x0014B6 */
        r->a[6] += 2u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | status;
        if ((status & 0x8000u) == 0u)                    /* 0x0014B8 */
            continue;
        r->a[7] = rd32(m, r->a[6]);                      /* 0x0014BC */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(status + 1u); /* 0x0014BE */
        if (status == 0xFFFFu) {                         /* 0x0014C0 */
            uint32_t timer = r->a[7] + 0x40u;
            uint16_t remaining = rd16(m, timer) - 1u;    /* 0x0014C2 */
            wr16(m, timer, remaining);
            if (remaining != 0u)                        /* 0x0014C6 */
                continue;
            wr32(m, 0x413000u, r->a[6]);                 /* 0x0014CA */
        } else {
            wr32(m, 0x413000u, r->a[6]);                 /* 0x0014DA */
            wr16(m, r->a[6] + 6u, 0u);                  /* 0x0014E0 */
            wr16(m, r->a[6] - 2u, 0xFFFFu);              /* 0x0014E4 */
        }

        for (unsigned i = 0; i < 8; ++i) {              /* 0x0014D0, 0x0014E8 */
            r->d[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        for (unsigned i = 0; i < 7; ++i) {
            r->a[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        break;
    }

    r->sr &= 0xF0FFu;                                    /* 0x0014D4, 0x0014EC, 0x001526 */
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;                 /* 0x0014D8, 0x0014F0, 0x00152A */
    r->a[7] += 4u;
    return 0;
}
