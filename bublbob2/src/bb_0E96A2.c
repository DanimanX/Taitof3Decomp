/* ROM 0x0E96A2: clear task records and deactivate a noncurrent task.
 * Matching heap blocks go through the Line-A deallocator at 0x0E9518. */
#include "bb_auto.h"

/* ROM 0x0ED8B6: clear matching entries in the 64-slot table. */
static void clear_task_records(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[0]);                                 /* 0x0ED8B6: MOVEM.L D7/A0 */
    push_long(m, r, r->d[7]);
    uint32_t slot = r->a[5] - 0x7D5Cu;                        /* 0x0ED8BA */
    for (unsigned i = 0; i < 64u; ++i, slot += 0x10u) {       /* 0x0ED8BE, 0x0ED8CC-0x0ED8D0 */
        if (rd8(m, slot + 1u) == (uint8_t)r->d[0]) {          /* 0x0ED8C0-0x0ED8C4 */
            wr8(m, slot, 0u);                                /* 0x0ED8C6 */
            wr8(m, slot + 1u, 0u);                           /* 0x0ED8C8 */
        }
    }
    r->a[7] += 12u;                                          /* 0x0ED8D4-0x0ED8D8: restore D7/A0, RTS */
}

/* ROM 0x0ED7B6: clear entries owned by other tasks in the eight-slot table. */
static void clear_other_records(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[0]);                                 /* 0x0ED7B6: MOVEM.L D7/A0 */
    push_long(m, r, r->d[7]);
    uint32_t slot = r->a[5] - 0x795Cu;                        /* 0x0ED7BA */
    for (unsigned i = 0; i < 8u; ++i, slot += 8u) {           /* 0x0ED7BE, 0x0ED7CC-0x0ED7CE */
        if (rd8(m, slot + 1u) != (uint8_t)r->d[0]) {          /* 0x0ED7C0-0x0ED7C4 */
            wr8(m, slot, 0u);                                /* 0x0ED7C6 */
            wr8(m, slot + 1u, 0u);                           /* 0x0ED7C8 */
        }
    }
    r->a[7] += 12u;                                          /* 0x0ED7D2-0x0ED7D6: restore D7/A0, RTS */
}

/* 0x0E94FC: scan the heap list. A matching entry invokes Line-A. */
static int check_heap(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00410000u;                                    /* 0x0E94FC */
    for (;;) {
        if (rd16(m, r->a[0] + 0x0Cu) == (uint16_t)r->d[0])  /* 0x0E9502-0x0E9506 */
            return -1;                                       /* 0x0E9514-0x0E951E */
        r->d[1] = rd32(m, r->a[0] + 8u);                      /* 0x0E9508 */
        if (!r->d[1])                                         /* 0x0E950C */
            break;
        r->a[0] = r->d[1];                                    /* 0x0E950E-0x0E9510 */
    }
    r->a[7] += 4u;                                            /* 0x0E9512 */
    return 0;
}

int Bb_0E96A2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t task = rd16(m, r->a[6] + 0x0Cu);                 /* 0x0E96A2 */
    r->d[0] = set_word(r->d[0], task);
    r->sr = (r->sr & 0xFFF0u) | (task == 0u ? 4u : (task & 0x8000u ? 8u : 0u));

    uint16_t current = rd16(m, r->a[5] - 0x7EDEu);
    if (task == current)
        r->sr = (r->sr & 0xFFF0u) | 4u;                      /* 0x0E96A8: equal */

    if (task && task != current) {                           /* 0x0E96A6-0x0E96AC */
        push_long(m, r, 0x0E96B4u);                           /* 0x0E96AE */
        clear_task_records(m, r);
        push_long(m, r, 0x0E96BAu);                           /* 0x0E96B4 */
        clear_other_records(m, r);
        push_long(m, r, 0x0E96C0u);                           /* 0x0E96BA */
        if (check_heap(m, r) < 0)
            return -1;
        uint16_t offset = (uint16_t)(task << 4);               /* 0x0E96C0 */
        r->d[0] = set_word(r->d[0], offset);
        r->sr &= 0xFFE0u;
        if (task & 0x1000u)
            r->sr |= 0x11u;
        if (offset & 0x8000u)
            r->sr |= 8u;
        r->a[0] = r->a[5] - 0x7FE4u;                          /* 0x0E96C2 */
        uint32_t slot = r->a[0] + (int16_t)offset;
        uint8_t flags = rd8(m, slot);
        r->sr |= (flags & 0x80u) ? 0u : 4u;                  /* 0x0E96C6 */
        wr8(m, slot, flags & 0x7Fu);
    }

    r->pc = rd32(m, r->a[7]);                                 /* 0x0E96CC */
    r->a[7] += 4u;
    return 0;
}
