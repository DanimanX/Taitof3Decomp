/* ROM 0x03D072: set low byte of D5 to 0x80 and run the 0x03D080 effect slot walker, dispatching active slots through the 0x3D0F0 jump table and continuing across multiple active slots. */
#include "gl_auto.h"

static int step_slot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint32_t a3;
    uint32_t d0 = r->d[0], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4], d5 = r->d[5], d7 = r->d[7];

    for (;;) {
        if (r->a[0] > a1) {                     /* 0x03D0B0 cmpa.l a1,a0 ; bls.b $3d0a4 */
            a3 = rd32(m, a4);                   /* 0x03D0B4 movea.l (a4)+,a3 */
            a4 += 4u;
            d5 = set_word(d5, (uint16_t)d5 & 0x00C0u); /* 0x03D0B6 andi.w #$c0,d5 */
            d5 = (d5 & 0xFFFFFF00u) | ((d5 + rd8(m, a3)) & 0xFFu); /* 0x03D0BA add.b (a3)+,d5 */
            a3 += 1u;

            d4 = rd8(m, a3++);                  /* 0x03D0BC..0x03D0BE moveq #$0,d4 ; move.b (a3)+,d4 */
            d4 = set_word(d4, (uint16_t)d4 + rd16(m, a4)); /* 0x03D0C0 add.w (a4)+,d4 */
            a4 += 4u;                           /* +2 from (a4)+, +2 from 0x03D0C2 addq.l #2,a4 */

            d2 = rd32(m, a4);                   /* 0x03D0C4 move.l (a4)+,d2 */
            a4 += 4u;
            d2 += rd32(m, a4);                  /* 0x03D0C6 add.l (a4),d2 */
            wr32(m, a4, d2);                    /* 0x03D0C8 move.l d2,(a4)+ */
            a4 += 4u;
            d2 = (uint32_t)((int32_t)d2 >> 8);  /* 0x03D0CA asr.l #8,d2 */
            d2 = set_word(d2, (uint16_t)d2 + 0x0100u); /* 0x03D0CC addi.w #$100,d2 */
            d3 = (d3 & 0xFFFFFF00u) | rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d2); /* 0x03D0D0 move.b (a2,d2.w),d3 */

            d0 = (d0 & 0xFFFFFF00u) | rd8(m, a3++); /* 0x03D0D4 move.b (a3)+,d0 */
            d0 = set_word(d0, (uint16_t)(int16_t)(int8_t)d0); /* 0x03D0D6 ext.w d0 */
            if (rd8(m, a3) & 0x80u)             /* 0x03D0D8 tst.b (a3) ; bpl.b $3d0e2 */
                wr32(m, a4 - 0x10u, 0u);        /* 0x03D0DC clr.l -$10(a4) */
            else
                wr32(m, a4 - 0x10u, a3);        /* 0x03D0E2 move.l a3,-$10(a4) */

            r->d[0] = d0;
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = d4;
            r->d[5] = d5;
            r->d[7] = d7;
            r->a[3] = a3;
            r->a[4] = a4;
            return 1;
        }

        for (;;) {
            a4 += 0x20u;                        /* 0x03D0A4 lea.l $20(a4),a4 */
            d7 = set_word(d7, (uint16_t)d7 - 1u); /* 0x03D0A8 dbra d7,$3d0a0 */
            if ((uint16_t)d7 == 0xFFFFu) {
                r->a[4] = a4;
                r->d[7] = d7;
                r->a[6] = rd32(m, r->a[7]);     /* 0x03D0AC movea.l (a7)+,a6 */
                r->a[7] += 8u;                  /* 0x03D0AE rts */
                return 0;
            }
            if (rd32(m, a4) != 0u)              /* 0x03D0A0 tst.l (a4) ; bne */
                break;
        }
    }
}

/* 0x03D100 (case -1 of 0x03D080's jump table): advance X/Y positions in A4 slot and continue 0x03D0A0 loop. */
static int case_neg1(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint32_t d7 = r->d[7];

    d0 = rd32(m, a4) + rd32(m, a4 + 4u);        /* 0x03D100..0x03D102 move.l (a4)+,d0 ; add.l (a4),d0 */
    a4 += 4u;
    wr32(m, a4, d0);                            /* 0x03D104 move.l d0,(a4)+ */
    a4 += 4u;

    d0 = rd32(m, a4) + rd32(m, a4 + 4u);        /* 0x03D106..0x03D108 move.l (a4)+,d0 ; add.l (a4),d0 */
    a4 += 4u;
    wr32(m, a4, d0);                            /* 0x03D10A move.l d0,(a4)+ */
    a4 += 4u;

    for (;;) {                                  /* 0x03D10C dbra d7,$3d0a0 */
        d7 = set_word(d7, (uint16_t)d7 - 1u);
        if ((uint16_t)d7 == 0xFFFFu)
            break;
        if (rd32(m, a4) != 0u) {                /* 0x03D0A0 tst.l (a4) ; bne */
            r->a[4] = a4;
            r->d[0] = d0;
            r->d[7] = d7;
            return -1;
        }
        a4 += 0x20u;                            /* 0x03D0A4 lea.l $20(a4),a4 */
    }

    r->a[4] = a4;
    r->d[0] = d0;
    r->d[7] = d7;
    r->a[6] = rd32(m, r->a[7]);                 /* 0x03D110 / 0x03D0AC movea.l (a7)+,a6 */
    r->a[7] += 8u;                              /* +4 for A6 pop, +4 for rts */
    return 0;
}

int Gl_03D072(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->d[5] = (r->d[5] & 0xFFFFFF00u) | 0x80u;  /* 0x03D072 move.b #$80,d5 */
    if (Gl_03D080(m, r) == 0)                   /* 0x03D076 bra.b $3d080 */
        return 0;

    /* 0x03D080 stopped at 0x03D0E6 jmp ([$3d0f0,pc,d0.w*4]): complete A6 save on stack and A6=0x35050. */
    r->a[7] -= 4u;
    r->a[6] = 0x00035050u;                      /* 0x03D090 lea.l $35050.l,a6 */

    for (;;) {
        switch ((int16_t)(uint16_t)r->d[0]) {
        case -1: rc = case_neg1(m, r); break;   /* 0x03D0EC -> 0x03D100 */
        case 0:  rc = Gl_03D114(m, r); break;   /* 0x03D0F0 -> 0x03D114 */
        case 1:  rc = Gl_03D156(m, r); break;   /* 0x03D0F4 -> 0x03D156 */
        case 2:  rc = Gl_03D23E(m, r); break;   /* 0x03D0F8 -> 0x03D23E */
        case 3:  rc = Gl_03D1D0(m, r); break;   /* 0x03D0FC -> 0x03D1D0 */
        default: return -1;
        }
        if (rc == 0)
            return 0;
        if (step_slot(m, r) == 0)
            return 0;
    }
}
