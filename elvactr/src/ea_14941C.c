/* ROM 0x14941C: stage script task (slot 7, created by TRAP #1 from
 * 0x0A421A/0x0A58E6). Select the current stage phase's script header through
 * 0x14942E, yield to the kernel for four frames (TRAP #5), then walk that
 * header's 0x10-byte records and spawn one object per record through 0x393C,
 * counting them in A5+0x372A and leaving the walk pointer in A5+0x372C; the
 * task then jumps back to the last TRAP #5 and repeats the walk every frame. */
#include "ea_auto.h"

/* 0x149486: script-record walker. A4 = A5+0x372C (the next record). For each
 * record whose first word (the count value) is not -1 and not above the limit
 * at A5+0x1BAC, stage +2/+4/+6 into A5-0x60C6/-0x60C4/-0x60C2 (x, y, id) and
 * call 0x393C; a non-zero D0 means the object was spawned: bump A5+0x372A and
 * advance 0x10 bytes. Record -1, an over-limit count or a failed spawn ends
 * the walk with the pointer stored back to A5+0x372C. */
static int h_149486(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a4;
    uint16_t w0;

    r->a[7] -= 4u;                                 /* 0x149486 movem.l a4,-(a7) */
    wr32(m, r->a[7], r->a[4]);
    a4 = rd32(m, a5 + 0x372Cu);                    /* 0x14948A movea.l $372c(a5),a4 */
    r->a[4] = a4;
    for (;;) {
        w0 = rd16(m, a4);                          /* 0x14948E move.w (a4),d0 */
        r->d[0] = set_word(r->d[0], w0);
        if (w0 == 0xFFFFu)                         /* 0x149490 cmpi.w #$ffff,d0 */
            break;                                 /* 0x149494 beq.b $1494c2 */
        if (w0 > rd16(m, a5 + 0x1BACu))            /* 0x149496 cmp.w $1bac(a5),d0 */
            break;                                 /* 0x14949A bhi.b $1494c2 */
        wr16(m, a5 - 0x60C6u, rd16(m, a4 + 2u));   /* 0x14949C move.w $2(a4) */
        wr16(m, a5 - 0x60C4u, rd16(m, a4 + 4u));   /* 0x1494A2 move.w $4(a4) */
        wr16(m, a5 - 0x60C2u, rd16(m, a4 + 6u));   /* 0x1494A8 move.w $6(a4) */
        push_long(m, r, 0x1494B4u);                /* 0x1494AE jsr $393c.l */
        if (Ea_00393C(m, r) < 0)
            return -1;
        if (r->d[0] == 0u)                         /* 0x1494B4 tst.l d0 */
            break;                                 /* 0x1494B6 beq.b $1494c2 */
        wr16(m, a5 + 0x372Au,                      /* 0x1494B8 addq.w #$1,$372a(a5) */
             (uint16_t)(rd16(m, a5 + 0x372Au) + 1u));
        a4 += 0x10u;                               /* 0x1494BC lea.l $10(a4),a4 */
        r->a[4] = a4;
    }                                              /* 0x1494C0 bra.b $14948e */
    r->a[4] = a4;
    wr32(m, a5 + 0x372Cu, a4);                     /* 0x1494C2 move.l a4,$372c(a5) */
    r->a[4] = rd32(m, r->a[7]);                    /* 0x1494C6 movem.l (a7)+,a4 */
    r->a[7] += 8u;                                 /* pops the saved A4, then 0x1494CA rts */
    return 0;
}

int Ea_14941C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x149420u);                    /* 0x14941C bsr.w $14942e */
    if (Ea_14942E(m, r) < 0)
        return -1;

    /* 0x149420..0x149426 trap #5 x4: the task yields once per frame and the
     * kernel resumes it at the instruction after each trap, so a later
     * activation enters the walk below directly. */
    push_long(m, r, 0x14942Cu);                    /* 0x149428 bsr.w $149486 */
    if (h_149486(m, r) < 0)
        return -1;
    /* 0x14942C bra.b $149426: back to the last TRAP #5, which yields the task
     * again; the walk above is the per-frame body (it never returns). */
    return 0;
}
