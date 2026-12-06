/* ROM 0x0C00A2: one frame of the elevator-door/step object at A4. Arms the
 * A4+0xA8/0xAA copy of the mode and cell pointer, bumps the per-frame counter
 * A4+0x834 and counts A4+0x84 down; while it is still positive the frame ends
 * there. Otherwise it advances the A4+0x82 record index inside the cell list
 * *(*(A4+0x72)), flips A4+0x6A when the previous frame flagged 0x7C, switches
 * A4+0x72/0x76 to the newly selected record, re-resolves the cell at
 * A4+0xB2 into A4+0x9C, seeds the frame timer from the cell's +4 word and
 * refreshes the corner pairs (0x0BFA96), the eased target box (0x0C019E) and
 * the collision box (0x0C04A2). The saved CCR decides whether the closing
 * block re-anchors A4+0xAA/0xBA/0xBE/0x83E from the side-4 corner. */
#include "ea_auto.h"

static uint32_t swap32(uint32_t v)
{
    return (v << 16) | (v >> 16);
}

int Ea_0C00A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], sp0 = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5];
    uint32_t a0 = r->a[0];
    uint32_t cell;
    uint16_t ccr;

    wr16(m, a4 + 0x07Eu, 0u);                            /* 0x0C00A2 clr.w $7e(a4) */
    wr16(m, a4 + 0x080u, 0u);                            /* 0x0C00A6 clr.w $80(a4) */
    wr16(m, a4 + 0x0A8u, rd16(m, a4 + 0x06Au));          /* 0x0C00AA */
    cell = rd32(m, a4 + 0x09Cu);
    wr32(m, a4 + 0x0AAu, cell);                          /* 0x0C00B0 */
    /* CCR left by that move.l: X kept, N/Z from the long, V=C=0 */
    ccr = (uint16_t)((r->sr & 0x10u) | ((cell & 0x80000000u) ? 0x08u : 0u) |
                     (cell == 0u ? 0x04u : 0u));

    push_word(m, r, ccr);                                /* 0x0C00B6 move.w ccr,-(a7) */

    wr16(m, a4 + 0x834u, (uint16_t)(rd16(m, a4 + 0x834u) + 1u)); /* 0x0C00B8 */
    {
        uint16_t t = (uint16_t)(rd16(m, a4 + 0x084u) - 1u); /* 0x0C00BC subq.w */

        wr16(m, a4 + 0x084u, t);
        if ((int16_t)t <= 0) {                           /* 0x0C00C0 bgt.w $c0154 */
            wr16(m, a4 + 0x080u, 0xFFFFu);               /* 0x0C00C4 */
            wr16(m, a4 + 0x082u, (uint16_t)(rd16(m, a4 + 0x082u) + 1u)); /* 0x0C00CA */
            d0 = set_word(d0, rd16(m, a4 + 0x082u));     /* 0x0C00CE */
            d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 16); /* 0x0C00D2 muls.w #$10 */
            a0 = rd32(m, rd32(m, a4 + 0x072u));          /* 0x0C00D6 memory indirect */
            /* 0x0C00DC tst.w (a0,d0.w) ; 0x0C00E0 bpl.b $c011a */
            if ((int16_t)rd16(m, a0 + (uint32_t)(int16_t)(uint16_t)d0) < 0) {
                if (rd16(m, a4 + 0x07Cu) != 0u)          /* 0x0C00E2 */
                    wr16(m, a4 + 0x06Au,                   /* 0x0C00E8 eori.w #1 */
                         (uint16_t)(rd16(m, a4 + 0x06Au) ^ 1u));
                wr16(m, a4 + 0x07Cu, 0u);                /* 0x0C00EE */
                d0 = 0u;                                 /* 0x0C00F2 moveq #$0 */
                a0 = rd32(m, a4 + 0x076u);               /* 0x0C00F4 */
                wr32(m, a4 + 0x072u, a0);                /* 0x0C00F8 */
                wr32(m, a4 + 0x076u, rd32(m, a0 + 8u));  /* 0x0C00FC */
                wr16(m, a4 + 0x082u, 0u);                /* 0x0C0102 */
                a0 = rd32(m, rd32(m, a4 + 0x072u));      /* 0x0C0106 */
                wr16(m, a4 + 0x07Eu, 0xFFFFu);           /* 0x0C010C */
                wr16(m, a4 + 0x834u, 0u);                /* 0x0C0112 */
                wr16(m, a4 + 0x07Au, 0u);                /* 0x0C0116 */
            }
            a0 += (uint32_t)(int16_t)(uint16_t)d0;       /* 0x0C011A adda.w d0,a0 */
            wr32(m, a4 + 0x0AEu, a0);                    /* 0x0C011C */
            d1 = set_word(d1, rd16(m, a4 + 0x0B2u));     /* 0x0C0120 */
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 2)); /* 0x0C0124 lsl.w #2 */
            a0 = rd32(m, a0 + (uint32_t)(int16_t)(uint16_t)d1); /* 0x0C0126 */
            wr32(m, a4 + 0x09Cu, a0);                    /* 0x0C012A */
            /* 0x0C012E bftst $20(a0){10:1} ; sne.b d0 ; andi.w #$1,d0 -
             * bit offset 10 from the MSB of the byte at A0+0x20: byte 1,
             * third bit -> mask 0x20 */
            d0 = set_word(d0, (rd8(m, a0 + 0x21u) & 0x20u) != 0u ? 1u : 0u);
            wr16(m, a4 + 0x07Cu,                          /* 0x0C013A or.w d0,$7c(a4) */
                 (uint16_t)(rd16(m, a4 + 0x07Cu) | (uint16_t)d0));
            wr16(m, a4 + 0x084u, rd16(m, a0 + 4u));      /* 0x0C013E */
            push_long(m, r, a0);                         /* 0x0C0144 move.l a0,-(a7) */
            /* the callees work on the live register file */
            r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
            r->d[3] = d3; r->d[4] = d4; r->d[5] = d5;
            r->a[0] = a0;
            push_long(m, r, 0x0C014Au);
            Ea_0BFA96(m, r);                             /* 0x0C0146 bsr $bfa96 */
            push_long(m, r, 0x0C014Eu);
            Ea_0C019E(m, r);                             /* 0x0C014A bsr $c019e */
            push_long(m, r, 0x0C0152u);
            Ea_0C04A2(m, r);                             /* 0x0C014E bsr $c04a2 */
            d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
            d3 = r->d[3]; d4 = r->d[4]; d5 = r->d[5];
            a0 = rd32(m, r->a[7]);                       /* 0x0C0152 movea.l (a7)+,a0 */
            r->a[7] += 4u;
        }
    }

    r->a[7] += 2u;                                       /* 0x0C0154 move.w (a7)+,ccr */
    if ((ccr & 0x04u) != 0u) {                           /* 0x0C0156 bne.b $c0194 */
        wr32(m, a4 + 0x0AAu, a0);                        /* 0x0C0158 */
        d0 = 4u;                                         /* 0x0C015C moveq #$4,d0 */
        push_word(m, r, rd16(m, a4 + 0x06Au));           /* 0x0C015E */
        push_word(m, r, 4u);                             /* 0x0C0162 */
        push_long(m, r, rd32(m, a4 + 0x09Cu));           /* 0x0C0166 */
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
        r->d[3] = d3; r->d[4] = d4; r->d[5] = d5;
        r->a[0] = a0;
        push_long(m, r, 0x0C0170u);
        Ea_0BFA46(m, r);                                 /* 0x0C016A jsr $bfa46 */
        d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
        d3 = r->d[3]; d4 = r->d[4]; d5 = r->d[5];
        a0 = r->a[0];
        d0 = set_word(d0, rd16(m, r->a[7]));             /* 0x0C0170 move.w (a7)+,d0 */
        d1 = set_word(d1, rd16(m, r->a[7] + 2u));        /* 0x0C0172 move.w (a7)+,d1 */
        r->a[7] += 8u;                                   /* 0x0C0174 addq.w #4,a7 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0A0u))); /* 0x0C0176 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0A4u))); /* 0x0C017A */
        wr16(m, a4 + 0x0BAu, (uint16_t)d0);              /* 0x0C017E */
        wr16(m, a4 + 0x0BEu, (uint16_t)d1);              /* 0x0C0182 */
        d1 = set_word(d1, (uint16_t)d0);                 /* 0x0C0186 move.w d0,d1 */
        d0 = swap32(d0);                                 /* 0x0C0188 swap d0 */
        d0 = set_word(d0, (uint16_t)d1);                 /* 0x0C018A move.w d1,d0 */
        wr32(m, a4 + 0x83Eu, d0);                        /* 0x0C018C */
        wr32(m, a4 + 0x83Eu, d0);                        /* 0x0C0190 */
    }

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->d[3] = d3; r->d[4] = d4; r->d[5] = d5;
    r->a[0] = a0;
    r->a[7] = sp0 + 4u;                                  /* 0x0C0194 rts */
    return 0;
}
