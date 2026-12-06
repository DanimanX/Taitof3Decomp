/* ROM 0x0B6640: task continuation after the 0xA010 yield at 0x0B6638 (the
 * routine is entered with the pushed yield word on top of the stack): pop it
 * and service the 72 items / HUD / 0x0B2E60 through 0x0AB9D8. Then, only while
 * the mode byte A5-0x326B is 2 and the timer A5+0x6DBA is below 0x23A, look
 * for a nonzero input byte in the two 20-byte player input records at
 * A5-0x7918 (+0x14, i.e. A5-0x7904): a set mask writes 0xFFFF (pending music
 * command) to A5+0x20C8 and runs the music service 0x045B5C, except when
 * A5+0x21C is set and the mode byte is not 2 (then nothing happens). No input
 * mask at all: A5+0x6DBA is decremented and, unless that borrows (the word was
 * 0), the task re-yields at 0x0B6638; a borrowing decrement falls through to
 * the rts.
 *
 * 0B6640  addq.l #2,a7
 * 0B6642  jsr 0x0AB9D8
 * 0B6648  cmpi.b #2,-$326B(a5) ; bne 0B666E
 * 0B6650  cmpi.w #$23A,$6DBA(a5) ; bge 0B666E
 * 0B6658  move.w #1,d7
 * 0B665C  move.w d7,d1 ; mulu.w #$14,d1
 * 0B6662  move.b $86E8(a5,d1.w*1),d1        (ext 0x1120: D1.L index x1, word base;
 *                                            d16 0x86E8 sign-extends to -0x7918)
 * 0B6668  bne 0B6676
 * 0B666A  dbra d7,0B6662
 * 0B666E  subq.w #1,$6DBA(a5) ; bcc 0B6638
 * 0B6674  rts
 * 0B6676  tst.b $21C(a5) ; beq 0B6684
 * 0B667C  cmpi.b #2,-$326B(a5) ; bne 0B6690
 * 0B6684  move.w #$FFFF,$20C8(a5) ; jsr 0x045B5C
 * 0B6690  rts
 *
 * D7 and D1 are the only data registers the body itself touches; the final D0,
 * A0 and A1 are whatever 0x0AB9D8 / 0x045B5C leave. Entry SP points at the
 * yield word, so A7 ends at entry SP + 2.
 *
 * Fixed (full-register check): the capture is F3_EXITPC, so its post state is
 * taken AT the rts 0x0B6674 / 0x0B6690 and the return-address pop is not part
 * of the pair (A7 = entry SP + 2, not + 6).
 *
 * Capture (the entry pops a word, so a `ret`-matched capture can never close):
 * F3_INJECT=0B6640 F3_INJECT_AT=01B6E0 F3_EXIT=0B6674,0B6690 F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1 F3_POKE32=40EDBA=00000000, state P_play2500:
 * 8/8 pairs, record-found (exit 0B6690) and counter-borrow (exit 0B6674) alike. */
#include "bb_auto.h"

int Bb_0B6640(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7, t;
    uint8_t b;

    r->a[7] += 2u;                             /* 0x0B6640 addq.l #2,a7: drop the yield word */
    push_long(m, r, 0x000B6648u);              /* 0x0B6642 jsr 0x0AB9D8 */
    if (Bb_0AB9D8(m, r) < 0)
        return -1;
    if (rd8(m, a5 - 0x326Bu) != 2u)            /* 0x0B6648-0x0B664E cmpi.b #2 ; bne */
        goto counter;
    if ((int16_t)rd16(m, a5 + 0x6DBAu) >= 0x023A) /* 0x0B6650-0x0B6656 cmpi.w #$23a ; bge */
        goto counter;                             /* this branch: no capture reaches it, a */
                                                  /* counter >= 0x23A always re-yields */
    d7 = 1u;                                   /* 0x0B6658 move.w #$1,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d7;    /* 0x0B665C move.w d7,d1 */
    r->d[1] = (uint32_t)(uint16_t)((r->d[1] & 0xFFFFu) * 0x14u); /* 0x0B665E mulu.w #$14,d1 */
    for (;;) {
        /* 0x0B6662 move.b (d16 0x86E8 = -0x7918, A5, D1.w sign-extended),D1:
         * the 20-byte input record of player D7 (the dbra loops back here, so
         * D1 is not recomputed on the second pass) */
        b = rd8(m, a5 - 0x7918u + (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu));
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | b;
        if (b != 0u)                           /* 0x0B6668 bne 0x0B6676 */
            goto input;
        d7 = (uint16_t)(d7 - 1u);              /* 0x0B666A dbra d7,0x0B6662 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        if (d7 == 0xFFFFu)
            break;
    }
counter:
    t = rd16(m, a5 + 0x6DBAu);                 /* 0x0B666E subq.w #1,$6DBA(a5) */
    wr16(m, a5 + 0x6DBAu, (uint16_t)(t - 1u));
    if (t != 0u) {
        /* 0x0B6672 bcc 0x0B6638: push 1 and suspend this task on 0xA010 again;
         * the yield target is outside the routine, so the path is not modelled */
        /* 0x0B6638 (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x0B6674 rts: the capture's post state is taken at the rts itself, so the
     * return-address pop is not part of the pair. */
    return 0;

input:
    if (rd8(m, a5 + 0x21Cu) != 0u) {           /* 0x0B6676 tst.b $21C(a5) ; beq 0x0B6684 */
        if (rd8(m, a5 - 0x326Bu) != 2u) {      /* 0x0B667C-0x0B6682 cmpi.b #2 ; bne 0x0B6690 */
            /* 0x0B6690 (no capture reaches this branch yet, not counted): the
             * mode byte can only flip under an interrupt, which they mask */
            return 0;
        }
    }
    wr16(m, a5 + 0x20C8u, 0xFFFFu);            /* 0x0B6684 move.w #$FFFF,$20C8(a5) */
    push_long(m, r, 0x000B6690u);              /* 0x0B668A jsr 0x045B5C */
    if (Bb_045B5C(m, r) < 0)
        return -1;
    /* 0x0B6690 rts: the capture's post state is taken at the rts itself, so the
     * return-address pop is not part of the pair. */
    return 0;
}
