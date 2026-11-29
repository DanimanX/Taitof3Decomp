/* ROM 0x132C48: tick the scripted "interpolated move" block at A5+0x3612:
 * play the pending request (A5+0x3614) once when a period exists, then run the
 * active request with its current value, step that value by the delta at
 * A5+0x361E while the counter at A5+0x3616 counts down, and on underflow play
 * the finishing pair and clear the whole block.
 *
 * A5+0x3612 active id (word)      A5+0x3614 pending id (word)
 * A5+0x3616 frames left (word)    A5+0x3618 period (word)
 * A5+0x361A current value (long)  A5+0x361E step delta (long)
 *
 * d0-d7/a0-a4 are saved and restored; A5 is only read. */
#include "ea_auto.h"

int Ea_132C48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t v;

    /* 0x132C48 movem.l d0-d7/a0-a4,-(a7) */
    r->a[7] = sp - 52u;
    sp = r->a[7];
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->d[2]);
    wr32(m, sp + 12u, r->d[3]);
    wr32(m, sp + 16u, r->d[4]);
    wr32(m, sp + 20u, r->d[5]);
    wr32(m, sp + 24u, r->d[6]);
    wr32(m, sp + 28u, r->d[7]);
    wr32(m, sp + 32u, r->a[0]);
    wr32(m, sp + 36u, r->a[1]);
    wr32(m, sp + 40u, r->a[2]);
    wr32(m, sp + 44u, r->a[3]);
    wr32(m, sp + 48u, r->a[4]);

    /* 0x132C4C move.w A5+0x3614,d0 ; beq.w 0x132C6C */
    v = rd16(m, a5 + 0x3614u);
    r->d[0] = set_word(r->d[0], v);
    if (v != 0u) {
        /* 0x132C54 tst.w A5+0x3618 ; beq.w 0x132C6C */
        if (rd16(m, a5 + 0x3618u) != 0u) {
            /* 0x132C5C move.w d0,-(a7) ; jsr $2F3A ; addq.l #2,a7 */
            push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu));
            push_long(m, r, 0x132C64u);
            Ea_002F3A(m, r);
            r->a[7] += 2u;
            a5 = r->a[5];

            /* 0x132C66 move.w #0,A5+0x3614 */
            wr16(m, a5 + 0x3614u, 0u);
        }
    }

    /* 0x132C6C move.w A5+0x3612,d0 ; beq.w 0x132CF2 */
    v = rd16(m, a5 + 0x3612u);
    r->d[0] = set_word(r->d[0], v);
    if (v != 0u) {
        uint16_t w;
        uint32_t sp0;

        /* 0x132C74 move.w A5+0x361A,d1 ; move.w d1,-(a7) ; move.w d0,-(a7) ;
         * 0x132C7C jsr $342E ; addq.l #4,a7 */
        r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x361Au));
        push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu));
        push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu));
        push_long(m, r, 0x132C82u);
        Ea_00342E(m, r);
        r->a[7] += 4u;
        a5 = r->a[5];

        /* 0x132C84 subq.w #1,A5+0x3616 ; bmi.w 0x132CA6 ; beq.w 0x132C9C */
        w = (uint16_t)(rd16(m, a5 + 0x3616u) - 1u);
        wr16(m, a5 + 0x3616u, w);
        if ((int16_t)w < 0) {
            /* 0x132CA6 cmpi.w #$10,A5+0x3618 ; bhi.w 0x132CDE */
            if (rd16(m, a5 + 0x3618u) <= 0x10u) {
                /* 0x132CB0 move.w A5+0x3612,d0 ; move.w d0,-(a7) ;
                 * 0x132CB6 jsr $3136 ; addq.l #2,a7 */
                r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3612u));
                push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu));
                push_long(m, r, 0x132CBCu);
                Ea_003136(m, r);
                r->a[7] += 2u;
                a5 = r->a[5];

                /* 0x132CBE move.w A5+0x3612,d0 ; move.w d0,-(a7) ;
                 * 0x132CC4 jsr $380C ; addq.w #2,a7  -> A0 = block, D0 = value.
                 * A7 is set from the SP before the push: word arg (2) + ret (4)
                 * + the callee's A7 left 4 short of the ROM (Ea_00380C ends one
                 * rts early; its own capture never compared SP) + addq.w #2. */
                r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3612u));
                sp0 = r->a[7];
                push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu));
                push_long(m, r, 0x132CCAu);
                Ea_00380C(m, r);
                r->a[7] = sp0;
                a5 = r->a[5];

                /* 0x132CCC clr.l d1 ; move.b 1(A0),d1 ; move.w d1,-(a7) ;
                 * 0x132CD4 move.w d0,-(a7) ; jsr $342E ; addq.l #4,a7 */
                r->d[1] = (uint32_t)rd8(m, r->a[0] + 1u);
                push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu));
                push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu));
                push_long(m, r, 0x132CDCu);
                Ea_00342E(m, r);
                r->a[7] += 4u;
                a5 = r->a[5];
            }

            /* 0x132CDE..0x132CEE clear the block */
            wr16(m, a5 + 0x3612u, 0u);
            wr16(m, a5 + 0x3616u, 0u);
            wr16(m, a5 + 0x3618u, 0u);
            wr32(m, a5 + 0x361Au, 0u);
            wr32(m, a5 + 0x361Eu, 0u);
        } else if (w == 0u) {
            /* 0x132C9C move.w A5+0x3618,A5+0x361A */
            wr16(m, a5 + 0x361Au, rd16(m, a5 + 0x3618u));
        } else {
            /* 0x132C90 move.l A5+0x361E,d0 ; add.l d0,A5+0x361A */
            uint32_t delta = rd32(m, a5 + 0x361Eu);
            r->d[0] = delta;
            wr32(m, a5 + 0x361Au, rd32(m, a5 + 0x361Au) + delta);
        }
    }

    /* 0x132CF2 movem.l (a7)+,d0-d7/a0-a4 */
    sp = r->a[7];
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);
    r->d[6] = rd32(m, sp + 24u);
    r->d[7] = rd32(m, sp + 28u);
    r->a[0] = rd32(m, sp + 32u);
    r->a[1] = rd32(m, sp + 36u);
    r->a[2] = rd32(m, sp + 40u);
    r->a[3] = rd32(m, sp + 44u);
    r->a[4] = rd32(m, sp + 48u);
    r->a[7] = sp + 56u;                            /* movem pop + rts pop */
    return 0;
}
