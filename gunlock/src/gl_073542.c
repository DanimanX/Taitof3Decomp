/* ROM 0x073542: step the packed word script at A4+0x7C: A4+0x7A is a "delay"
 * counter; when it expires the next script word is fetched, negative words
 * repeat the byte at A4+0x7B, a positive one stores the following long as the
 * new script pointer and runs the command stream at that long: a command word
 * (11-way jump table at 0x07362A) followed by three parameter words that are
 * written into the per-part records at A4+0xAC..0x19E. A negative command word
 * ends the routine. */
#include "gl_auto.h"

int Gl_073542(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0, a1, tbl;

    wr16(m, a4 + 0x007Au, (uint16_t)(rd16(m, a4 + 0x007Au) - 1u)); /* 0x073542 subq.w #1 */
    if ((int16_t)rd16(m, a4 + 0x007Au) >= 0) {      /* 0x073546 bpl.b $73572 */
        r->a[7] += 4u;                              /* 0x073572 rts */
        return 0;
    }

    a1 = rd32(m, a4 + 0x007Cu);                     /* 0x073548 movea.l $7c(a4),a1 */
    for (;;) {
        uint16_t w = rd16(m, a1);                   /* 0x07354C move.w (a1)+,$7a(a4) */
        a1 += 2u;
        wr16(m, a4 + 0x007Au, w);
        if ((int16_t)w >= 0)                        /* 0x073550 bpl.b $73566 */
            break;
        /* 0x073552 moveq #0,d0 ; 0x073554 move.b $7b(a4),d0 */
        r->d[0] = rd8(m, a4 + 0x007Bu);
        if ((int8_t)(r->d[0] & 0xFFu) < 0) {        /* 0x073558 bmi.b $73572 */
            r->a[1] = a1;
            r->a[7] += 4u;                          /* 0x073572 rts */
            return 0;
        }
        /* 0x07355A move.w d0,-(a7) ; 0x07355C jsr 0xb562a ; 0x073562 addq.l
         * #2,a7 ; 0x073564 bra $7354c -- 0xb562a is not translated yet. */
        return -1;
    }

    a0 = rd32(m, a1);                               /* 0x073566 movea.l (a1)+,a0 */
    a1 += 4u;
    wr32(m, a4 + 0x007Cu, a1);                      /* 0x073568 move.l a1,$7c(a4) */

    /* 0x07356C: command stream */
    for (;;) {
        uint16_t cmd, d1, d2, d3;

        cmd = rd16(m, a0);                          /* 0x07356C move.w (a0)+,d0 */
        a0 += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | cmd;
        if ((int16_t)cmd < 0) {                     /* 0x07356E bpl.b $73574 */
            r->d[0] = 0u;                           /* 0x073570 moveq #0,d0 */
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;                          /* 0x073572 rts */
            return 0;
        }

        d1 = rd16(m, a0);                           /* 0x073574 move.w (a0)+,d1 */
        d2 = rd16(m, a0 + 2u);                      /* 0x073576 move.w (a0)+,d2 */
        d3 = rd16(m, a0 + 4u);                      /* 0x073578 move.w (a0)+,d3 */
        a0 += 6u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;

        tbl = (uint32_t)(int32_t)(int16_t)cmd;      /* 0x07357A jmp ([$7362a,pc,d0.w*4]) */
        switch (tbl) {
        case 0u:                                    /* 0x073580 */
            if ((int16_t)rd16(m, a4 + 0x00B6u) >= 0) /* 0x073582 tst.w $b6(a4) ; bmi */
                wr16(m, a4 + 0x00BCu, d1);          /* 0x073586 move.w d1,$bc(a4) */
            wr16(m, a4 + 0x00ACu, d2);              /* 0x07358A movem.w d2-d3,$ac(a4) */
            wr16(m, a4 + 0x00AEu, d3);
            break;
        case 1u:                                    /* 0x073592 */
            if ((int16_t)rd16(m, a4 + 0x00D6u) < 0) /* 0x073594 tst.w $d6(a4) ; bpl */
                d1 = (uint16_t)(d1 + 7u);           /* 0x073598 addq.w #$7,d1 */
            wr16(m, a4 + 0x00DCu, d1);              /* 0x07359A move.w d1,$dc(a4) */
            wr16(m, a4 + 0x00CCu, d2);              /* 0x07359E movem.w d2-d3,$cc(a4) */
            wr16(m, a4 + 0x00CEu, d3);
            break;
        case 2u:                                    /* 0x0735A6 */
            if ((int16_t)rd16(m, a4 + 0x00F6u) < 0) /* 0x0735A8 tst.w $f6(a4) ; bpl */
                d1 = (uint16_t)(d1 + 7u);           /* 0x0735AC addq.w #$7,d1 */
            wr16(m, a4 + 0x00FCu, d1);              /* 0x0735AE move.w d1,$fc(a4) */
            wr16(m, a4 + 0x00ECu, d2);              /* 0x0735B2 movem.w d2-d3,$ec(a4) */
            wr16(m, a4 + 0x00EEu, d3);
            break;
        case 3u:                                    /* 0x0735BA */
            if ((int16_t)rd16(m, a4 + 0x0116u) >= 0) { /* 0x0735BC tst.w $116(a4) ; bmi */
                wr16(m, a4 + 0x011Cu, d1);          /* 0x0735C0 move.w d1,$11c(a4) */
                wr16(m, a4 + 0x010Cu, d2);          /* 0x0735C4 movem.w d2-d3,$10c(a4) */
                wr16(m, a4 + 0x010Eu, d3);
            }
            break;
        case 4u:                                    /* 0x0735CC */
            if ((int16_t)rd16(m, a4 + 0x0136u) >= 0) { /* 0x0735CE tst.w $136(a4) ; bmi */
                wr16(m, a4 + 0x013Cu, d1);          /* 0x0735D2 move.w d1,$13c(a4) */
                wr16(m, a4 + 0x012Cu, d2);          /* 0x0735D6 movem.w d2-d3,$12c(a4) */
                wr16(m, a4 + 0x012Eu, d3);
            }
            break;
        case 5u:                                    /* 0x0735DE */
            wr16(m, a4 + 0x014Eu, d1);              /* 0x0735DE move.w d1,$14e(a4) */
            wr16(m, a4 + 0x0148u, d2);              /* 0x0735E2 movem.w d2-d3,$148(a4) */
            wr16(m, a4 + 0x014Au, d3);
            break;
        case 6u:                                    /* 0x0735EA */
            wr16(m, a4 + 0x015Eu, d1);              /* 0x0735EA move.w d1,$15e(a4) */
            wr16(m, a4 + 0x0158u, d2);              /* 0x0735EE movem.w d2-d3,$158(a4) */
            wr16(m, a4 + 0x015Au, d3);
            break;
        case 7u:                                    /* 0x0735F8 */
            wr16(m, a4 + 0x016Eu, d1);              /* 0x0735F8 move.w d1,$16e(a4) */
            break;
        case 8u:                                    /* 0x073600 */
            wr16(m, a4 + 0x017Eu, d1);              /* 0x073600 move.w d1,$17e(a4) */
            wr16(m, a4 + 0x0178u, d2);              /* 0x073604 movem.w d2-d3,$178(a4) */
            wr16(m, a4 + 0x017Au, d3);
            break;
        case 9u:                                    /* 0x07360E */
            wr16(m, a4 + 0x018Eu, d1);              /* 0x07360E move.w d1,$18e(a4) */
            wr16(m, a4 + 0x0188u, d2);              /* 0x073612 movem.w d2-d3,$188(a4) */
            wr16(m, a4 + 0x018Au, d3);
            break;
        case 10u:                                   /* 0x07361C */
            wr16(m, a4 + 0x019Eu, d1);              /* 0x07361C move.w d1,$19e(a4) */
            wr16(m, a4 + 0x0198u, d2);              /* 0x073620 movem.w d2-d3,$198(a4) */
            wr16(m, a4 + 0x019Au, d3);
            break;
        default:                                    /* past the 11 table entries */
            break;
        }
    }
}
