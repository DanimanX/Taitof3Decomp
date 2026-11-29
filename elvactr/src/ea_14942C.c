/* ROM 0x14942C: the per-frame yield point of the stage-script task (task slot 7,
 * spawned by TRAP #1 from 0x0A4260 with entry 0x14941C). 0x14942C itself is
 * only `bra.b $149426`, and 0x149426 is `trap #5`: the task is descheduled
 * there and the kernel resumes it at 0x149428, which calls the script-record
 * walker 0x149486 and then falls back into 0x14942C:
 *
 *   14941C  bsr.w  $14942e          pick the phase script (0x14942E)
 *   149420  trap #5 x4              (yield; resumes at 149422/24/26/28)
 *   149428  bsr.w  $149486          <- body: walk the script, spawn objects
 *   14942C  bra.b  $149426          <- this entry: yield for one frame
 *   149426  trap   #5               (resume PC = 0x149428, the body above)
 *
 * The translation below follows the 0x0A3D38 convention for task bodies: the
 * captured window is the body this address loops over, 0x149428 -> 0x14942C
 * (bsr 0x149486 and its rts back here). The trap itself is the window
 * boundary; the code resumes at 0x149428 on the next frame. */
#include "ea_auto.h"

/* 0x149486: script-record walker. A4 = long(A5+0x372C), the next record. For
 * each record whose first word is not -1 and not above the limit word at
 * A5+0x1BAC, stage +2/+4/+6 into A5-0x60C6 (x), A5-0x60C4 (y) and
 * A5-0x60C2 (object type) and spawn one object through 0x393C; a non-zero D0
 * counts the spawn in A5+0x372A and advances the record pointer by 0x10.
 * Record -1, an over-limit count or a failed spawn (pool/anim list dry) ends
 * the walk and stores the pointer back to A5+0x372C.
 *
 *   149486  movem.l a4,-(a7)
 *   14948A  movea.l $372c(a5),a4
 *   14948E  move.w (a4),d0 ; cmpi.w #$ffff,d0 ; beq end
 *   149496  cmp.w $1bac(a5),d0 ; bhi end
 *   14949C  move.w $2(a4),-$60c6(a5) ; move.w $4(a4),-$60c4(a5)
 *   1494A8  move.w $6(a4),-$60c2(a5) ; jsr $393c
 *   1494B4  tst.l d0 ; beq end
 *   1494B8  addq.w #$1,$372a(a5) ; lea.l $10(a4),a4 ; bra loop
 *   1494C2  move.l a4,$372c(a5) ; movem.l (a7)+,a4 ; rts
 *
 * A4 itself is restored on exit (the walk pointer only goes to A5+0x372C). */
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
        wr16(m, a5 - 0x60C6u, rd16(m, a4 + 0x02u)); /* 0x14949C x */
        wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x04u)); /* 0x1494A2 y */
        wr16(m, a5 - 0x60C2u, rd16(m, a4 + 0x06u)); /* 0x1494A8 type */
        push_long(m, r, 0x1494B4u);                /* 0x1494AE jsr $393c.l */
        if (Ea_00393C(m, r) < 0)
            return -1;
        if (r->d[0] == 0u)                         /* 0x1494B4 tst.l d0 */
            break;                                 /* 0x1494B6 beq.b $1494c2 */
        wr16(m, a5 + 0x372Au,                      /* 0x1494B8 addq.w #$1,$372a(a5) */
             (uint16_t)(rd16(m, a5 + 0x372Au) + 1u));
        a4 += 0x10u;                               /* 0x1494BC lea.l $10(a4),a4 */
        r->a[4] = a4;
    }
    r->a[4] = a4;
    wr32(m, a5 + 0x372Cu, a4);                     /* 0x1494C2 move.l a4,$372c(a5) */
    r->a[4] = rd32(m, r->a[7]);                    /* 0x1494C6 movem.l (a7)+,a4 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x1494CA rts */
    return 0;
}

int Ea_14942C(const f3mem_t *m, f3regs_t *r)
{
    /* 0x14942C bra.b $149426 -> 0x149426 trap #5: the loop tail yields a frame
     * and the kernel resumes the task at 0x149428, the body below. */
    push_long(m, r, 0x14942Cu);                    /* 0x149428 bsr.w $149486 */
    if (h_149486(m, r) < 0)
        return -1;

    /* 0x14942C bra.b $149426: back at the yield, which is where the captured
     * window ends (the trap suspends the task until the next frame). */
    return 0;
}
