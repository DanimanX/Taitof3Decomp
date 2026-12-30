/* ROM 0x001404: round-robin task scheduler; advance slot A5-0x29BA, decrement sleep timers, switch to next ready task (or idle A5-0x2A00) and rte. */
#include "pb_auto.h"

int Pb_001404(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = a5 - 0x29BAu;                     /* 0x001404 lea.l -$29ba(a5), a4 */
    uint16_t d0w, d1w;
    uint32_t a3, d2, d3, sp;
    int i;

    for (;;) {
        d0w = (uint16_t)(rd16(m, a4) + 1u);         /* 0x001408..0x00140A move.w (a4), d0 ; addq.w #$1, d0 */
        if (d0w == 0x0020u) {                       /* 0x00140C..0x001410 cmpi.w #$20, d0 ; beq.w $146e */
            if (rd8(m, a5 - 0x29BBu) != 0u) {       /* 0x00146E..0x001472 tst.b -$29bb(a5) ; bne.b $1486 */
                uint32_t a6 = a5 - 0x2A00u;         /* 0x00148C lea.l -$2a00(a5), a6 */
                wr8(m, a5 - 0x29BCu, 0xFFu);        /* 0x001486 move.b #$ff, -$29bc(a5) */
                wr32(m, a5 - 0x29B4u, a6);          /* 0x001490 move.l a6, -$29b4(a5) */
                sp = rd32(m, a6);                   /* 0x001494 movea.l (a6), a7 */
                for (i = 0; i < 8; i++) {           /* 0x001496 movem.l (a7)+, d0-d7/a0-a6 */
                    r->d[i] = rd32(m, sp + (uint32_t)i * 4u);
                }
                for (i = 0; i < 7; i++) {
                    r->a[i] = rd32(m, sp + 32u + (uint32_t)i * 4u);
                }
                sp += 60u;
                r->sr = rd16(m, sp);                /* 0x00149A rte */
                r->pc = rd32(m, sp + 2u);
                r->a[7] = sp + 8u;
                return 0;
            }
            wr8(m, a5 - 0x29BBu, 0xFFu);            /* 0x001474 move.b #$ff, -$29bb(a5) */
            a4 = a5 - 0x29BAu;                      /* 0x00147E lea.l -$29ba(a5), a4 */
            d0w = 0u;                               /* 0x001482 clr.w d0 */
        }

        wr16(m, a4, d0w);                           /* 0x001414 move.w d0, (a4) */
        d1w = (uint16_t)(d0w << 2);                 /* 0x001416..0x001418 move.w d0, d1 ; asl.w #$2, d1 */
        a3 = a4 + (uint32_t)(int32_t)(int16_t)d1w + 0x0Eu; /* 0x00141A lea.l $e(a4, d1.w), a3 */
        wr32(m, a5 - 0x29B0u, a3);                  /* 0x00141E move.l a3, -$29b0(a5) */
        d2 = rd32(m, a3);                           /* 0x001422 move.l (a3), d2 */
        d3 = rd32(m, a5 - 0x29B8u);                 /* 0x001424 move.l -$29b8(a5), d3 */

        if ((d3 & (1u << (d0w & 31u))) == 0u) {     /* 0x001428..0x00142A btst.l d0, d3 ; beq.b $1404 */
            continue;
        }
        if ((d2 & 0x40000000u) != 0u) {             /* 0x00142C..0x001430 btst #$1e, d2 ; bne.b $1404 */
            continue;
        }
        if ((d2 & 0x80000000u) != 0u) {             /* 0x001432..0x001436 btst #$1f, d2 ; beq.b $144a */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 - 1u); /* 0x001438 subq.w #$1, d2 */
            wr32(m, a3, d2);                        /* 0x00143A move.l d2, (a3) */
            if ((uint16_t)d2 != 0u) {               /* 0x00143C..0x00143E tst.w d2 ; bne.b $1404 */
                continue;
            }
            d2 = (d2 & 0x3FFF0000u) | (d2 & 0x0000FFFFu); /* 0x001440..0x001448 swap ; andi.w #$3fff ; move.w (a3) ; swap */
            wr16(m, a3, (uint16_t)(d2 >> 16));
        }

        a4 = a5 - 0x29FCu;                          /* 0x00144A lea.l -$29fc(a5), a4 */
        a4 += (uint32_t)(int32_t)(int16_t)d1w;      /* 0x00144E lea.l (a4, d1.w), a4 */
        wr32(m, a5 - 0x29B4u, a4);                  /* 0x001452 move.l a4, -$29b4(a5) */
        sp = rd32(m, a4);                           /* 0x001456 movea.l (a4), a7 */
        if ((d2 & 0x20000000u) != 0u) {             /* 0x001458..0x00145C bclr #$1d, d2 ; beq.b $1468 */
            d2 &= ~0x20000000u;
            wr32(m, a3, d2);                        /* 0x00145E move.l d2, (a3) */
            a4 = a5 - 0x296Cu;                      /* 0x001460 lea.l -$296c(a5), a4 */
            wr32(m, sp, rd32(m, a4 + (uint32_t)(int32_t)(int16_t)d1w)); /* 0x001464 move.l (a4, d1.w), (a7) */
        }

        for (i = 0; i < 8; i++) {                   /* 0x001468 movem.l (a7)+, d0-d7/a0-a6 */
            r->d[i] = rd32(m, sp + (uint32_t)i * 4u);
        }
        for (i = 0; i < 7; i++) {
            r->a[i] = rd32(m, sp + 32u + (uint32_t)i * 4u);
        }
        sp += 60u;
        r->sr = rd16(m, sp);                        /* 0x00146C rte */
        r->pc = rd32(m, sp + 2u);
        r->a[7] = sp + 8u;
        return 0;
    }
}
