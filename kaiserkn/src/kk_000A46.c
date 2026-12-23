/* ROM 0x000A46: per-frame task scheduler: resume the next runnable task, or tick the delay counters and return. */
/*
 * Also entered at 0x000A86 (a task yields) and 0x000A90 (from 0x000D32).
 * seg.py cap 000A46 all EXIT=000A70,000A84,000AE8,000AFC,000B54
 * A segment ends at the rts that enters a task (0x000A70, 0x000A84, 0x000AE8,
 * 0x000AFC) or at the final return to the caller (0x000B54).
 */
#include "kk_auto.h"

/* movem.l (a7)+, d0-d7/a0-a6 ; the task's rts is the segment exit */
static int resume_task(const f3mem_t *m, f3regs_t *r, uint32_t exit_pc)
{
    uint32_t sp = r->a[7];
    for (int i = 0; i < 8; i++) r->d[i] = rd32(m, sp + 4u * (uint32_t)i);
    for (int i = 0; i < 7; i++) r->a[i] = rd32(m, sp + 32u + 4u * (uint32_t)i);
    r->a[7] = sp + 60u;
    r->pc = exit_pc;
    return 0;
}

static int leave(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_000A46(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a6, task;
    uint16_t d1;

    switch (r->pc) {
    case 0x000A46u: break;
    case 0x000A86u:                                                   /* a task yields: save its registers */
        for (int i = 6; i >= 0; i--) push_long(m, r, r->a[i]);        /* 0x000A86 */
        for (int i = 7; i >= 0; i--) push_long(m, r, r->d[i]);
        r->a[6] = rd32(m, 0x40E162u);                                 /* 0x000A8A */
        /* fall through */
    case 0x000A90u:                                                   /* tail jump from 0x000D32 */
        a6 = r->a[6];
        wr32(m, a6, r->a[7]);                                         /* 0x000A90 */
        if (rd8(m, a5 - 0x1E92u) != 0u) goto slow_next;               /* 0x000A92, 0x000A96 */
        goto fast_next;
    /* the rts that ends each segment, run on its own */
    case 0x000A84u: return leave(m, r);                               /* 0x000A84 rts: into the task (first pass) */
    case 0x000AE8u: return leave(m, r);                               /* 0x000AE8 rts: into the task (slow pass, delay over) */
    case 0x000AFCu: return leave(m, r);                               /* 0x000AFC rts: into the task (slow pass) */
    case 0x000B54u: return leave(m, r);                               /* 0x000B54 rts: no task left, back to 0x00076A */
    default: return -1;
    }

    wr32(m, 0x40E166u, r->a[7]);                                      /* 0x000A46 */
    a6 = 0x408162u;                                                   /* 0x000A4C */

    do {
        task = a6;
        d1 = rd16(m, a6);                                             /* 0x000A52 */
        r->d[1] = set_word(r->d[1], d1);
        a6 += 2u;
        if (d1 & 0x8000u) {                                           /* 0x000A54 */
            r->a[7] = rd32(m, a6);                                    /* 0x000A58 */
            d1 = (uint16_t)(d1 + 1u);                                 /* 0x000A5A */
            r->d[1] = set_word(r->d[1], d1);
            if (d1 != 0u) {                                           /* 0x000A5C bcc: not 0xFFFF before */
                wr32(m, 0x40E162u, a6);                               /* 0x000A72 */
                wr16(m, a6 + 6u, 0u);                                 /* 0x000A78 */
                wr16(m, task, 0xFFFFu);                               /* 0x000A7C */
                return resume_task(m, r, 0x000A84u);                  /* 0x000A80 */
            }
            uint16_t delay = (uint16_t)(rd16(m, r->a[7] + 0x40u) - 1u);
            wr16(m, r->a[7] + 0x40u, delay);                          /* 0x000A5E */
            if (delay == 0u) {                                        /* 0x000A62 */
                wr32(m, 0x40E162u, a6);                               /* 0x000A66 */
                return resume_task(m, r, 0x000A70u);                  /* 0x000A6C */
            }
        }
fast_next:
        a6 += 0x1FEu;                                                 /* 0x000A9A */
        r->a[6] = a6;
    } while (a6 < 0x40E162u);                                         /* 0x000A9E, 0x000AA4 */

    if (rd8(m, a5 - 0x1E94u) == 1u) {                                 /* 0x000AA6, 0x000AAC */
        wr8(m, a5 - 0x1E93u, rd8(m, a5 - 0x1E95u));                   /* 0x000AB0 */
        wr8(m, a5 - 0x1E93u, (uint8_t)(rd8(m, a5 - 0x1E93u) + 1u));   /* 0x000AB6 */
        wr8(m, a5 - 0x1E92u, 0xFFu);                                  /* 0x000ABA */
        do {
            a6 = 0x408162u;                                           /* 0x000ABE */
            do {
                task = a6;
                d1 = rd16(m, a6);                                     /* 0x000AC4 */
                r->d[1] = set_word(r->d[1], d1);
                a6 += 2u;
                if (d1 & 0x8000u) {                                   /* 0x000AC6 */
                    r->a[7] = rd32(m, a6);                            /* 0x000ACA */
                    uint16_t d0 = rd16(m, a6 + 0x0Cu);                /* 0x000ACC */
                    r->d[0] = set_word(r->d[0], d0);
                    if (d0 != 0u) {                                   /* 0x000AD0 */
                        d1 = (uint16_t)(d1 + 1u);                     /* 0x000AD2 */
                        r->d[1] = set_word(r->d[1], d1);
                        if (d1 != 0u) {                               /* 0x000AD4 */
                            wr32(m, 0x40E162u, a6);                   /* 0x000AEA */
                            wr16(m, a6 + 6u, 0u);                     /* 0x000AF0 */
                            wr16(m, task, (uint16_t)(rd16(m, task) | 0xFF00u)); /* 0x000AF4 */
                            return resume_task(m, r, 0x000AFCu);      /* 0x000AF8 */
                        }
                        uint16_t delay = (uint16_t)(rd16(m, r->a[7] + 0x40u) - 1u);
                        wr16(m, r->a[7] + 0x40u, delay);              /* 0x000AD6 */
                        if (delay == 0u) {                            /* 0x000ADA */
                            wr32(m, 0x40E162u, a6);                   /* 0x000ADE */
                            return resume_task(m, r, 0x000AE8u);      /* 0x000AE4 */
                        }
                    }
                }
slow_next:
                a6 += 0x1FEu;                                         /* 0x000AFE */
                r->a[6] = a6;
            } while (a6 < 0x40E162u);                                 /* 0x000B02, 0x000B08 */
            wr8(m, a5 - 0x1E93u, (uint8_t)(rd8(m, a5 - 0x1E93u) - 1u)); /* 0x000B0A */
        } while (rd8(m, a5 - 0x1E93u) != 0u);                         /* 0x000B0E */
    }

    wr8(m, a5 - 0x1E92u, 0u);                                         /* 0x000B10 */
    uint8_t c = (uint8_t)(rd8(m, a5 - 0x1E94u) - 1u);                 /* 0x000B14 */
    wr8(m, a5 - 0x1E94u, c);
    if (c & 0x80u)                                                    /* 0x000B18 */
        wr8(m, a5 - 0x1E94u, rd8(m, a5 - 0x1E96u));                   /* 0x000B1A */

    int8_t left;
    do {
        if (rd8(m, a5 - 0x1E8Eu) != 0u) {                             /* 0x000B20, 0x000B24 */
            uint8_t shift = rd8(m, a5 - 0x1E8Fu);                     /* 0x000B2C, 0x000B2E */
            r->d[1] = shift;
            /* 0x000B26..0x000B3C: busy-wait loop, D0 counts down to 0 */
            r->d[0] = 0u;
            wr8(m, a5 - 0x7EEFu, 0u);                                 /* 0x000B3E */
        }
        left = (int8_t)rd8(m, a5 - 0x1E8Eu);
        wr8(m, a5 - 0x1E8Eu, (uint8_t)(left - 1));                    /* 0x000B42 */
    } while (left > 1);                                               /* 0x000B46 */
    wr8(m, a5 - 0x1E8Eu, rd8(m, a5 - 0x1E90u));                       /* 0x000B48 */

    r->a[6] = a6;
    r->a[7] = rd32(m, 0x40E166u);                                     /* 0x000B4E */
    r->pc = 0x000B54u;
    return 0;
}
