/* ROM 0x02845C: (re)initialise one moving object (a4): colour at +0x34, tile
 * stride +0x30, clear +0x2C, seed +0x28, horizontal speed +0x10 from the
 * distance to the camera and vertical speed +0x14 from the height; then falls
 * through into the per-frame body at 0x0284A8, which either runs the "2"
 * sub-state or steers toward the camera, integrates the position and calls
 * 0x02C0DE / 0x02CF44 to draw it, retiring the object ((a4) = -1) when it
 * leaves the screen window. */
#include "gl_auto.h"

#define W16(reg, v) do { (reg) = ((reg) & 0xFFFF0000u) | (uint16_t)(v); } while (0)

/* divs.l Dn: signed 32-bit / 32-bit -> 32-bit quotient in the same register;
 * left untouched on overflow or divide by zero (V set, like the CPU). */
static void sDivsL(uint32_t *v, uint32_t s)
{
    int32_t n = (int32_t)*v, dv = (int32_t)s, q;

    if (s == 0u || (dv == -1 && n == (int32_t)-2147483647 - 1))
        return;
    q = n / dv;
    *v = (uint32_t)q;
}

int Gl_02845C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    int32_t d0, d1, d2, d3;
    uint16_t m2c;
    uint32_t v;

    wr32(m, a4 + 0x34u, 0x000C01AAu);              /* 0x02845C move.l #$c01aa,$34(a4) */
    wr16(m, a4 + 0x30u, 0x0008u);                  /* 0x028464 move.w #$8,$30(a4) */

    push_long(m, r, 0x02846Eu);                    /* 0x02846A jsr $28116(pc) */
    if (Gl_028116(m, r))
        return -1;

    wr32(m, a4 + 0x2Cu, 0u);                       /* 0x02846E clr.l $2c(a4) */
    wr32(m, a4 + 0x28u, 0x00020000u);              /* 0x028472 move.l #$20000,$28(a4) */

    d1 = 0x000000E0;                               /* 0x02847A move.l #$e0,d1 */
    d0 = (int32_t)(rd32(m, a4 + 0x04u) - rd32(m, a5 - 0x2968u)); /* 0x028480/0x028484 */
    if (d0 >= 0)                                   /* 0x028488 bmi */
        d1 = -d1;                                  /* 0x02848A neg.l d1 */
    wr32(m, a4 + 0x10u, (uint32_t)d1);             /* 0x02848C */

    d0 = (int32_t)(rd32(m, a4 + 0x08u) - 0x0000A000u); /* 0x028490/0x028494 */
    d0 = -d0;                                      /* 0x02849A neg.l d0 */
    d0 >>= 6;                                      /* 0x02849C asr.l #$6,d0 */
    wr32(m, a4 + 0x14u, (uint32_t)d0);             /* 0x02849E */

    wr32(m, a4 + 0x00u, 0x000284A8u);              /* 0x0284A2 move.l #$284a8,(a4) */

    if (rd32(m, a4 + 0x0Cu) != 0u)                 /* 0x0284A8 tst.l $c(a4); 0x0284AC bne */
        goto body;

    r->d[0] = rd32(m, a4 + 0x04u);                 /* 0x0284AE movem.l $4(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x08u);
    push_long(m, r, 0x0284BAu);                    /* 0x0284B4 jsr $259c2 */
    if (Gl_0259C2(m, r))
        return -1;
    if ((uint16_t)r->d[0] == 0u)                   /* 0x0284BA beq */
        goto body;
    if ((uint16_t)r->d[0] == 2u) {                 /* 0x0284BC cmpi.w #$2,d0; 0x0284C0 beq */
        push_long(m, r, 0x0284D4u);                /* 0x0284D0 jsr $282b6(pc) */
        if (Gl_0282B6(m, r))
            return -1;
        push_long(m, r, 0x0284DAu);                /* 0x0284D4 jsr $26b80 */
        if (Gl_026B80(m, r))
            return -1;
        goto retire;                               /* 0x0284DA bra.w $2865a */
    }
    push_long(m, r, 0x0284C6u);                    /* 0x0284C2 jsr $2825c(pc) */
    if (Gl_02825C(m, r))
        return -1;
    push_long(m, r, 0x0284CCu);                    /* 0x0284C6 jsr $26b78 */
    if (Gl_026B78(m, r))
        return -1;
    goto retire;                                   /* 0x0284CC bra.w $2865a */

body:
    d1 = (int32_t)rd32(m, a4 + 0x10u);             /* 0x0284DE move.l $10(a4),d1 */
    d0 = (int32_t)(rd32(m, a4 + 0x04u) - rd32(m, a5 - 0x2968u)); /* 0x0284E2/0x0284E6 */
    d2 = d0;                                       /* 0x0284EA */
    d0 += 0x1800;                                  /* 0x0284EC */
    if ((uint32_t)d0 > 0x3000u) {                  /* 0x0284F2 cmpi.l #$3000; 0x0284F8 bhi */
        if (d0 >= 0)                               /* 0x028500 tst.l d0; 0x028502 bpl */
            goto slow;
    } else if (d1 < 0) {                           /* 0x0284FA tst.l d1; 0x0284FC bpl; 0x0284FE bra */
        goto slow;
    }

    if (d1 < 0 && d0 < -0x2800)                    /* 0x028504 tst.l d1; 0x028506 bpl; 0x028508 cmpi.l #$ffffd800; 0x02850E bge */
        d1 += 9;                                   /* 0x028510 */
    else
        d1 += 5;                                   /* 0x028518 addq.l #5,d1 */
    if (d1 > 0x1C0)                                /* 0x02851A cmpi.l #$1c0; 0x028520 ble */
        d1 = 0x1C0;                                /* 0x028522 */
    goto speed_done;                               /* 0x028528 bra $28550 */

slow:
    if (d1 == 0 || d1 < 0) {                       /* 0x02852A tst.l d1; beq/bmi */
        d1 -= 5;                                   /* 0x028540 subq.l #5,d1 */
    } else if (d0 > 0x2800) {                      /* 0x028530 cmpi.l #$2800; 0x028536 ble */
        d1 -= 9;                                   /* 0x028538 */
    } else {
        d1 -= 5;                                   /* 0x028540 */
    }
    if (d1 < -0x1C0)                               /* 0x028542 cmpi.l #$fffffe40; 0x028548 bge */
        d1 = -0x1C0;                               /* 0x02854A move.l #$fffffe40,d1 */

speed_done:
    wr32(m, a4 + 0x10u, (uint32_t)d1);             /* 0x028550 move.l d1,$10(a4) */

    d0 = -0xA0;                                    /* 0x028554 move.l #$ffffff60,d0 */
    if ((int32_t)rd32(m, a4 + 0x08u) <= -0xB000)   /* 0x02855A cmpi.l #$ffff5000,$8(a4); 0x028562 bgt */
        d0 = -0x200;                               /* 0x028564 move.l #$fffffe00,d0 */
    d1 = (int32_t)rd32(m, a4 + 0x14u);             /* 0x02856A move.l $14(a4),d1 */
    d0 -= d1;                                      /* 0x02856E sub.l d1,d0 */
    d0 >>= 6;                                      /* 0x028570 asr.l #$6,d0 */
    d1 += d0;                                      /* 0x028572 add.l d0,d1 */
    wr32(m, a4 + 0x14u, (uint32_t)d1);             /* 0x028574 move.l d1,$14(a4) */

    d2 = (int32_t)rd32(m, a4 + 0x0Cu);             /* 0x028578 move.l $c(a4),d2 */
    if (d2 == 0) {                                 /* 0x02857C beq */
        wr32(m, a4 + 0x04u, rd32(m, a4 + 0x04u) + rd32(m, a4 + 0x10u)); /* 0x0285A4/0x0285A8 */
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + rd32(m, a4 + 0x14u)); /* 0x0285AC/0x0285B0 */
    } else {
        d2 >>= 8;                                  /* 0x02857E asr.l #$8,d2 */
        d2 += 0x100;                               /* 0x028580 addi.l #$100,d2 */
        v = rd32(m, a4 + 0x10u) << 8;              /* 0x028586/0x02858A asl.l #8 */
        sDivsL(&v, (uint32_t)d2);                  /* 0x02858C divs.l d2,d0 */
        wr32(m, a4 + 0x04u, rd32(m, a4 + 0x04u) + v);  /* 0x028590 add.l d0,$4(a4) */
        v = rd32(m, a4 + 0x14u) << 8;              /* 0x028594/0x028598 */
        sDivsL(&v, (uint32_t)d2);                  /* 0x02859A divs.l d2,d0 */
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + v);  /* 0x02859E add.l d0,$8(a4) */
    }

    d0 = 0x4800;                                   /* 0x0285B4 move.l #$4800,d0 */
    d1 = (int32_t)rd32(m, a4 + 0x28u);             /* 0x0285BA move.l $28(a4),d1 */
    d0 -= d1;                                      /* 0x0285BE sub.l d1,d0 */
    d0 >>= 5;                                      /* 0x0285C0 asr.l #$5,d0 */
    d1 += d0;                                      /* 0x0285C2 add.l d0,d1 */
    wr32(m, a4 + 0x28u, (uint32_t)d1);             /* 0x0285C4 move.l d1,$28(a4) */
    wr32(m, a4 + 0x2Cu, rd32(m, a4 + 0x2Cu) + (uint32_t)d1); /* 0x0285C8 add.l d1,$2c(a4) */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x30u); /* 0x0285CC move.w $30(a4),d0 */
    m2c = rd16(m, a4 + 0x2Cu);
    if ((uint16_t)r->d[0] <= m2c)                  /* 0x0285D0 cmp.w $2c(a4),d0; 0x0285D4 bhi */
        wr16(m, a4 + 0x2Cu, (uint16_t)(m2c - (uint16_t)r->d[0])); /* 0x0285D6 sub.w d0,$2c(a4) */

    r->a[0] = rd32(m, a4 + 0x34u);                 /* 0x0285DA movea.l $34(a4),a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x2Cu); /* 0x0285DE move.w $2c(a4),d5 */
    r->d[3] = 8u;                                  /* 0x0285E2 moveq #$8,d3 */
    r->d[0] = rd32(m, a4 + 0x04u);                 /* 0x0285E4 movem.l $4(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x08u);
    r->d[2] = rd32(m, a4 + 0x0Cu);
    push_long(m, r, 0x0285F0u);                    /* 0x0285EA jsr $2c0de */
    if (Gl_02C0DE(m, r))
        return -1;

    if (rd32(m, a4 + 0x0Cu) == 0u)                 /* 0x0285F0 tst.l $c(a4); 0x0285F4 beq */
        goto draw_direct;

    r->d[0] = rd32(m, a4 + 0x04u);                 /* 0x0285F6 movem.l $4(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x08u);
    r->d[2] = rd32(m, a4 + 0x0Cu);
    d2 = (int32_t)r->d[2];
    d3 = d2 >> 4;                                  /* 0x0285FC/0x0285FE */
    d2 -= d3;                                      /* 0x028600 */
    d3 = d2 + 0x200;                               /* 0x028602/0x028604 */
    if ((uint32_t)d3 > 0x400u) {                   /* 0x02860A cmpi.l #$400; 0x028610 bhi */
        wr32(m, a4 + 0x0Cu, (uint32_t)d2);         /* 0x028618 */
        r->d[2] = (uint32_t)d2;                    /* d2 keeps the new long */
        r->d[3] = 8u;                              /* 0x02861C moveq #$8,d3 */
        push_long(m, r, 0x028624u);                /* 0x02861E jsr $29606 */
        if (Gl_029606(m, r))
            return -1;
        goto window;
    }
    wr32(m, a4 + 0x0Cu, 0u);                       /* 0x028612 clr.l $c(a4) */

draw_direct:
    r->d[3] = 8u;                                  /* 0x028626 moveq #$8,d3 */
    r->d[0] = rd32(m, a4 + 0x04u);                 /* 0x028628 */
    r->d[1] = rd32(m, a4 + 0x08u);                 /* 0x02862C */
    push_long(m, r, 0x028636u);                    /* 0x028630 jsr $2cf44 */
    if (Gl_02CF44(m, r))
        return -1;

window:
    if (rd8(m, a5 - 0x5CE5u) & 0x80u) {            /* 0x028636 tst.b -$5ce5(a5); 0x02863A bpl */
        push_long(m, r, 0x028640u);                /* 0x02863C jsr $2817e(pc) */
        if (Gl_02817E(m, r))
            return -1;
    }

    W16(r->d[0], r->d[0] + 0xE8u);                 /* 0x028640 addi.w #$e8,d0 */
    if ((uint16_t)r->d[0] > 0x1D0u)                /* 0x028644 cmpi.w #$1d0; 0x028648 bhi */
        goto retire;
    W16(r->d[1], r->d[1] + 0x148u);                /* 0x02864C addi.w #$148,d1 */
    if ((uint16_t)r->d[1] > 0x290u)                /* 0x028650 cmpi.w #$290; 0x028654 bhi */
        goto retire;

    r->a[7] += 4u;                                 /* 0x028658 rts */
    return 0;

retire:
    wr32(m, a4 + 0x00u, 0xFFFFFFFFu);              /* 0x02865A move.l #$ffffffff,(a4) */
    r->a[7] += 4u;                                 /* 0x028660 rts */
    return 0;
}
