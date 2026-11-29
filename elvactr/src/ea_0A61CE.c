/* ROM 0x0A61CE: mission-intro opener. Creates the intro task 0x16FEE8 in
 * task slot 4 through TRAP #1 (handler 0x001420), then queues sound 0 and
 * 0x1DC through 0x002F3A, sleeps 0xB4 frames (TRAP #4) and finally loops on
 * TRAP #5 until task 4 has exited. The capture stops just before the sleep
 * (0x0A61FA), so the translated part is the task create plus the two sounds.
 *
 *   0A61CE  push.l #4 ; pea 0x16FEE8 ; TRAP #1 ; addq.l #8,a7
 *   0A61DE  push.w #0 ; jsr 0x2F3A ; lea 2(a7),a7
 *   0A61EC  push.w #0x1DC ; jsr 0x2F3A ; lea 2(a7),a7
 *   0A61FA  (exit: push.l #0xB4 ; TRAP #4 ...)
 *
 * The TRAP #1 frame is the 68020 8-byte format 0 (SR, return PC, vector word);
 * 0x001420 consumes it and leaves A7 past it, like its rte. */
#include "ea_auto.h"

/* 0x002F3A with the raw byte-stream handler (0x311E) inlined. Both ids this
 * routine sends (0 and 0x1DC) have handler byte 0x03 -> offset 0x19A. The
 * ROM's DBRA loop writes exactly N bytes (N = the first payload byte) and
 * stores the ring index only at DPRAM 0xC00480; Ea_002F3A's accepted generic
 * path writes one byte more and mirrors the index at +0x482, which this
 * capture does not show. Other handlers still go through Ea_002F3A. */
static int s_002F3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint16_t id = rd16(m, sp + 4u);                /* word arg at 4(SP) */
    uint32_t a0, a1;
    uint16_t d1, off, n;

    if (rd8(m, a5 - 0x7EB0u) != 0u)                /* 0x002F3E lock */
        goto drop;
    if ((int16_t)id < 0)                           /* 0x002F48 bmi */
        goto drop;
    if ((int16_t)id > (int16_t)rd16(m, 0x00008334u)) /* 0x002F4A cmp */
        goto drop;

    a1 = 0x00C00000u;                              /* 0x002F54 */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x002F5A */
    a0 = rd32(m, rd32(m, a5 - 0x7EB4u)
                 + (uint32_t)((int32_t)(int16_t)id * 4)); /* 0x002F60 */
    off = rd16(m, 0x00002F84u + (uint32_t)rd8(m, a0) * 2u); /* 0x002F6C */
    a0 += 1u;
    if (off != 0x019Au)
        return Ea_002F3A(m, r);                    /* stack is still intact */

    /* 0x00311E raw byte stream: DBRA count = first payload byte. */
    n = rd8(m, a0);
    a0 += 1u;
    for (;;) {
        n = (uint16_t)(n - 1u);
        if ((int16_t)n == -1)
            break;
        wr8(m, a1 + d1, rd8(m, a0));
        a0 += 1u;
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);
    }
    /* 0x002F78 add.w d1,d1 ; move.w d1,$480(a1) */
    wr16(m, a1 + 0x480u, (uint16_t)(d1 + d1));
    r->a[7] = sp + 4u;                             /* 0x002F82 rts */
    return 0;

drop:
    r->a[7] = sp + 4u;
    return 0;
}

int Ea_0A61CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    /* 0x0A61CE..0x0A61D4: the TRAP #1 arguments (slot 4, entry 0x16FEE8) */
    push_long(m, r, 4u);
    push_long(m, r, 0x0016FEE8u);

    /* 0x0A61DA TRAP #1: build the format-0 frame and run the handler. */
    r->a[7] = sp - 16u;
    wr16(m, sp - 16u, r->sr);                      /* stacked SR */
    wr32(m, sp - 14u, 0x000A61DCu);                /* return PC after the trap */
    wr16(m, sp - 10u, 0x0024u);                    /* vector word (TRAP #1) */
    if (Ea_001420(m, r) < 0)
        return -1;
    r->a[7] += 8u;                                 /* 0x0A61DC addq.l #8,a7 */

    /* 0x0A61DE..0x0A61E8: sound 0 */
    push_word(m, r, 0u);
    push_long(m, r, 0x000A61E8u);
    if (s_002F3A(m, r) < 0)
        return -1;
    r->a[7] += 2u;

    /* 0x0A61EC..0x0A61F6: sound 0x1DC */
    push_word(m, r, 0x01DCu);
    push_long(m, r, 0x000A61F6u);
    if (s_002F3A(m, r) < 0)
        return -1;
    r->a[7] += 2u;

    /* 0x0A61FA: the capture's exit, just before the TRAP #4 sleep. */
    return 0;
}
