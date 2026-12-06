/* ROM 0x0B5C9E: task continuation after the 0xA010 yield at 0x0B5C96 (the
 * routine is entered with the pushed yield word on top of the stack): pop it
 * and service the 72 items / HUD / 0x0B2E60 through 0x0AB9D8. Then, while the
 * timer A5+0x6DBA is below 0xD2, look for a nonzero input byte in the two
 * 20-byte player input records at A5-0x7918 (+0x14, i.e. A5-0x7904): a set
 * mask writes 0xFFFF (pending music command) to A5+0x20C8 and runs the music
 * service 0x045B5C, except when A5+0x21C is set and the mode byte A5-0x326B is
 * not 2 (then nothing happens). No input mask at all: A5+0x6DB8 is
 * decremented and, unless that borrows (the word was 0), the task re-yields at
 * 0x0B5C96; a borrowing decrement falls through to the same rts that the
 * timer >= 0xD2 exit uses.
 *
 * 0B5C9E  addq.l #2,a7
 * 0B5CA0  jsr 0x0AB9D8
 * 0B5CA6  cmpi.w #$D2,$6DBA(a5) ; bge 0B5CCA
 * 0B5CAE  move.w #1,d7
 * 0B5CB2  move.w d7,d1 ; mulu.w #$14,d1
 * 0B5CB8  move.b $86E8(a5,d1.w*1),d1        (ext 0x1120: D1.L index x1, word base;
 *                                            d16 0x86E8 sign-extends to -0x7918)
 * 0B5CBE  bne 0B5CCC
 * 0B5CC0  dbra d7,0B5CB8
 * 0B5CC4  subq.w #1,$6DB8(a5) ; bcc 0B5C96
 * 0B5CCA  rts
 * 0B5CCC  tst.b $21C(a5) ; beq 0B5CDA
 * 0B5CD2  cmpi.b #2,-$326B(a5) ; bne 0B5CE6
 * 0B5CDA  move.w #$FFFF,$20C8(a5) ; jsr 0x045B5C
 * 0B5CE6  rts
 *
 * D7 and D1 are the only data registers the body itself touches; the final D0,
 * A0 and A1 are whatever 0x0AB9D8 / 0x045B5C leave. Entry SP points at the
 * yield word; the capture is an explicit-exit one (F3_EXITPC) posted at the
 * 0x0B5CCA / 0x0B5CE6 rts PCs, so A7 ends at entry SP + 2 - the rts pushes
 * are NOT added (that was the 4-byte SP error).
 *
 * Capture (the entry pops a word, so a `ret`-matched capture can never close):
 * F3_INJECT=0B5C9E F3_INJECT_AT=01B6E0 F3_EXIT=0B5CCA,0B5CE6 F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1 F3_POKE32=40EDB8=00000000, state P_play2500:
 * 8/8 pairs, record-found (exit 0B5CE6) and counter-borrow (exit 0B5CCA) alike. */
#include "bb_auto.h"

int Bb_0B5C9E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7, t;
    uint8_t b;

    r->a[7] += 2u;                             /* 0x0B5C9E addq.l #2,a7: drop the yield word */
    push_long(m, r, 0x000B5CA6u);              /* 0x0B5CA0 jsr 0x0AB9D8 */
    if (Bb_0AB9D8(m, r) < 0)
        return -1;
    if ((int16_t)rd16(m, a5 + 0x6DBAu) < 0x00D2) { /* 0x0B5CA6-0x0B5CAC cmpi.w #$d2 ; bge */
        d7 = 1u;                               /* 0x0B5CAE move.w #$1,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d7; /* 0x0B5CB2 move.w d7,d1 */
        r->d[1] = (uint32_t)(uint16_t)((r->d[1] & 0xFFFFu) * 0x14u); /* 0x0B5CB4 mulu.w #$14,d1 */
        for (;;) {
            /* 0x0B5CB8 move.b (d16 0x86E8 = -0x7918, A5, D1.w sign-extended),D1:
             * the 20-byte input record of player D7 (the dbra loops back here,
             * so D1 is not recomputed on the second pass) */
            b = rd8(m, a5 - 0x7918u + (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu));
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | b;
            if (b != 0u)                       /* 0x0B5CBE bne 0x0B5CCC */
                goto input;
            d7 = (uint16_t)(d7 - 1u);          /* 0x0B5CC0 dbra d7,0x0B5CB8 */
            r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
            if (d7 == 0xFFFFu)
                break;
        }
        t = rd16(m, a5 + 0x6DB8u);             /* 0x0B5CC4 subq.w #1,$6DB8(a5) */
        wr16(m, a5 + 0x6DB8u, (uint16_t)(t - 1u));
        if (t != 0u) {
            /* 0x0B5CC8 bcc 0x0B5C96: push 1 and suspend this task on 0xA010
             * again; the yield target is outside the routine, so the path is
             * not modelled */
            /* 0x0B5C96 (no capture reaches it yet, not counted) */
            return -1;
        }
    }
    /* 0x0B5CCA rts: the capture exits at this PC, so SP does not advance */
    return 0;

input:
    if (rd8(m, a5 + 0x21Cu) != 0u) {           /* 0x0B5CCC tst.b $21C(a5) ; beq 0x0B5CDA */
        if (rd8(m, a5 - 0x326Bu) != 2u) {      /* 0x0B5CD2-0x0B5CD8 cmpi.b #2 ; bne 0x0B5CE6 */
            /* 0x0B5CE6 rts: capture exit PC, SP unchanged */
            return 0;
        }
    }
    wr16(m, a5 + 0x20C8u, 0xFFFFu);            /* 0x0B5CDA move.w #$FFFF,$20C8(a5) */
    push_long(m, r, 0x000B5CE6u);              /* 0x0B5CE0 jsr 0x045B5C */
    if (Bb_045B5C(m, r) < 0)
        return -1;
    /* 0x0B5CE6 rts: capture exit PC, SP unchanged */
    return 0;
}
