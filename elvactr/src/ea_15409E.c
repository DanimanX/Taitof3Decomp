/* ROM 0x15409E: elevator-entry tick — when the task entity's +0x10 flag word
 * is set, latch its bit 11 into a4+0xCC, tick the a4+0x56 wait counter and, on
 * expiry, re-arm handler 0x150736, stage the ride words into A5-0x60C6.., spawn
 * the car object, play the cue and tail-jump to the 0x3AAC task epilogue. */
#include "ea_auto.h"

int Ea_15409E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint16_t tw;

    /* 0x15409E..0x1540A6: a0 = the task's entity; no +0x10 word -> nothing to do. */
    a0 = rd32(m, a4 + 0x0004u);
    if (rd16(m, a0 + 0x0010u) == 0u)
        goto exit_path;

    /* 0x1540AA..0x1540B8: bit 11 of the entity flags latches the release flag. */
    d0 = set_word(d0, rd16(m, a0 + 0x0010u));
    d0 = set_word(d0, (uint16_t)(d0 & 0x0800u));
    if ((d0 & 0x0800u) != 0u)
        wr16(m, a4 + 0x00CCu, 1u);                     /* 0x1540B4 */

    /* 0x1540BA..0x1540C2: tick the wait counter; still positive -> leave. */
    wr16(m, a4 + 0x0056u, (uint16_t)(rd16(m, a4 + 0x0056u) - 1u));
    if ((int16_t)rd16(m, a4 + 0x0056u) > 0)
        goto exit_path;

    /* 0x1540C6..0x1540E6: re-arm the state handler and stage the ride words. */
    wr32(m, a4 + 0x001Cu, 0x00150736u);
    a0 = a4 + 0x0034u;                                 /* 0x1540CE lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, a0);                         /* 0x1540D2 */
    wr16(m, a4 + 0x0044u, 0u);                         /* 0x1540D6 */
    wr16(m, a5 - 0x60C6u, rd16(m, a4 + 0x0046u));      /* 0x1540DA */
    wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x004Au));      /* 0x1540E0 */
    wr16(m, a5 - 0x60C2u, 0x017Du);                    /* 0x1540E6 */

    /* 0x1540EC: allocate the car object and copy the release flag into it. */
    r->d[0] = d0;
    push_long(m, r, 0x001540F2u);
    if (Ea_00393C(m, r) != 0) return -1;
    d0 = r->d[0];
    if (d0 != 0u) {                                    /* 0x1540F2 tst.l/beq */
        a0 = d0;                                       /* 0x1540F8 movea.l d0,a0 */
        wr16(m, a0 + 0x00CCu, rd16(m, a4 + 0x00CCu));  /* 0x1540FA */
    }

    /* 0x154100..0x15410C: two more state calls, then clear the entity link. */
    r->d[0] = d0;
    push_long(m, r, 0x00154106u);
    (void)Ea_15033C(m, r);
    push_long(m, r, 0x0015410Cu);
    (void)Ea_0A6954(m, r);
    wr32(m, a4 + 0x0004u, 0u);

    /* 0x154114 movem.l d0-d1/a0,-(a7): frame in ascending D0,D1,A0 order. */
    d0 = r->d[0];
    d1 = r->d[1];
    a0 = r->a[0];
    push_long(m, r, a0);
    push_long(m, r, d1);
    push_long(m, r, d0);

    /* 0x154118..0x15411E: range test; non-zero result skips the cue block. */
    push_long(m, r, 0x0015411Eu);
    if (Ea_150B26(m, r) != 0)
        goto restore;                                  /* bne -> 0x15415E/0x154162 */

    /* 0x154122..0x15413E: pick the cue index for the current floor pair. */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));
    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x00154130u);
    (void)Ea_0BDE8C(m, r);                             /* 0x15412A -> cue index in D0 */
    d0 = r->d[0];
    d1 = set_word(r->d[1], 0x001Cu);                   /* 0x154130 move.w #$1c,d1 */
    /* 0x154134..0x15413A: word table at 0x15414E, sign-extended word index *2. */
    tw = rd16(m, 0x0015414Eu + 2u * (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu));
    d0 = set_word(d0, tw);
    d1 = set_word(d1, (uint16_t)(d1 + d0));            /* 0x15413E add.w d0,d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_word(m, r, (uint16_t)d1);                     /* 0x154140 move.w d1,-(a7) */
    push_long(m, r, 0x00154148u);
    (void)Ea_002F3A(m, r);                             /* 0x154142 */
    r->a[7] += 2u;                                     /* 0x154148 lea 2(a7),a7 */

restore:
    /* 0x154162 movem.l (a7)+,d0-d1/a0 */
    d0 = rd32(m, r->a[7] + 0u);
    d1 = rd32(m, r->a[7] + 4u);
    a0 = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

exit_path:
    /* 0x154166..0x15416C: exit hook, then the 0x3AAC task epilogue (jmp, not jsr). */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, 0x0015416Cu);
    if (Ea_14F316(m, r) != 0) return -1;
    (void)Ea_003AAC(m, r);                             /* pops our caller's PC */
    return 0;
}
