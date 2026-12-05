/* ROM 0x0E9032: run the boot service table at 0x0E904E: clear the 0x4A0000
 * output byte, then for every long entry of the table (0 terminates it) call
 * the service through `jsr (a0)` and go on with the next entry.
 *
 *   0E9032 41FA 001A   lea.l ($1a,pc),a0      (= 0x0E904E)
 *   0E9036 13FC 0000 004A0000  move.b #$0,$4a0000.l
 *   0E903E 2018        move.l (a0)+,d0
 *   0E9040 6602        bne.b $e9044
 *   0E9042 4E75        rts
 *   0E9044 2F08        move.l a0,-(a7)
 *   0E9046 2040        movea.l d0,a0
 *   0E9048 4E90        jsr (a0)
 *   0E904A 205F        movea.l (a7)+,a0
 *   0E904C 60E8        bra.b $e9036
 *
 * Table 0x0E904E: 0E9170 0E9198 0E90EE 0E90E6 0E9214 0E90A6 0E90AE 0E91EC
 * 0E921C 0E907E 0E90B6, 0. The services clear Work RAM 0x400000..0x417FFF
 * (0E9170) - including the frame counter - so the capture is taken with
 * F3_NOIRQ=1 and a constant frame variable (F3_FRAMEVAR=000308, the ROM word
 * 0): no interrupt can run inside the call.
 *
 * 0E90EE has no Bb_ entry (it is a static helper of bb_0E9224.c); it is
 * modelled here the same way: four Line-A $A01B fills of 0x8000 words of
 * 0x600000/0x610000/0x620000/0x630000 with the word at 0x0E926E.
 *
 * Capture: F3_INJECT=0E9032 F3_INJECT_AT=01B6E0 F3_NOIRQ=1 F3_FRAMEVAR=000308,
 * state P_play2500 (post at the rts). */
#include "bb_auto.h"

/* 0x0EA2BC Line-A dispatcher frame (as in bb_0E9224.c). */
static void line_a_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    *frame = r->a[7];
    r->a[6] = *frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);               /* 0x0EA2D4 jsr */
}

static void line_a_done(const f3mem_t *m, f3regs_t *r, uint32_t frame)
{
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = frame + 12u;
}

/* ROM 0x0E90EE: four blocks of
 *   pea $e926e(pc) ; pea $6x0000.l ; move.w #$8000,-(a7) ;
 *   move.l #$20000,-(a7) ; move.w #$2,-(a7) ; dc.w $a01b ; nop ; adda.w #$10,a7
 * at 0x0E90EE/0x0E910E/0x0E912E/0x0E914E, then rts at 0x0E916E. */
static int sub_0E90EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t i;

    for (i = 0; i < 4u; i++) {
        uint32_t base = 0x000E90EEu + i * 0x20u;
        uint32_t frame;

        push_long(m, r, 0x000E926Eu);           /* +0x00 pea.l $e926e(pc) */
        push_long(m, r, 0x00600000u + i * 0x10000u); /* +0x04 pea.l $6x0000.l */
        push_word(m, r, 0x8000u);               /* +0x0A move.w #$8000,-(a7) */
        push_long(m, r, 0x00020000u);           /* +0x0E move.l #$20000,-(a7) */
        push_word(m, r, 2u);                    /* +0x14 move.w #$2,-(a7) */
        line_a_frame(m, r, base + 0x1Au, &frame); /* +0x18 dc.w $a01b -> 0x0ED962 */
        if (Bb_0ED962(m, r) < 0)
            return -1;
        line_a_done(m, r, frame);
        r->a[7] += 0x10u;                       /* +0x1C adda.w #$10,a7 */
    }
    r->a[7] += 4u;                              /* 0x0E916E rts */
    return 0;
}

static int service(const f3mem_t *m, f3regs_t *r, uint32_t pc)
{
    switch (pc) {
    case 0x000E9170u: return Bb_0E9170(m, r);
    case 0x000E9198u: return Bb_0E9198(m, r);
    case 0x000E90EEu: return sub_0E90EE(m, r);
    case 0x000E90E6u: return Bb_0E90E6(m, r);
    case 0x000E9214u: return Bb_0E9214(m, r);
    case 0x000E90A6u: return Bb_0E90A6(m, r);
    case 0x000E90AEu: return Bb_0E90AE(m, r);
    case 0x000E91ECu: return Bb_0E91EC(m, r);
    case 0x000E921Cu: return Bb_0E921C(m, r);
    case 0x000E907Eu: return Bb_0E907E(m, r);
    case 0x000E90B6u: return Bb_0E90B6(m, r);
    default:          return -1;           /* the table is fixed ROM */
    }
}

int Bb_0E9032(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x000E904Eu;                  /* 0x0E9032 lea.l ($1a,pc),a0 */

    for (;;) {
        uint32_t d0;

        wr8(m, 0x004A0000u, 0u);                /* 0x0E9036 move.b #$0,$4a0000.l */
        d0 = rd32(m, a0);                       /* 0x0E903E move.l (a0)+,d0 */
        a0 += 4u;
        r->d[0] = d0;
        r->a[0] = a0;
        if (d0 == 0u)                           /* 0x0E9040 bne.b $e9044 */
            break;
        push_long(m, r, a0);                    /* 0x0E9044 move.l a0,-(a7) */
        r->a[0] = d0;                           /* 0x0E9046 movea.l d0,a0 */
        push_long(m, r, 0x000E904Au);           /* 0x0E9048 jsr (a0) */
        if (service(m, r, d0) < 0)
            return -1;
        a0 = rd32(m, r->a[7]);                  /* 0x0E904A movea.l (a7)+,a0 */
        r->a[7] += 4u;
                                                /* 0x0E904C bra.b $e9036 */
    }
    r->a[7] += 4u;                              /* 0x0E9042 rts */
    return 0;
}
