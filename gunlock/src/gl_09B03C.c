/* ROM 0x09B03C: Three object layouts, hit response, debris and stage callbacks. */
#include "gl_auto.h"

/* DATA 0x09B0B2-0x09B0B7: three relative offsets for the live states */
/* DATA 0x09B36E-0x09B373: three relative offsets for destruction */
/* DATA 0x09B468-0x09B721: effect records at 09B468, 09B506, 09B594, 09B650 for 03BBAA/03BBC8 */
/* DATA 0x09B98E-0x09B9A5: two sets of six palette words for the task at 09B9A6 */
/* DATA 0x09BB36-0x09BC27: four pointers and terminated spawn lists read at 09BAD4/09BAE6 */

static uint32_t divide_word(uint32_t dividend, uint16_t divisor, int sign)
{
    int64_t x = dividend, y = divisor;
    if (sign) {
        x = (int32_t)dividend;
        y = (int16_t)divisor;
    }
    if (!y) return dividend;
    int64_t q = x / y;
    if (sign ? q < -32768 || q > 32767 : q > 65535) return dividend;
    return ((uint32_t)(x % y) << 16) | (uint16_t)q;
}

static uint32_t rotate_right(uint32_t x, unsigned n, unsigned bits)
{
    n &= bits - 1u;
    if (bits == 16u) x &= 0xffffu;
    return n ? (x >> n) | (x << (bits - n)) : x;
}

static uint32_t shift_right(uint32_t x, unsigned n)
{
    n &= 63u;
    return (uint32_t)((int32_t)x >> (n > 31u ? 31u : n));
}

/* ROM 0x0016D0: remove this palette task, then schedule as at 0x001512. */
static int finish_task(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x413000u);                       /* 0x0016D0 */
    wr16(m, r->a[6] - 2u, 0u);                         /* 0x0016D6, 0x0016DA */
    for (;;) {
        r->a[6] += 0x1FEu;                               /* 0x001512 */
        if (r->a[6] >= 0x413000u) {                      /* 0x001516, 0x00151C */
            r->a[7] = rd32(m, 0x413004u);                /* 0x001520 */
            break;
        }

        uint16_t status = rd16(m, r->a[6]);              /* 0x0014B6 */
        r->a[6] += 2u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | status;
        if ((status & 0x8000u) == 0u)                    /* 0x0014B8 */
            continue;
        r->a[7] = rd32(m, r->a[6]);                      /* 0x0014BC */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(status + 1u); /* 0x0014BE */
        if (status == 0xFFFFu) {                         /* 0x0014C0 */
            uint32_t timer = r->a[7] + 0x40u;
            uint16_t remaining = rd16(m, timer) - 1u;    /* 0x0014C2 */
            wr16(m, timer, remaining);
            if (remaining != 0u)                        /* 0x0014C6 */
                continue;
            wr32(m, 0x413000u, r->a[6]);                 /* 0x0014CA */
        } else {
            wr32(m, 0x413000u, r->a[6]);                 /* 0x0014DA */
            wr16(m, r->a[6] + 6u, 0u);                  /* 0x0014E0 */
            wr16(m, r->a[6] - 2u, 0xFFFFu);              /* 0x0014E4 */
        }

        for (unsigned i = 0; i < 8; ++i) {              /* 0x0014D0, 0x0014E8 */
            r->d[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        for (unsigned i = 0; i < 7; ++i) {
            r->a[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        break;
    }

    r->sr &= 0xF0FFu;                                    /* 0x0014D4, 0x0014EC, 0x001526 */
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;                 /* 0x0014D8, 0x0014F0, 0x00152A */
    r->a[7] += 4u;
    return 0;
}

/* Each saved object PC starts a new frame. Local JSRs also enter here,
 * with the return address already on the emulated stack. cc holds the
 * signed result or widened comparison needed by the following branch. */
static int run_state(const f3mem_t *m, f3regs_t *r, uint32_t entry)
{
    uint32_t *a = r->a, *d = r->d;
    int64_t cc = 0;
    switch (entry) {
    case 0x02A0E2u: goto L02A0E2;
    case 0x02A554u: goto L02A554;
    case 0x02A5D4u: goto L02A5D4;
    case 0x0307F4u: goto L0307F4;
    case 0x030880u: goto L030880;
    case 0x03A3B8u: goto L03A3B8;
    case 0x03A51Au: goto L03A51A;
    case 0x03A606u: goto L03A606;
    case 0x03A936u: goto L03A936;
    case 0x03BBAAu: goto L03BBAA;
    case 0x03BBC8u: goto L03BBC8;
    case 0x048B8Au: goto L048B8A;
    case 0x048FA0u: goto L048FA0;
    case 0x04B624u: goto L04B624;
    case 0x09B03Cu: goto L09B03C;
    case 0x09B0C0u: goto L09B0C0;
    case 0x09B0CCu: goto L09B0CC;
    case 0x09B12Cu: goto L09B12C;
    case 0x09B138u: goto L09B138;
    case 0x09B198u: goto L09B198;
    case 0x09B1A4u: goto L09B1A4;
    case 0x09B1F8u: goto L09B1F8;
    case 0x09B39Au: goto L09B39A;
    case 0x09B3FEu: goto L09B3FE;
    case 0x09B722u: goto L09B722;
    case 0x09B758u: goto L09B758;
    case 0x09B7BCu: goto L09B7BC;
    case 0x09B842u: goto L09B842;
    case 0x09B87Cu: goto L09B87C;
    case 0x09B8BEu: goto L09B8BE;
    case 0x09B950u: goto L09B950;
    case 0x09B9A6u: goto L09B9A6;
    case 0x09B9C0u: goto L09B9C0;
    case 0x09B9E4u: goto L09B9E4;
    case 0x09BA24u: goto L09BA24;
    case 0x09BA4Eu: goto L09BA4E;
    case 0x09BA8Cu: goto L09BA8C;
    case 0x09BAB6u: goto L09BAB6;
    case 0x09BAC6u: goto L09BAC6;
    case 0x09BAE2u: goto L09BAE2;
    case 0x09BC8Eu: goto L09BC8E;
    case 0x09BCBAu: goto L09BCBA;
    case 0x09BCD8u: goto L09BCD8;
    case 0x09BCF0u: goto L09BCF0;
    case 0x09BD42u: goto L09BD42;
    case 0x09BD72u: goto L09BD72;
    case 0x09BDA2u: goto L09BDA2;
    case 0x09BDD0u: goto L09BDD0;
    case 0x09BE04u: goto L09BE04;
    case 0x09BE50u: goto L09BE50;
    case 0x09BEAEu: goto L09BEAE;
    case 0x09BF32u: goto L09BF32;
    case 0x09C278u: goto L09C278;
    case 0x0B55EAu: goto L0B55EA;
    case 0x0B562Au: goto L0B562A;
    case 0x0B570Au: goto L0B570A;
    case 0x0B574Eu: goto L0B574E;
    case 0x0B57BAu: goto L0B57BA;
    case 0x0B57D0u: goto L0B57D0;
    default: return -1;
    }

/* ROM 0x02A0E2: Scale both coordinates by the current signed divisor. */
L02A0E2:
    /* 0x02A0E2 move.w -$3efc(a5), d2 */          d[2] = set_word(d[2], (uint16_t)(rd16(m, a[5] - 0x3EFCu)));
    /* 0x02A0E6 divs.w d2, d0 */                  d[0] = divide_word(d[0], d[2], 1);
    /* 0x02A0E8 sub.l -$3f00(a5), d1 */           d[1] = d[1] - rd32(m, a[5] - 0x3F00u);
    /* 0x02A0EC divs.w d2, d1 */                  d[1] = divide_word(d[1], d[2], 1);
    /* 0x02A0EE rts */                            a[7] += 4u;
    return 0;

/* Local subroutine at 0x02A554. */
L02A554:
    /* 0x02A554 movea.l $40c4(a5), a1 */          a[1] = rd32(m, a[5] + 0x40C4u);
    /* 0x02A558 cmpa.l #$40c5ca, a1 */            cc = (int64_t)(uint32_t)a[1] - (uint32_t)0x40C5CAu;
    /* 0x02A55E bcc.b $2a586 */                   if (cc >= 0) goto L02A586;
    /* 0x02A560 addq.w #$1, $40c8(a5) */          wr16(m, a[5] + 0x40C8u, rd16(m, a[5] + 0x40C8u) + 0x1u);
    /* 0x02A564 add.w -$3f04(a5), d0 */           d[0] = set_word(d[0], (uint16_t)(d[0] + rd16(m, a[5] - 0x3F04u)));
    /* 0x02A568 add.w -$3f02(a5), d1 */           d[1] = set_word(d[1], (uint16_t)(d[1] + rd16(m, a[5] - 0x3F02u)));
    /* 0x02A56C clr.w (a1)+ */                    wr16(m, a[1], 0u);
    a[1] += 2u;
    /* 0x02A56E clr.w (a1)+ */                    wr16(m, a[1], 0u);
    a[1] += 2u;
    /* 0x02A570 move.w d3, (a1)+ */               wr16(m, a[1], d[3]);
    a[1] += 2u;
    /* 0x02A572 move.w d0, (a1)+ */               wr16(m, a[1], d[0]);
    a[1] += 2u;
    /* 0x02A574 move.w d1, (a1)+ */               wr16(m, a[1], d[1]);
    a[1] += 2u;
    /* 0x02A576 move.w d5, (a1)+ */               wr16(m, a[1], d[5]);
    a[1] += 2u;
    /* 0x02A578 move.l a0, (a1)+ */               wr32(m, a[1], a[0]);
    a[1] += 4u;
    /* 0x02A57A move.l #$32652, (a1)+ */          wr32(m, a[1], 0x32652u);
    a[1] += 4u;
    /* 0x02A580 move.l a1, $40c4(a5) */           wr32(m, a[5] + 0x40C4u, a[1]);
    /* 0x02A584 rts */                            a[7] += 4u;
    return 0;

L02A586:
    /* 0x02A586 move.w #$7ff, d0 */               d[0] = set_word(d[0], (uint16_t)(0x7FFu));
    /* 0x02A58A move.w #$7ff, d1 */               d[1] = set_word(d[1], (uint16_t)(0x7FFu));
    /* 0x02A58E move.w #$ffff, d2 */              d[2] = set_word(d[2], (uint16_t)(0xFFFFu));
    /* 0x02A592 rts */                            a[7] += 4u;
    return 0;

/* Local subroutine at 0x02A5D4. */
L02A5D4:
    /* 0x02A5D4 movea.l $40c4(a5), a1 */          a[1] = rd32(m, a[5] + 0x40C4u);
    /* 0x02A5D8 cmpa.l #$40c5ca, a1 */            cc = (int64_t)(uint32_t)a[1] - (uint32_t)0x40C5CAu;
    /* 0x02A5DE bcc.b $2a606 */                   if (cc >= 0) goto L02A606;
    /* 0x02A5E0 addq.w #$1, $40c8(a5) */          wr16(m, a[5] + 0x40C8u, rd16(m, a[5] + 0x40C8u) + 0x1u);
    /* 0x02A5E4 add.w -$3f04(a5), d0 */           d[0] = set_word(d[0], (uint16_t)(d[0] + rd16(m, a[5] - 0x3F04u)));
    /* 0x02A5E8 add.w -$3f02(a5), d1 */           d[1] = set_word(d[1], (uint16_t)(d[1] + rd16(m, a[5] - 0x3F02u)));
    /* 0x02A5EC clr.w (a1)+ */                    wr16(m, a[1], 0u);
    a[1] += 2u;
    /* 0x02A5EE clr.w (a1)+ */                    wr16(m, a[1], 0u);
    a[1] += 2u;
    /* 0x02A5F0 move.w d3, (a1)+ */               wr16(m, a[1], d[3]);
    a[1] += 2u;
    /* 0x02A5F2 move.w d0, (a1)+ */               wr16(m, a[1], d[0]);
    a[1] += 2u;
    /* 0x02A5F4 move.w d1, (a1)+ */               wr16(m, a[1], d[1]);
    a[1] += 2u;
    /* 0x02A5F6 move.w d5, (a1)+ */               wr16(m, a[1], d[5]);
    a[1] += 2u;
    /* 0x02A5F8 move.l a0, (a1)+ */               wr32(m, a[1], a[0]);
    a[1] += 4u;
    /* 0x02A5FA move.l #$32446, (a1)+ */          wr32(m, a[1], 0x32446u);
    a[1] += 4u;
    /* 0x02A600 move.l a1, $40c4(a5) */           wr32(m, a[5] + 0x40C4u, a[1]);
    /* 0x02A604 rts */                            a[7] += 4u;
    return 0;

L02A606:
    /* 0x02A606 move.w #$7ff, d0 */               d[0] = set_word(d[0], (uint16_t)(0x7FFu));
    /* 0x02A60A move.w #$7ff, d1 */               d[1] = set_word(d[1], (uint16_t)(0x7FFu));
    /* 0x02A60E move.w #$ffff, d2 */              d[2] = set_word(d[2], (uint16_t)(0xFFFFu));
    /* 0x02A612 rts */                            a[7] += 4u;
    return 0;

/* ROM 0x0307F4: Pass the object field at +0x3C to 0307F8. */
L0307F4:
    /* 0x0307F4 lea.l $3c(a4), a0 */              a[0] = a[4] + 0x3Cu;
    return Gl_0307F8(m, r);

/* ROM 0x030880: Pass the object field at +0x3C to 030884. */
L030880:
    /* 0x030880 lea.l $3c(a4), a0 */              a[0] = a[4] + 0x3Cu;
    return Gl_030884(m, r);

/* ROM 0x03A3B8: Find an object slot, alternating the start of the scan. */
L03A3B8:
    /* 0x03A3B8 move.l d7, -(a7) */               push_long(m, r, d[7]);
    /* 0x03A3BA not.b $6209(a5) */                cc = (int8_t)(~rd8(m, a[5] + 0x6209u));
    wr8(m, a[5] + 0x6209u, (uint32_t)cc);
    /* 0x03A3BE bmi.b $3a3de */                   if (cc < 0) goto L03A3DE;
    /* 0x03A3C0 lea.l $414208.l, a1 */            a[1] = 0x414208u;
    /* 0x03A3C6 move.w #$2f, d7 */                d[7] = set_word(d[7], (uint16_t)(0x2Fu));

L03A3CA:
    /* 0x03A3CA tst.w (a1) */                     cc = (int16_t)rd16(m, a[1]);
    /* 0x03A3CC beq.b $3a3fc */                   if (cc == 0) goto L03A3FC;
    /* 0x03A3CE lea.l $180(a1), a1 */             a[1] = a[1] + 0x180u;
    /* 0x03A3D2 dbra d7, $3a3ca */                d[7] = set_word(d[7], (uint16_t)(d[7] - 1u));
    if ((uint16_t)d[7] != 0xffffu) goto L03A3CA;
    /* 0x03A3D6 move.l (a7)+, d7 */               d[7] = rd32(m, a[7]);
    a[7] += 4u;
    /* 0x03A3D8 suba.l a1, a1 */                  a[1] = a[1] - a[1];
    /* 0x03A3DA tst.l a1 */                       cc = (int32_t)a[1];
    /* 0x03A3DC rts */                            a[7] += 4u;
    return 0;

L03A3DE:
    /* 0x03A3DE lea.l $418a08.l, a1 */            a[1] = 0x418A08u;
    /* 0x03A3E4 move.w #$2f, d7 */                d[7] = set_word(d[7], (uint16_t)(0x2Fu));

L03A3E8:
    /* 0x03A3E8 lea.l -$180(a1), a1 */            a[1] = a[1] - 0x180u;
    /* 0x03A3EC tst.w (a1) */                     cc = (int16_t)rd16(m, a[1]);
    /* 0x03A3EE beq.b $3a3fc */                   if (cc == 0) goto L03A3FC;
    /* 0x03A3F0 dbra d7, $3a3e8 */                d[7] = set_word(d[7], (uint16_t)(d[7] - 1u));
    if ((uint16_t)d[7] != 0xffffu) goto L03A3E8;
    /* 0x03A3F4 move.l (a7)+, d7 */               d[7] = rd32(m, a[7]);
    a[7] += 4u;
    /* 0x03A3F6 suba.l a1, a1 */                  a[1] = a[1] - a[1];
    /* 0x03A3F8 tst.l a1 */                       cc = (int32_t)a[1];
    /* 0x03A3FA rts */                            a[7] += 4u;
    return 0;

L03A3FC:
    /* 0x03A3FC move.w d3, (a1) */                wr16(m, a[1], d[3]);
    /* 0x03A3FE move.l $ec4c(a16, d3.w * 4), $4(a1) */ wr32(m, a[1] + 0x4u, rd32(m, 0x3904Cu + (uint32_t)(int16_t)d[3] * 4u));
    /* 0x03A406 movem.l d0-d2, $8(a1) */          wr32(m, a[1] + 0x8u, d[0]);
    wr32(m, a[1] + 0x8u + 4u, d[1]);
    wr32(m, a[1] + 0x8u + 8u, d[2]);
    /* 0x03A40C move.l d4, $40(a1) */             wr32(m, a[1] + 0x40u, d[4]);
    /* 0x03A410 clr.l $3c(a1) */                  wr32(m, a[1] + 0x3Cu, 0u);
    /* 0x03A414 clr.w $34(a1) */                  wr16(m, a[1] + 0x34u, 0u);
    /* 0x03A418 clr.w $3a(a1) */                  wr16(m, a[1] + 0x3Au, 0u);
    /* 0x03A41C move.w #$7ff, $24(a1) */          wr16(m, a[1] + 0x24u, 0x7FFu);
    /* 0x03A422 move.w #$7ff, $26(a1) */          wr16(m, a[1] + 0x26u, 0x7FFu);
    /* 0x03A428 move.l (a7)+, d7 */               d[7] = rd32(m, a[7]);
    a[7] += 4u;
    /* 0x03A42A tst.l a1 */                       cc = (int32_t)a[1];
    /* 0x03A42C rts */                            a[7] += 4u;
    return 0;

/* ROM 0x03A51A: Find a slot using the alternating scan flag at A5+0x620A. */
L03A51A:
    /* 0x03A51A move.l d7, -(a7) */               push_long(m, r, d[7]);
    /* 0x03A51C not.b $620a(a5) */                cc = (int8_t)(~rd8(m, a[5] + 0x620Au));
    wr8(m, a[5] + 0x620Au, (uint32_t)cc);
    /* 0x03A520 bmi.b $3a540 */                   if (cc < 0) goto L03A540;
    /* 0x03A522 lea.l $418a08.l, a1 */            a[1] = 0x418A08u;
    /* 0x03A528 move.w #$1f, d7 */                d[7] = set_word(d[7], (uint16_t)(0x1Fu));

L03A52C:
    /* 0x03A52C tst.w (a1) */                     cc = (int16_t)rd16(m, a[1]);
    /* 0x03A52E beq.b $3a55e */                   if (cc == 0) goto L03A55E;
    /* 0x03A530 lea.l $80(a1), a1 */              a[1] = a[1] + 0x80u;
    /* 0x03A534 dbra d7, $3a52c */                d[7] = set_word(d[7], (uint16_t)(d[7] - 1u));
    if ((uint16_t)d[7] != 0xffffu) goto L03A52C;
    /* 0x03A538 move.l (a7)+, d7 */               d[7] = rd32(m, a[7]);
    a[7] += 4u;
    /* 0x03A53A suba.l a1, a1 */                  a[1] = a[1] - a[1];
    /* 0x03A53C tst.l a1 */                       cc = (int32_t)a[1];
    /* 0x03A53E rts */                            a[7] += 4u;
    return 0;

L03A540:
    /* 0x03A540 lea.l $419a08.l, a1 */            a[1] = 0x419A08u;
    /* 0x03A546 move.w #$1f, d7 */                d[7] = set_word(d[7], (uint16_t)(0x1Fu));

L03A54A:
    /* 0x03A54A lea.l -$80(a1), a1 */             a[1] = a[1] - 0x80u;
    /* 0x03A54E tst.w (a1) */                     cc = (int16_t)rd16(m, a[1]);
    /* 0x03A550 beq.b $3a55e */                   if (cc == 0) goto L03A55E;
    /* 0x03A552 dbra d7, $3a54a */                d[7] = set_word(d[7], (uint16_t)(d[7] - 1u));
    if ((uint16_t)d[7] != 0xffffu) goto L03A54A;
    /* 0x03A556 move.l (a7)+, d7 */               d[7] = rd32(m, a[7]);
    a[7] += 4u;
    /* 0x03A558 suba.l a1, a1 */                  a[1] = a[1] - a[1];
    /* 0x03A55A tst.l a1 */                       cc = (int32_t)a[1];
    /* 0x03A55C rts */                            a[7] += 4u;
    return 0;

L03A55E:
    /* 0x03A55E move.w d3, (a1) */                wr16(m, a[1], d[3]);
    /* 0x03A560 move.l $eed2(a16, d3.w * 4), $4(a1) */ wr32(m, a[1] + 0x4u, rd32(m, 0x39434u + (uint32_t)(int16_t)d[3] * 4u));
    /* 0x03A568 movem.l d0-d2, $8(a1) */          wr32(m, a[1] + 0x8u, d[0]);
    wr32(m, a[1] + 0x8u + 4u, d[1]);
    wr32(m, a[1] + 0x8u + 8u, d[2]);
    /* 0x03A56E move.l d4, $40(a1) */             wr32(m, a[1] + 0x40u, d[4]);
    /* 0x03A572 clr.l $3c(a1) */                  wr32(m, a[1] + 0x3Cu, 0u);
    /* 0x03A576 clr.w $34(a1) */                  wr16(m, a[1] + 0x34u, 0u);
    /* 0x03A57A clr.w $3a(a1) */                  wr16(m, a[1] + 0x3Au, 0u);
    /* 0x03A57E move.w #$7ff, $24(a1) */          wr16(m, a[1] + 0x24u, 0x7FFu);
    /* 0x03A584 move.w #$7ff, $26(a1) */          wr16(m, a[1] + 0x26u, 0x7FFu);
    /* 0x03A58A move.l (a7)+, d7 */               d[7] = rd32(m, a[7]);
    a[7] += 4u;
    /* 0x03A58C tst.l a1 */                       cc = (int32_t)a[1];
    /* 0x03A58E rts */                            a[7] += 4u;
    return 0;

/* ROM 0x03A606: Search the 0x80-byte slot pool, alternating search direction. */
L03A606:
    /* 0x03A606 move.l d7, -(a7) */               push_long(m, r, d[7]);
    /* 0x03A608 not.b $620d(a5) */                cc = (int8_t)(~rd8(m, a[5] + 0x620Du));
    wr8(m, a[5] + 0x620Du, (uint32_t)cc);
    /* 0x03A60C bmi.b $3a62c */                   if (cc < 0) goto L03A62C;
    /* 0x03A60E lea.l $41c608.l, a1 */            a[1] = 0x41C608u;
    /* 0x03A614 move.w #$2f, d7 */                d[7] = set_word(d[7], (uint16_t)(0x2Fu));

L03A618:
    /* 0x03A618 tst.w (a1) */                     cc = (int16_t)rd16(m, a[1]);
    /* 0x03A61A beq.b $3a64a */                   if (cc == 0) goto L03A64A;
    /* 0x03A61C lea.l $80(a1), a1 */              a[1] = a[1] + 0x80u;
    /* 0x03A620 dbra d7, $3a618 */                d[7] = set_word(d[7], (uint16_t)(d[7] - 1u));
    if ((uint16_t)d[7] != 0xffffu) goto L03A618;
    /* 0x03A624 move.l (a7)+, d7 */               d[7] = rd32(m, a[7]);
    a[7] += 4u;
    /* 0x03A626 suba.l a1, a1 */                  a[1] = a[1] - a[1];
    /* 0x03A628 tst.l a1 */                       cc = (int32_t)a[1];
    /* 0x03A62A rts */                            a[7] += 4u;
    return 0;

L03A62C:
    /* 0x03A62C lea.l $41de08.l, a1 */            a[1] = 0x41DE08u;
    /* 0x03A632 move.w #$2f, d7 */                d[7] = set_word(d[7], (uint16_t)(0x2Fu));

L03A636:
    /* 0x03A636 lea.l -$80(a1), a1 */             a[1] = a[1] - 0x80u;
    /* 0x03A63A tst.w (a1) */                     cc = (int16_t)rd16(m, a[1]);
    /* 0x03A63C beq.b $3a64a */                   if (cc == 0) goto L03A64A;
    /* 0x03A63E dbra d7, $3a636 */                d[7] = set_word(d[7], (uint16_t)(d[7] - 1u));
    if ((uint16_t)d[7] != 0xffffu) goto L03A636;
    /* 0x03A642 move.l (a7)+, d7 */               d[7] = rd32(m, a[7]);
    a[7] += 4u;
    /* 0x03A644 suba.l a1, a1 */                  a[1] = a[1] - a[1];
    /* 0x03A646 tst.l a1 */                       cc = (int32_t)a[1];
    /* 0x03A648 rts */                            a[7] += 4u;
    return 0;

L03A64A:
    /* 0x03A64A move.w d3, (a1) */                wr16(m, a[1], d[3]);
    /* 0x03A64C move.l $ee66(a16, d3.w * 4), $4(a1) */ wr32(m, a[1] + 0x4u, rd32(m, 0x394B4u + (uint32_t)(int16_t)d[3] * 4u));
    /* 0x03A654 movem.l d0-d2, $8(a1) */          wr32(m, a[1] + 0x8u, d[0]);
    wr32(m, a[1] + 0x8u + 4u, d[1]);
    wr32(m, a[1] + 0x8u + 8u, d[2]);
    /* 0x03A65A move.l d4, $40(a1) */             wr32(m, a[1] + 0x40u, d[4]);
    /* 0x03A65E clr.l $3c(a1) */                  wr32(m, a[1] + 0x3Cu, 0u);
    /* 0x03A662 clr.w $34(a1) */                  wr16(m, a[1] + 0x34u, 0u);
    /* 0x03A666 clr.w $3a(a1) */                  wr16(m, a[1] + 0x3Au, 0u);
    /* 0x03A66A move.w #$7ff, $24(a1) */          wr16(m, a[1] + 0x24u, 0x7FFu);
    /* 0x03A670 move.w #$7ff, $26(a1) */          wr16(m, a[1] + 0x26u, 0x7FFu);
    /* 0x03A676 move.l (a7)+, d7 */               d[7] = rd32(m, a[7]);
    a[7] += 4u;
    /* 0x03A678 tst.l a1 */                       cc = (int32_t)a[1];
    /* 0x03A67A rts */                            a[7] += 4u;
    return 0;

/* ROM 0x03A936: Pass the signed coordinate words to 03A93C. */
L03A936:
    /* 0x03A936 movem.w $24(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u + 2u);
    return Gl_03A93C(m, r);

/* ROM 0x03BBAA: Allocate a child effect with the parent selector. */
L03BBAA:
    /* 0x03BBAA move.l $46(a4), d4 */             d[4] = rd32(m, a[4] + 0x46u);
    /* 0x03BBAE move.w d0, d4 */                  d[4] = set_word(d[4], (uint16_t)(d[0]));
    /* 0x03BBB0 moveq #$b, d3 */                  d[3] = 0xBu;
    /* 0x03BBB2 jsr $3a3b8.l */                   push_long(m, r, 0x03BBB8u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;
    cc = a[1];
    /* 0x03BBB8 beq.b $3bbc6 */                   if (cc == 0) goto L03BBC6;
    /* 0x03BBBA move.l a0, $64(a1) */             wr32(m, a[1] + 0x64u, a[0]);
    /* 0x03BBBE lea.l $8(a4), a0 */               a[0] = a[4] + 0x8u;
    /* 0x03BBC2 move.l a0, $60(a1) */             wr32(m, a[1] + 0x60u, a[0]);

L03BBC6:
    /* 0x03BBC6 rts */                            a[7] += 4u;
    return 0;

/* ROM 0x03BBC8: Allocate an effect object from the parent and its selector. */
L03BBC8:
    /* 0x03BBC8 move.l $46(a4), d4 */             d[4] = rd32(m, a[4] + 0x46u);
    /* 0x03BBCC move.w d0, d4 */                  d[4] = set_word(d[4], (uint16_t)(d[0]));
    /* 0x03BBCE moveq #$b, d3 */                  d[3] = 0xBu;
    /* 0x03BBD0 jsr $3a3b8.l */                   push_long(m, r, 0x03BBD6u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;
    cc = a[1];
    /* 0x03BBD6 beq.b $3bbe0 */                   if (cc == 0) goto L03BBE0;
    /* 0x03BBD8 move.l a0, $64(a1) */             wr32(m, a[1] + 0x64u, a[0]);
    /* 0x03BBDC move.l a2, $60(a1) */             wr32(m, a[1] + 0x60u, a[2]);

L03BBE0:
    /* 0x03BBE0 rts */                            a[7] += 4u;
    return 0;

/* ROM 0x048B8A: Gate the update on global stage and pause flags. */
L048B8A:
    /* 0x048B8A tst.b -$34ef(a5) */               cc = (int8_t)rd8(m, a[5] - 0x34EFu);
    /* 0x048B8E beq.w $48c6a */                   if (cc == 0) goto L048C6A;
    /* 0x048B92 tst.b -$5ce4(a5) */               cc = (int8_t)rd8(m, a[5] - 0x5CE4u);
    /* 0x048B96 bne.w $48c6a */                   if (cc != 0) goto L048C6A;
    /* 0x048B9A ext.l d0 */                       d[0] = (uint32_t)(int16_t)d[0];
    /* 0x048B9C asl.l #$8, d0 */                  d[0] = d[0] << 0x8u;
    /* 0x048B9E add.l -$2968(a5), d0 */           d[0] = d[0] + rd32(m, a[5] - 0x2968u);
    /* 0x048BA2 ext.l d1 */                       d[1] = (uint32_t)(int16_t)d[1];
    /* 0x048BA4 asl.l #$8, d1 */                  d[1] = d[1] << 0x8u;
    /* 0x048BA6 moveq #$2, d3 */                  d[3] = 0x2u;
    /* 0x048BA8 jsr $3a51a.l */                   push_long(m, r, 0x048BAEu);
    if (run_state(m, r, 0x03A51Au) < 0) return -1;
    cc = a[1];
    /* 0x048BAE beq.w $48c6a */                   if (cc == 0) goto L048C6A;
    /* 0x048BB2 move.l a0, $70(a1) */             wr32(m, a[1] + 0x70u, a[0]);
    /* 0x048BB6 move.b d5, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[5]);
    /* 0x048BB8 move.w d6, d1 */                  cc = (int16_t)(d[6]);
    d[1] = set_word(d[1], (uint16_t)((uint32_t)cc));
    /* 0x048BBA bpl.b $48bc2 */                   if (cc >= 0) goto L048BC2;
    /* 0x048BBC neg.w d1 */                       d[1] = set_word(d[1], (uint16_t)(0u - d[1]));
    /* 0x048BBE addi.b #$80, d0 */                d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[0] + 0x80u);

L048BC2:
    /* 0x048BC2 move.b d0, d3 */                  d[3] = (d[3] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x048BC4 jsr $48fa0(pc) */                 push_long(m, r, 0x048BC8u);
    if (run_state(m, r, 0x048FA0u) < 0) return -1;
    /* 0x048BC8 add.l d0, $8(a1) */               wr32(m, a[1] + 0x8u, rd32(m, a[1] + 0x8u) + d[0]);
    /* 0x048BCC add.l d1, $c(a1) */               wr32(m, a[1] + 0xCu, rd32(m, a[1] + 0xCu) + d[1]);
    /* 0x048BD0 move.b d3, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[3]);
    /* 0x048BD2 move.w d7, d1 */                  cc = (int16_t)(d[7]);
    d[1] = set_word(d[1], (uint16_t)((uint32_t)cc));
    /* 0x048BD4 bpl.b $48bde */                   if (cc >= 0) goto L048BDE;
    /* 0x048BD6 neg.w d1 */                       d[1] = set_word(d[1], (uint16_t)(0u - d[1]));
    /* 0x048BD8 subi.b #$40, d0 */                d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[0] - 0x40u);
    /* 0x048BDC bra.b $48be2 */                   goto L048BE2;

L048BDE:
    /* 0x048BDE addi.b #$40, d0 */                d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[0] + 0x40u);

L048BE2:
    /* 0x048BE2 jsr $48fa0(pc) */                 push_long(m, r, 0x048BE6u);
    if (run_state(m, r, 0x048FA0u) < 0) return -1;
    /* 0x048BE6 add.l d0, $8(a1) */               wr32(m, a[1] + 0x8u, rd32(m, a[1] + 0x8u) + d[0]);
    /* 0x048BEA add.l d1, $c(a1) */               wr32(m, a[1] + 0xCu, rd32(m, a[1] + 0xCu) + d[1]);
    /* 0x048BEE bra.b $48c16 */                   goto L048C16;

L048C16:
    /* 0x048C16 move.l #$3000, d0 */              d[0] = 0x3000u;
    /* 0x048C1C andi.w #$f, d4 */                 d[4] = set_word(d[4], (uint16_t)(d[4] & 0xFu));
    /* 0x048C20 lsl.w #$4, d4 */                  d[4] = set_word(d[4], (uint16_t)(d[4] << 0x4u));
    /* 0x048C22 add.w -$5cf0(a5), d4 */           d[4] = set_word(d[4], (uint16_t)(d[4] + rd16(m, a[5] - 0x5CF0u)));
    /* 0x048C26 move.w $fe82(a16, d4.w * 2), d2 */ d[2] = set_word(d[2], (uint16_t)(rd16(m, 0x48AAAu + (uint32_t)(int16_t)d[4] * 2u)));
    /* 0x048C2C move.w d2, $64(a1) */             wr16(m, a[1] + 0x64u, d[2]);
    /* 0x048C30 move.w d2, d1 */                  d[1] = set_word(d[1], (uint16_t)(d[2]));
    /* 0x048C32 ext.l d1 */                       d[1] = (uint32_t)(int16_t)d[1];
    /* 0x048C34 lsl.l #$8, d1 */                  d[1] = d[1] << 0x8u;
    /* 0x048C36 move.l $10(a1), d3 */             d[3] = rd32(m, a[1] + 0x10u);
    /* 0x048C3A lsr.l #$8, d3 */                  d[3] = (uint32_t)d[3] >> 0x8u;
    /* 0x048C3C addi.w #$100, d3 */               d[3] = set_word(d[3], (uint16_t)(d[3] + 0x100u));
    /* 0x048C40 divu.w d3, d1 */                  d[1] = divide_word(d[1], d[3], 0);
    /* 0x048C42 move.w d1, $66(a1) */             wr16(m, a[1] + 0x66u, d[1]);
    /* 0x048C46 jsr $4b624.l */                   push_long(m, r, 0x048C4Cu);
    if (run_state(m, r, 0x04B624u) < 0) return -1;
    /* 0x048C4C move.w d0, $60(a1) */             wr16(m, a[1] + 0x60u, d[0]);
    /* 0x048C50 move.w d1, $68(a1) */             wr16(m, a[1] + 0x68u, d[1]);
    /* 0x048C54 move.l $10(a1), d1 */             d[1] = rd32(m, a[1] + 0x10u);
    /* 0x048C58 divu.w d0, d1 */                  d[1] = divide_word(d[1], d[0], 0);
    /* 0x048C5A neg.w d1 */                       d[1] = set_word(d[1], (uint16_t)(0u - d[1]));
    /* 0x048C5C ext.l d1 */                       d[1] = (uint32_t)(int16_t)d[1];
    /* 0x048C5E move.l d1, $20(a1) */             wr32(m, a[1] + 0x20u, d[1]);
    /* 0x048C62 move.b d5, $62(a1) */             wr8(m, a[1] + 0x62u, d[5]);
    /* 0x048C66 moveq #$ff, d0 */                 d[0] = 0xFFFFFFFFu;
    /* 0x048C68 rts */                            a[7] += 4u;
    return 0;

L048C6A:
    /* 0x048C6A moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x048C6C rts */                            a[7] += 4u;
    return 0;

/* ROM 0x048FA0: Select a 40-byte record and dispatch by type. */
L048FA0:
    /* 0x048FA0 move.w d1, d2 */                  d[2] = set_word(d[2], (uint16_t)(d[1]));
    /* 0x048FA2 lsl.w #$2, d1 */                  d[1] = set_word(d[1], (uint16_t)(d[1] << 0x2u));
    /* 0x048FA4 add.w d2, d1 */                   d[1] = set_word(d[1], (uint16_t)(d[1] + d[2]));
    /* 0x048FA6 lsl.w #$3, d1 */                  d[1] = set_word(d[1], (uint16_t)(d[1] << 0x3u));
    /* 0x048FA8 addq.b #$4, d0 */                 d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[0] + 0x4u);
    /* 0x048FAA andi.w #$f8, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] & 0xF8u));
    /* 0x048FAE move.w d0, d2 */                  d[2] = set_word(d[2], (uint16_t)(d[0]));
    /* 0x048FB0 lsr.w #$5, d2 */                  d[2] = set_word(d[2], (uint16_t)((uint16_t)d[2] >> 0x5u));
    /* 0x048FB2 jmp ([$48fb8, pc, d2.w * 4]) */   switch (rd32(m, 0x048FB8u + 4u * (uint16_t)d[2])) {
    case 0x048FD8u: return Gl_048FD8(m, r);
    case 0x048FE6u: return Gl_048FE6(m, r);
    case 0x048FFAu: return Gl_048FFA(m, r);
    case 0x04900Eu: return Gl_04900E(m, r);
    case 0x049024u: return Gl_049024(m, r);
    case 0x04903Au: return Gl_04903A(m, r);
    case 0x049052u: return Gl_049052(m, r);
    case 0x049066u: return Gl_049066(m, r);
    default: return -1;
    }

/* ROM 0x04B624: Divide twice the distance by the sum of the two rates. */
L04B624:
    /* 0x04B624 move.w d1, d3 */                  d[3] = set_word(d[3], (uint16_t)(d[1]));
    /* 0x04B626 add.w d2, d3 */                   d[3] = set_word(d[3], (uint16_t)(d[3] + d[2]));
    /* 0x04B628 add.l d0, d0 */                   d[0] = d[0] + d[0];
    /* 0x04B62A divu.w d3, d0 */                  d[0] = divide_word(d[0], d[3], 0);
    cc = (int16_t)d[0];
    /* 0x04B62C beq.b $4b636 */                   if (cc == 0) goto L04B636;
    /* 0x04B62E exg.l d1, d2 */                   { uint32_t tmp = d[1]; d[1] = d[2]; d[2] = tmp; }
    /* 0x04B630 sub.w d2, d1 */                   d[1] = set_word(d[1], (uint16_t)(d[1] - d[2]));
    /* 0x04B632 ext.l d1 */                       d[1] = (uint32_t)(int16_t)d[1];
    /* 0x04B634 divs.w d0, d1 */                  d[1] = divide_word(d[1], d[0], 1);

L04B636:
    /* 0x04B636 rts */                            a[7] += 4u;
    return 0;

/* Initialization at 0x09B03C. */
L09B03C:
    /* 0x09B03C move.w #$18, $46(a4) */           wr16(m, a[4] + 0x46u, 0x18u);
    /* 0x09B042 move.w #$1, $36(a4) */            wr16(m, a[4] + 0x36u, 0x1u);
    /* 0x09B048 moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x09B04A move.l d0, $18(a4) */             wr32(m, a[4] + 0x18u, d[0]);
    /* 0x09B04E move.l d0, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[0]);
    /* 0x09B052 move.l d0, $20(a4) */             wr32(m, a[4] + 0x20u, d[0]);
    /* 0x09B056 moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x09B058 move.b $43(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x43u));
    /* 0x09B05C add.w d0, d0 */                   d[0] = set_word(d[0], (uint16_t)(d[0] + d[0]));
    /* 0x09B05E lea.l $9b024(pc, d0.w), a0 */     a[0] = 0x9B024u + (uint32_t)(int16_t)d[0] * 4u;
    /* 0x09B062 move.l (a0)+, $8(a4) */           wr32(m, a[4] + 0x8u, rd32(m, a[0]));
    a[0] += 4u;
    /* 0x09B066 move.l (a0)+, d0 */               d[0] = rd32(m, a[0]);
    a[0] += 4u;
    /* 0x09B068 add.l d0, $14(a4) */              wr32(m, a[4] + 0x14u, rd32(m, a[4] + 0x14u) + d[0]);
    /* 0x09B06C move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x09B070 move.l $14(a4), d1 */             d[1] = rd32(m, a[4] + 0x14u);
    /* 0x09B074 jsr $2a0e2.l */                   push_long(m, r, 0x09B07Au);
    if (run_state(m, r, 0x02A0E2u) < 0) return -1;
    /* 0x09B07A movem.w d0-d1, $48(a4) */         wr16(m, a[4] + 0x48u, d[0]);
    wr16(m, a[4] + 0x48u + 2u, d[1]);
    /* 0x09B080 move.w #$5000, $38(a4) */         wr16(m, a[4] + 0x38u, 0x5000u);
    /* 0x09B086 tst.l $8(a4) */                   cc = (int32_t)rd32(m, a[4] + 0x8u);
    /* 0x09B08A bmi.b $9b092 */                   if (cc < 0) goto L09B092;
    /* 0x09B08C move.w #$3000, $38(a4) */         wr16(m, a[4] + 0x38u, 0x3000u);

L09B092:
    /* 0x09B092 move.b #$7, $60(a4) */            wr8(m, a[4] + 0x60u, 0x7u);
    /* 0x09B098 clr.w $64(a4) */                  wr16(m, a[4] + 0x64u, 0u);
    /* 0x09B09C move.w #$3fff, $62(a4) */         wr16(m, a[4] + 0x62u, 0x3FFFu);
    /* 0x09B0A2 moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x09B0A4 move.b $43(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x43u));
    /* 0x09B0A8 move.w $9b0b2(pc, d0.w), d0 */    d[0] = set_word(d[0], (uint16_t)(rd16(m, 0x9B0B2u + (uint32_t)(int16_t)d[0] * 2u)));
    /* 0x09B0AC nop */                            (void)0;
    /* 0x09B0AE jmp $9b0b2(pc, d0.w) */           switch (0x9B0B2u + (int16_t)d[0]) {
    case 0x09B0B8u: goto L09B0B8;
    case 0x09B124u: goto L09B124;
    case 0x09B190u: goto L09B190;
    default: return -1;
    }

L09B0B8:
    /* 0x09B0B8 move.l #$9b0c0, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9B0C0u);

/* Frame or task entry at 0x09B0C0. */
L09B0C0:
    /* 0x09B0C0 jsr $9b1f8(pc) */                 push_long(m, r, 0x09B0C4u);
    if (run_state(m, r, 0x09B1F8u) < 0) return -1;
    /* 0x09B0C4 jsr $9b0cc(pc) */                 push_long(m, r, 0x09B0C8u);
    if (run_state(m, r, 0x09B0CCu) < 0) return -1;
    /* 0x09B0C8 bra.w $9b1e2 */                   goto L09B1E2;

/* Local subroutine at 0x09B0CC. */
L09B0CC:
    /* 0x09B0CC move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x09B0D0 move.l $14(a4), d0 */             d[0] = rd32(m, a[4] + 0x14u);
    /* 0x09B0D4 sub.l -$2964(a5), d0 */           d[0] = d[0] - rd32(m, a[5] - 0x2964u);
    /* 0x09B0D8 move.l d0, $c(a4) */              wr32(m, a[4] + 0xCu, d[0]);
    /* 0x09B0DC movem.w $48(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u + 2u);
    /* 0x09B0E2 lea.l $c486a.l, a0 */             a[0] = 0xC486Au;
    /* 0x09B0E8 jsr $2a554.l */                   push_long(m, r, 0x09B0EEu);
    if (run_state(m, r, 0x02A554u) < 0) return -1;
    /* 0x09B0EE movem.w d0-d1, $24(a4) */         wr16(m, a[4] + 0x24u, d[0]);
    wr16(m, a[4] + 0x24u + 2u, d[1]);
    /* 0x09B0F4 movem.w $48(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u + 2u);
    /* 0x09B0FA subi.w #$40, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] - 0x40u));
    /* 0x09B0FE lea.l $c4876.l, a0 */             a[0] = 0xC4876u;
    /* 0x09B104 jsr $2a554.l */                   push_long(m, r, 0x09B10Au);
    if (run_state(m, r, 0x02A554u) < 0) return -1;
    /* 0x09B10A movem.w $48(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u + 2u);
    /* 0x09B110 addi.w #$40, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x40u));
    /* 0x09B114 subi.w #$35, d1 */                d[1] = set_word(d[1], (uint16_t)(d[1] - 0x35u));
    /* 0x09B118 lea.l $c4882.l, a0 */             a[0] = 0xC4882u;
    /* 0x09B11E jmp $2a554.l */                   goto L02A554;

L09B124:
    /* 0x09B124 move.l #$9b12c, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9B12Cu);

/* Frame or task entry at 0x09B12C. */
L09B12C:
    /* 0x09B12C jsr $9b1f8(pc) */                 push_long(m, r, 0x09B130u);
    if (run_state(m, r, 0x09B1F8u) < 0) return -1;
    /* 0x09B130 jsr $9b138(pc) */                 push_long(m, r, 0x09B134u);
    if (run_state(m, r, 0x09B138u) < 0) return -1;
    /* 0x09B134 bra.w $9b1e2 */                   goto L09B1E2;

/* Local subroutine at 0x09B138. */
L09B138:
    /* 0x09B138 move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x09B13C move.l $14(a4), d0 */             d[0] = rd32(m, a[4] + 0x14u);
    /* 0x09B140 sub.l -$2964(a5), d0 */           d[0] = d[0] - rd32(m, a[5] - 0x2964u);
    /* 0x09B144 move.l d0, $c(a4) */              wr32(m, a[4] + 0xCu, d[0]);
    /* 0x09B148 movem.w $48(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u + 2u);
    /* 0x09B14E lea.l $c4870.l, a0 */             a[0] = 0xC4870u;
    /* 0x09B154 jsr $2a554.l */                   push_long(m, r, 0x09B15Au);
    if (run_state(m, r, 0x02A554u) < 0) return -1;
    /* 0x09B15A movem.w d0-d1, $24(a4) */         wr16(m, a[4] + 0x24u, d[0]);
    wr16(m, a[4] + 0x24u + 2u, d[1]);
    /* 0x09B160 movem.w $48(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u + 2u);
    /* 0x09B166 addi.w #$40, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x40u));
    /* 0x09B16A lea.l $c4876.l, a0 */             a[0] = 0xC4876u;
    /* 0x09B170 jsr $2a554.l */                   push_long(m, r, 0x09B176u);
    if (run_state(m, r, 0x02A554u) < 0) return -1;
    /* 0x09B176 movem.w $48(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u + 2u);
    /* 0x09B17C subi.w #$40, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] - 0x40u));
    /* 0x09B180 subi.w #$35, d1 */                d[1] = set_word(d[1], (uint16_t)(d[1] - 0x35u));
    /* 0x09B184 lea.l $c487c.l, a0 */             a[0] = 0xC487Cu;
    /* 0x09B18A jmp $2a554.l */                   goto L02A554;

L09B190:
    /* 0x09B190 move.l #$9b198, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9B198u);

/* Frame or task entry at 0x09B198. */
L09B198:
    /* 0x09B198 jsr $9b1f8(pc) */                 push_long(m, r, 0x09B19Cu);
    if (run_state(m, r, 0x09B1F8u) < 0) return -1;
    /* 0x09B19C jsr $9b1a4(pc) */                 push_long(m, r, 0x09B1A0u);
    if (run_state(m, r, 0x09B1A4u) < 0) return -1;
    /* 0x09B1A0 bra.w $9b1e2 */                   goto L09B1E2;

/* Local subroutine at 0x09B1A4. */
L09B1A4:
    /* 0x09B1A4 move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x09B1A8 move.l $14(a4), d0 */             d[0] = rd32(m, a[4] + 0x14u);
    /* 0x09B1AC sub.l -$2964(a5), d0 */           d[0] = d[0] - rd32(m, a[5] - 0x2964u);
    /* 0x09B1B0 move.l d0, $c(a4) */              wr32(m, a[4] + 0xCu, d[0]);
    /* 0x09B1B4 movem.w $48(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u + 2u);
    /* 0x09B1BA lea.l $c486a.l, a0 */             a[0] = 0xC486Au;
    /* 0x09B1C0 jsr $2a554.l */                   push_long(m, r, 0x09B1C6u);
    if (run_state(m, r, 0x02A554u) < 0) return -1;
    /* 0x09B1C6 movem.w d0-d1, $24(a4) */         wr16(m, a[4] + 0x24u, d[0]);
    wr16(m, a[4] + 0x24u + 2u, d[1]);
    /* 0x09B1CC movem.w $48(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u + 2u);
    /* 0x09B1D2 subi.w #$40, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] - 0x40u));
    /* 0x09B1D6 lea.l $c4876.l, a0 */             a[0] = 0xC4876u;
    /* 0x09B1DC jmp $2a554.l */                   goto L02A554;

L09B1E2:
    /* 0x09B1E2 cmpi.w #$ff40, $26(a4) */         cc = (int64_t)(int16_t)rd16(m, a[4] + 0x26u) - (int16_t)0xFF40u;
    /* 0x09B1E8 ble.w $9b374 */                   if (cc <= 0) goto L09B374;
    /* 0x09B1EC moveq #$0, d4 */                  d[4] = 0x0u;
    /* 0x09B1EE move.w #$4, d2 */                 d[2] = set_word(d[2], (uint16_t)(0x4u));
    /* 0x09B1F2 jmp $3058a.l */                   return Gl_03058A(m, r);

/* Local subroutine at 0x09B1F8. */
L09B1F8:
    /* 0x09B1F8 jsr $30798.l */                   push_long(m, r, 0x09B1FEu);
    if (Gl_030798(m, r) < 0) return -1;
    cc = (uint16_t)d[1];
    /* 0x09B1FE beq.b $9b242 */                   if (cc == 0) goto L09B242;
    /* 0x09B200 subq.w #$1, $36(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x36u) - 0x1u);
    wr16(m, a[4] + 0x36u, (uint32_t)cc);
    /* 0x09B204 bmi.w $9b34e */                   if (cc < 0) goto L09B34E;
    /* 0x09B208 clr.w $36(a4) */                  wr16(m, a[4] + 0x36u, 0u);
    /* 0x09B20C move.l #$200, d0 */               d[0] = 0x200u;
    /* 0x09B212 jsr $308b8.l */                   push_long(m, r, 0x09B218u);
    if (Gl_0308B8(m, r) < 0) return -1;
    /* 0x09B218 addq.w #$1, -$4732(a5) */         wr16(m, a[5] - 0x4732u, rd16(m, a[5] - 0x4732u) + 0x1u);
    /* 0x09B21C movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x09B222 subi.l #$100, d2 */               d[2] = d[2] - 0x100u;
    /* 0x09B228 moveq #$10, d3 */                 d[3] = 0x10u;
    /* 0x09B22A moveq #$2, d4 */                  d[4] = 0x2u;
    /* 0x09B22C jsr $3a606.l */                   push_long(m, r, 0x09B232u);
    if (run_state(m, r, 0x03A606u) < 0) return -1;
    cc = a[1];
    /* 0x09B232 beq.b $9b242 */                   if (cc == 0) goto L09B242;
    /* 0x09B234 moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x09B236 move.l d0, $18(a1) */             wr32(m, a[1] + 0x18u, d[0]);
    /* 0x09B23A move.l d0, $1c(a1) */             wr32(m, a[1] + 0x1Cu, d[0]);
    /* 0x09B23E move.l d0, $20(a1) */             wr32(m, a[1] + 0x20u, d[0]);

L09B242:
    /* 0x09B242 cmpi.w #$1, $36(a4) */            cc = (int64_t)(int16_t)rd16(m, a[4] + 0x36u) - (int16_t)0x1u;
    /* 0x09B248 beq.b $9b24c */                   if (cc == 0) goto L09B24C;
    /* 0x09B24A rts */                            a[7] += 4u;
    return 0;

L09B24C:
    /* 0x09B24C moveq #$0, d5 */                  d[5] = 0x0u;
    /* 0x09B24E move.b $38(a4), d5 */             d[5] = (d[5] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x38u));
    /* 0x09B252 addq.b #$8, d5 */                 d[5] = (d[5] & 0xffffff00u) | (uint8_t)(d[5] + 0x8u);
    /* 0x09B254 lsr.b #$4, d5 */                  d[5] = (d[5] & 0xffffff00u) | (uint8_t)((uint8_t)d[5] >> 0x4u);
    /* 0x09B256 move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x09B25A movem.w $48(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x48u + 2u);
    /* 0x09B260 lea.l $c4888.l, a0 */             a[0] = 0xC4888u;
    /* 0x09B266 jsr $2a5d4.l */                   push_long(m, r, 0x09B26Cu);
    if (run_state(m, r, 0x02A5D4u) < 0) return -1;
    /* 0x09B26C movem.w d0-d1, $24(a4) */         wr16(m, a[4] + 0x24u, d[0]);
    wr16(m, a[4] + 0x24u + 2u, d[1]);
    /* 0x09B272 addq.b #$1, $60(a4) */            wr8(m, a[4] + 0x60u, rd8(m, a[4] + 0x60u) + 0x1u);
    /* 0x09B276 andi.b #$7, $60(a4) */            cc = (int8_t)(rd8(m, a[4] + 0x60u) & 0x7u);
    wr8(m, a[4] + 0x60u, (uint32_t)cc);
    /* 0x09B27C bne.b $9b29e */                   if (cc != 0) goto L09B29E;
    /* 0x09B27E jsr $3a936.l */                   push_long(m, r, 0x09B284u);
    if (run_state(m, r, 0x03A936u) < 0) return -1;
    /* 0x09B284 movem.w $24(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u + 2u);
    /* 0x09B28A movem.w $24(a1), d2-d3 */         d[2] = (uint32_t)(int16_t)rd16(m, a[1] + 0x24u);
    d[3] = (uint32_t)(int16_t)rd16(m, a[1] + 0x24u + 2u);
    /* 0x09B290 jsr $a6ea.l */                    push_long(m, r, 0x09B296u);
    if (Gl_00A6EA(m, r) < 0) return -1;
    /* 0x09B296 move.b d0, $61(a4) */             wr8(m, a[4] + 0x61u, d[0]);
    /* 0x09B29A move.w d1, $62(a4) */             wr16(m, a[4] + 0x62u, d[1]);

L09B29E:
    /* 0x09B29E cmpi.w #$98, $26(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x26u) - (int16_t)0x98u;
    /* 0x09B2A4 bge.b $9b2b4 */                   if (cc >= 0) goto L09B2B4;
    /* 0x09B2A6 move.b $61(a4), d2 */             d[2] = (d[2] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x61u));
    /* 0x09B2AA move.w #$300, d1 */               d[1] = set_word(d[1], (uint16_t)(0x300u));
    /* 0x09B2AE jsr $3a9ae.l */                   push_long(m, r, 0x09B2B4u);
    if (Gl_03A9AE(m, r) < 0) return -1;

L09B2B4:
    /* 0x09B2B4 move.w -$5cf0(a5), d0 */          d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] - 0x5CF0u)));
    /* 0x09B2B8 lsl.w #$5, d0 */                  d[0] = set_word(d[0], (uint16_t)(d[0] << 0x5u));
    /* 0x09B2BA addi.w #$100, d0 */               d[0] = set_word(d[0], (uint16_t)(d[0] + 0x100u));
    /* 0x09B2BE move.w $64(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x64u)));
    /* 0x09B2C2 sub.w d0, d3 */                   d[3] = set_word(d[3], (uint16_t)(d[3] - d[0]));
    /* 0x09B2C4 move.w d3, $64(a4) */             cc = (int16_t)(d[3]);
    wr16(m, a[4] + 0x64u, (uint32_t)cc);
    /* 0x09B2C8 bpl.w $9b34c */                   if (cc >= 0) goto L09B34C;
    /* 0x09B2CC move.w #$3c00, $64(a4) */         wr16(m, a[4] + 0x64u, 0x3C00u);
    /* 0x09B2D2 cmpi.w #$68, $62(a4) */           cc = (int64_t)(uint16_t)rd16(m, a[4] + 0x62u) - (uint16_t)0x68u;
    /* 0x09B2D8 bcs.b $9b34c */                   if (cc < 0) goto L09B34C;
    /* 0x09B2DA move.w -$5cf0(a5), d0 */          d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] - 0x5CF0u)));
    /* 0x09B2DE add.w d0, d0 */                   d[0] = set_word(d[0], (uint16_t)(d[0] + d[0]));
    /* 0x09B2E0 add.w d0, d0 */                   d[0] = set_word(d[0], (uint16_t)(d[0] + d[0]));
    /* 0x09B2E2 neg.w d0 */                       d[0] = set_word(d[0], (uint16_t)(0u - d[0]));
    /* 0x09B2E4 addi.w #$10, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x10u));
    /* 0x09B2E8 cmp.w $26(a4), d0 */              cc = (int64_t)(int16_t)d[0] - (int16_t)rd16(m, a[4] + 0x26u);
    /* 0x09B2EC bge.b $9b34c */                   if (cc >= 0) goto L09B34C;
    /* 0x09B2EE move.b $61(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x61u));
    /* 0x09B2F2 move.b $38(a4), d5 */             d[5] = (d[5] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x38u));
    /* 0x09B2F6 sub.b d5, d0 */                   d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[0] - d[5]);
    /* 0x09B2F8 addi.b #$c, d0 */                 d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[0] + 0xCu);
    /* 0x09B2FC cmpi.b #$18, d0 */                cc = (int64_t)(uint8_t)d[0] - (uint8_t)0x18u;
    /* 0x09B300 bhi.b $9b34c */                   if (cc > 0) goto L09B34C;
    /* 0x09B302 addq.b #$8, d5 */                 d[5] = (d[5] & 0xffffff00u) | (uint8_t)(d[5] + 0x8u);
    /* 0x09B304 andi.b #$f0, d5 */                d[5] = (d[5] & 0xffffff00u) | (uint8_t)(d[5] & 0xF0u);
    /* 0x09B308 movem.w $24(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u + 2u);
    /* 0x09B30E move.l $10(a4), d2 */             d[2] = rd32(m, a[4] + 0x10u);
    /* 0x09B312 move.l #$10000, d4 */             d[4] = 0x10000u;
    /* 0x09B318 move.w #$14, d6 */                d[6] = set_word(d[6], (uint16_t)(0x14u));
    /* 0x09B31C move.w #$fff7, d7 */              d[7] = set_word(d[7], (uint16_t)(0xFFF7u));
    /* 0x09B320 lea.l $24(a4), a0 */              a[0] = a[4] + 0x24u;
    /* 0x09B324 jsr $48b8a.l */                   push_long(m, r, 0x09B32Au);
    if (run_state(m, r, 0x048B8Au) < 0) return -1;
    /* 0x09B32A movem.w $24(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u + 2u);
    /* 0x09B330 move.l $10(a4), d2 */             d[2] = rd32(m, a[4] + 0x10u);
    /* 0x09B334 move.l #$10000, d4 */             d[4] = 0x10000u;
    /* 0x09B33A move.w #$14, d6 */                d[6] = set_word(d[6], (uint16_t)(0x14u));
    /* 0x09B33E move.w #$9, d7 */                 d[7] = set_word(d[7], (uint16_t)(0x9u));
    /* 0x09B342 lea.l $24(a4), a0 */              a[0] = a[4] + 0x24u;
    /* 0x09B346 jsr $48b8a.l */                   push_long(m, r, 0x09B34Cu);
    if (run_state(m, r, 0x048B8Au) < 0) return -1;

L09B34C:
    /* 0x09B34C rts */                            a[7] += 4u;
    return 0;

L09B34E:
    /* 0x09B34E move.l #$1000, d0 */              d[0] = 0x1000u;
    /* 0x09B354 jsr $308b8.l */                   push_long(m, r, 0x09B35Au);
    if (Gl_0308B8(m, r) < 0) return -1;
    /* 0x09B35A addq.w #$2, -$4732(a5) */         wr16(m, a[5] - 0x4732u, rd16(m, a[5] - 0x4732u) + 0x2u);
    /* 0x09B35E moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x09B360 move.b $43(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x43u));
    /* 0x09B364 move.w $9b36e(pc, d0.w), d0 */    d[0] = set_word(d[0], (uint16_t)(rd16(m, 0x9B36Eu + (uint32_t)(int16_t)d[0] * 2u)));
    /* 0x09B368 nop */                            (void)0;
    /* 0x09B36A jmp $9b36e(pc, d0.w) */           switch (0x9B36Eu + (int16_t)d[0]) {
    case 0x09B37Eu: goto L09B37E;
    case 0x09B73Cu: goto L09B73C;
    case 0x09B826u: goto L09B826;
    default: return -1;
    }

L09B374:
    /* 0x09B374 jsr $30880.l */                   push_long(m, r, 0x09B37Au);
    if (run_state(m, r, 0x030880u) < 0) return -1;

L09B37A:
    /* 0x09B37A clr.w (a4) */                     wr16(m, a[4], 0u);
    /* 0x09B37C rts */                            a[7] += 4u;
    return 0;

L09B37E:
    /* 0x09B37E lea.l $9b468(pc), a0 */           a[0] = 0x9B468u;
    /* 0x09B382 move.w #$100, d0 */               d[0] = set_word(d[0], (uint16_t)(0x100u));
    /* 0x09B386 jsr $3bbaa.l */                   push_long(m, r, 0x09B38Cu);
    if (run_state(m, r, 0x03BBAAu) < 0) return -1;
    /* 0x09B38C move.w #$1e, $60(a4) */           wr16(m, a[4] + 0x60u, 0x1Eu);
    /* 0x09B392 move.l #$9b39a, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9B39Au);

/* Frame or task entry at 0x09B39A. */
L09B39A:
    /* 0x09B39A subq.w #$1, $60(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x60u) - 0x1u);
    wr16(m, a[4] + 0x60u, (uint32_t)cc);
    /* 0x09B39E bpl.w $9b0cc */                   if (cc >= 0) goto L09B0CC;
    /* 0x09B3A2 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x09B3A8 subi.l #$6000, d0 */              d[0] = d[0] - 0x6000u;
    /* 0x09B3AE movem.l d0-d2, $64(a4) */         wr32(m, a[4] + 0x64u, d[0]);
    wr32(m, a[4] + 0x64u + 4u, d[1]);
    wr32(m, a[4] + 0x64u + 8u, d[2]);
    /* 0x09B3B4 movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x09B3BA addi.l #$6000, d0 */              d[0] = d[0] + 0x6000u;
    /* 0x09B3C0 subi.l #$4f80, d1 */              d[1] = d[1] - 0x4F80u;
    /* 0x09B3C6 movem.l d0-d2, $70(a4) */         wr32(m, a[4] + 0x70u, d[0]);
    wr32(m, a[4] + 0x70u + 4u, d[1]);
    wr32(m, a[4] + 0x70u + 8u, d[2]);
    /* 0x09B3CC lea.l $9b594(pc), a0 */           a[0] = 0x9B594u;
    /* 0x09B3D0 lea.l $64(a4), a2 */              a[2] = a[4] + 0x64u;
    /* 0x09B3D4 move.w #$100, d0 */               d[0] = set_word(d[0], (uint16_t)(0x100u));
    /* 0x09B3D8 jsr $3bbc8.l */                   push_long(m, r, 0x09B3DEu);
    if (run_state(m, r, 0x03BBC8u) < 0) return -1;
    /* 0x09B3DE lea.l $9b650(pc), a0 */           a[0] = 0x9B650u;
    /* 0x09B3E2 lea.l $70(a4), a2 */              a[2] = a[4] + 0x70u;
    /* 0x09B3E6 move.w #$100, d0 */               d[0] = set_word(d[0], (uint16_t)(0x100u));
    /* 0x09B3EA jsr $3bbc8.l */                   push_long(m, r, 0x09B3F0u);
    if (run_state(m, r, 0x03BBC8u) < 0) return -1;
    /* 0x09B3F0 move.w #$50, $60(a4) */           wr16(m, a[4] + 0x60u, 0x50u);
    /* 0x09B3F6 move.l #$9b3fe, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9B3FEu);

/* Frame or task entry at 0x09B3FE. */
L09B3FE:
    /* 0x09B3FE subq.w #$1, $60(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x60u) - 0x1u);
    wr16(m, a[4] + 0x60u, (uint32_t)cc);
    /* 0x09B402 bmi.w $9b37a */                   if (cc < 0) goto L09B37A;
    /* 0x09B406 move.l -$294c(a5), d0 */          d[0] = rd32(m, a[5] - 0x294Cu);
    /* 0x09B40A move.l #$100, d1 */               d[1] = 0x100u;
    /* 0x09B410 addi.l #$ffffff00, $64(a4) */     wr32(m, a[4] + 0x64u, rd32(m, a[4] + 0x64u) + 0xFFFFFF00u);
    /* 0x09B418 add.l d0, $68(a4) */              wr32(m, a[4] + 0x68u, rd32(m, a[4] + 0x68u) + d[0]);
    /* 0x09B41C add.l d1, $6c(a4) */              wr32(m, a[4] + 0x6Cu, rd32(m, a[4] + 0x6Cu) + d[1]);
    /* 0x09B420 addi.l #$cc, $70(a4) */           wr32(m, a[4] + 0x70u, rd32(m, a[4] + 0x70u) + 0xCCu);
    /* 0x09B428 addi.l #$ffffff57, d0 */          d[0] = d[0] + 0xFFFFFF57u;
    /* 0x09B42E add.l d0, $74(a4) */              wr32(m, a[4] + 0x74u, rd32(m, a[4] + 0x74u) + d[0]);
    /* 0x09B432 add.l d1, $78(a4) */              wr32(m, a[4] + 0x78u, rd32(m, a[4] + 0x78u) + d[1]);
    /* 0x09B436 movem.l $6c(a4), d0 */            d[0] = rd32(m, a[4] + 0x6Cu);
    /* 0x09B43C jsr $9b722(pc) */                 push_long(m, r, 0x09B440u);
    if (run_state(m, r, 0x09B722u) < 0) return -1;
    /* 0x09B440 move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x09B444 movem.l $64(a4), d0-d2 */         d[0] = rd32(m, a[4] + 0x64u);
    d[1] = rd32(m, a[4] + 0x64u + 4u);
    d[2] = rd32(m, a[4] + 0x64u + 8u);
    /* 0x09B44A lea.l $c4876.l, a0 */             a[0] = 0xC4876u;
    /* 0x09B450 jsr $29f3a.l */                   push_long(m, r, 0x09B456u);
    if (Gl_029F3A(m, r) < 0) return -1;
    /* 0x09B456 movem.l $70(a4), d0-d2 */         d[0] = rd32(m, a[4] + 0x70u);
    d[1] = rd32(m, a[4] + 0x70u + 4u);
    d[2] = rd32(m, a[4] + 0x70u + 8u);
    /* 0x09B45C lea.l $c4882.l, a0 */             a[0] = 0xC4882u;
    /* 0x09B462 jmp $29f3a.l */                   return Gl_029F3A(m, r);

/* ROM 0x09B722: Compute the signed depth scale for debris. */
L09B722:
    /* 0x09B722 move.l #$18000, d4 */             d[4] = 0x18000u;
    /* 0x09B728 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x09B72A addi.w #$100, d0 */               d[0] = set_word(d[0], (uint16_t)(d[0] + 0x100u));
    /* 0x09B72E divs.w d0, d4 */                  d[4] = divide_word(d[4], d[0], 1);
    /* 0x09B730 neg.w d4 */                       d[4] = set_word(d[4], (uint16_t)(0u - d[4]));
    /* 0x09B732 addi.w #$100, d4 */               cc = (int16_t)(d[4] + 0x100u);
    d[4] = set_word(d[4], (uint16_t)((uint32_t)cc));
    /* 0x09B736 bpl.b $9b73a */                   if (cc >= 0) goto L09B73A;
    /* 0x09B738 moveq #$0, d4 */                  d[4] = 0x0u;

L09B73A:
    /* 0x09B73A rts */                            a[7] += 4u;
    return 0;

L09B73C:
    /* 0x09B73C lea.l $9b468(pc), a0 */           a[0] = 0x9B468u;
    /* 0x09B740 move.w #$101, d0 */               d[0] = set_word(d[0], (uint16_t)(0x101u));
    /* 0x09B744 jsr $3bbaa.l */                   push_long(m, r, 0x09B74Au);
    if (run_state(m, r, 0x03BBAAu) < 0) return -1;
    /* 0x09B74A move.w #$1e, $60(a4) */           wr16(m, a[4] + 0x60u, 0x1Eu);
    /* 0x09B750 move.l #$9b758, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9B758u);

/* Frame or task entry at 0x09B758. */
L09B758:
    /* 0x09B758 subq.w #$1, $60(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x60u) - 0x1u);
    wr16(m, a[4] + 0x60u, (uint32_t)cc);
    /* 0x09B75C bpl.w $9b138 */                   if (cc >= 0) goto L09B138;
    /* 0x09B760 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x09B766 addi.l #$6000, d0 */              d[0] = d[0] + 0x6000u;
    /* 0x09B76C movem.l d0-d2, $64(a4) */         wr32(m, a[4] + 0x64u, d[0]);
    wr32(m, a[4] + 0x64u + 4u, d[1]);
    wr32(m, a[4] + 0x64u + 8u, d[2]);
    /* 0x09B772 movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x09B778 subi.l #$6000, d0 */              d[0] = d[0] - 0x6000u;
    /* 0x09B77E subi.l #$4f80, d1 */              d[1] = d[1] - 0x4F80u;
    /* 0x09B784 movem.l d0-d2, $70(a4) */         wr32(m, a[4] + 0x70u, d[0]);
    wr32(m, a[4] + 0x70u + 4u, d[1]);
    wr32(m, a[4] + 0x70u + 8u, d[2]);
    /* 0x09B78A lea.l $9b594(pc), a0 */           a[0] = 0x9B594u;
    /* 0x09B78E lea.l $64(a4), a2 */              a[2] = a[4] + 0x64u;
    /* 0x09B792 move.w #$101, d0 */               d[0] = set_word(d[0], (uint16_t)(0x101u));
    /* 0x09B796 jsr $3bbc8.l */                   push_long(m, r, 0x09B79Cu);
    if (run_state(m, r, 0x03BBC8u) < 0) return -1;
    /* 0x09B79C lea.l $9b650(pc), a0 */           a[0] = 0x9B650u;
    /* 0x09B7A0 lea.l $70(a4), a2 */              a[2] = a[4] + 0x70u;
    /* 0x09B7A4 move.w #$101, d0 */               d[0] = set_word(d[0], (uint16_t)(0x101u));
    /* 0x09B7A8 jsr $3bbc8.l */                   push_long(m, r, 0x09B7AEu);
    if (run_state(m, r, 0x03BBC8u) < 0) return -1;
    /* 0x09B7AE move.w #$50, $60(a4) */           wr16(m, a[4] + 0x60u, 0x50u);
    /* 0x09B7B4 move.l #$9b7bc, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9B7BCu);

/* Frame or task entry at 0x09B7BC. */
L09B7BC:
    /* 0x09B7BC subq.w #$1, $60(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x60u) - 0x1u);
    wr16(m, a[4] + 0x60u, (uint32_t)cc);
    /* 0x09B7C0 bmi.w $9b37a */                   if (cc < 0) goto L09B37A;
    /* 0x09B7C4 move.l -$294c(a5), d0 */          d[0] = rd32(m, a[5] - 0x294Cu);
    /* 0x09B7C8 move.l #$100, d1 */               d[1] = 0x100u;
    /* 0x09B7CE addi.l #$100, $64(a4) */          wr32(m, a[4] + 0x64u, rd32(m, a[4] + 0x64u) + 0x100u);
    /* 0x09B7D6 add.l d0, $68(a4) */              wr32(m, a[4] + 0x68u, rd32(m, a[4] + 0x68u) + d[0]);
    /* 0x09B7DA add.l d1, $6c(a4) */              wr32(m, a[4] + 0x6Cu, rd32(m, a[4] + 0x6Cu) + d[1]);
    /* 0x09B7DE addi.l #$ffffff34, $70(a4) */     wr32(m, a[4] + 0x70u, rd32(m, a[4] + 0x70u) + 0xFFFFFF34u);
    /* 0x09B7E6 addi.l #$ffffff57, d0 */          d[0] = d[0] + 0xFFFFFF57u;
    /* 0x09B7EC add.l d0, $74(a4) */              wr32(m, a[4] + 0x74u, rd32(m, a[4] + 0x74u) + d[0]);
    /* 0x09B7F0 add.l d1, $78(a4) */              wr32(m, a[4] + 0x78u, rd32(m, a[4] + 0x78u) + d[1]);
    /* 0x09B7F4 movem.l $6c(a4), d0 */            d[0] = rd32(m, a[4] + 0x6Cu);
    /* 0x09B7FA jsr $9b722(pc) */                 push_long(m, r, 0x09B7FEu);
    if (run_state(m, r, 0x09B722u) < 0) return -1;
    /* 0x09B7FE move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x09B802 movem.l $64(a4), d0-d2 */         d[0] = rd32(m, a[4] + 0x64u);
    d[1] = rd32(m, a[4] + 0x64u + 4u);
    d[2] = rd32(m, a[4] + 0x64u + 8u);
    /* 0x09B808 lea.l $c4876.l, a0 */             a[0] = 0xC4876u;
    /* 0x09B80E jsr $29f3a.l */                   push_long(m, r, 0x09B814u);
    if (Gl_029F3A(m, r) < 0) return -1;
    /* 0x09B814 movem.l $70(a4), d0-d2 */         d[0] = rd32(m, a[4] + 0x70u);
    d[1] = rd32(m, a[4] + 0x70u + 4u);
    d[2] = rd32(m, a[4] + 0x70u + 8u);
    /* 0x09B81A lea.l $c487c.l, a0 */             a[0] = 0xC487Cu;
    /* 0x09B820 jmp $29f3a.l */                   return Gl_029F3A(m, r);

L09B826:
    /* 0x09B826 lea.l $9b506(pc), a0 */           a[0] = 0x9B506u;
    /* 0x09B82A move.w #$100, d0 */               d[0] = set_word(d[0], (uint16_t)(0x100u));
    /* 0x09B82E jsr $3bbaa.l */                   push_long(m, r, 0x09B834u);
    if (run_state(m, r, 0x03BBAAu) < 0) return -1;
    /* 0x09B834 move.w #$1e, $60(a4) */           wr16(m, a[4] + 0x60u, 0x1Eu);
    /* 0x09B83A move.l #$9b842, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9B842u);

/* Frame or task entry at 0x09B842. */
L09B842:
    /* 0x09B842 subq.w #$1, $60(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x60u) - 0x1u);
    wr16(m, a[4] + 0x60u, (uint32_t)cc);
    /* 0x09B846 bpl.w $9b1a4 */                   if (cc >= 0) goto L09B1A4;
    /* 0x09B84A movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x09B850 subi.l #$6000, d0 */              d[0] = d[0] - 0x6000u;
    /* 0x09B856 movem.l d0-d2, $64(a4) */         wr32(m, a[4] + 0x64u, d[0]);
    wr32(m, a[4] + 0x64u + 4u, d[1]);
    wr32(m, a[4] + 0x64u + 8u, d[2]);
    /* 0x09B85C lea.l $9b594(pc), a0 */           a[0] = 0x9B594u;
    /* 0x09B860 lea.l $64(a4), a2 */              a[2] = a[4] + 0x64u;
    /* 0x09B864 move.w #$100, d0 */               d[0] = set_word(d[0], (uint16_t)(0x100u));
    /* 0x09B868 jsr $3bbc8.l */                   push_long(m, r, 0x09B86Eu);
    if (run_state(m, r, 0x03BBC8u) < 0) return -1;
    /* 0x09B86E move.w #$50, $60(a4) */           wr16(m, a[4] + 0x60u, 0x50u);
    /* 0x09B874 move.l #$9b87c, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9B87Cu);

/* Frame or task entry at 0x09B87C. */
L09B87C:
    /* 0x09B87C subq.w #$1, $60(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x60u) - 0x1u);
    wr16(m, a[4] + 0x60u, (uint32_t)cc);
    /* 0x09B880 bmi.w $9b37a */                   if (cc < 0) goto L09B37A;
    /* 0x09B884 move.l -$294c(a5), d0 */          d[0] = rd32(m, a[5] - 0x294Cu);
    /* 0x09B888 move.l #$100, d1 */               d[1] = 0x100u;
    /* 0x09B88E addi.l #$ffffff00, $64(a4) */     wr32(m, a[4] + 0x64u, rd32(m, a[4] + 0x64u) + 0xFFFFFF00u);
    /* 0x09B896 add.l d0, $68(a4) */              wr32(m, a[4] + 0x68u, rd32(m, a[4] + 0x68u) + d[0]);
    /* 0x09B89A add.l d1, $6c(a4) */              wr32(m, a[4] + 0x6Cu, rd32(m, a[4] + 0x6Cu) + d[1]);
    /* 0x09B89E movem.l $6c(a4), d0 */            d[0] = rd32(m, a[4] + 0x6Cu);
    /* 0x09B8A4 jsr $9b722(pc) */                 push_long(m, r, 0x09B8A8u);
    if (run_state(m, r, 0x09B722u) < 0) return -1;
    /* 0x09B8A8 move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x09B8AC movem.l $64(a4), d0-d2 */         d[0] = rd32(m, a[4] + 0x64u);
    d[1] = rd32(m, a[4] + 0x64u + 4u);
    d[2] = rd32(m, a[4] + 0x64u + 8u);
    /* 0x09B8B2 lea.l $c4876.l, a0 */             a[0] = 0xC4876u;
    /* 0x09B8B8 jmp $29f3a.l */                   return Gl_029F3A(m, r);

/* Frame or task entry at 0x09B8BE. */
L09B8BE:
    /* 0x09B8BE move.w #$98, $46(a4) */           wr16(m, a[4] + 0x46u, 0x98u);
    /* 0x09B8C4 moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x09B8C6 move.b $43(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x43u));
    /* 0x09B8CA jsr $a454.l */                    push_long(m, r, 0x09B8D0u);
    if (Gl_00A454(m, r) < 0) return -1;
    /* 0x09B8D0 muls.w #$700, d0 */               d[0] = (uint32_t)((int32_t)(int16_t)d[0] * (int32_t)(int16_t)0x700u);
    /* 0x09B8D4 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x09B8D6 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x09B8D8 addi.l #$aa000, d0 */             d[0] = d[0] + 0xAA000u;
    /* 0x09B8DE move.l d0, $8(a4) */              wr32(m, a[4] + 0x8u, d[0]);
    /* 0x09B8E2 moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x09B8E4 move.b $43(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x43u));
    /* 0x09B8E8 jsr $a3f6.l */                    push_long(m, r, 0x09B8EEu);
    if (Gl_00A3F6(m, r) < 0) return -1;
    /* 0x09B8EE muls.w #$760, d0 */               d[0] = (uint32_t)((int32_t)(int16_t)d[0] * (int32_t)(int16_t)0x760u);
    /* 0x09B8F2 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x09B8F4 move.l d0, $10(a4) */             wr32(m, a[4] + 0x10u, d[0]);
    /* 0x09B8F8 move.w #$c8, d0 */                d[0] = set_word(d[0], (uint16_t)(0xC8u));
    /* 0x09B8FC move.w $11(a4), d1 */             d[1] = set_word(d[1], (uint16_t)(rd16(m, a[4] + 0x11u)));
    /* 0x09B900 addi.w #$100, d1 */               d[1] = set_word(d[1], (uint16_t)(d[1] + 0x100u));
    /* 0x09B904 muls.w d1, d0 */                  d[0] = (uint32_t)((int32_t)(int16_t)d[0] * (int32_t)(int16_t)d[1]);
    /* 0x09B906 move.l d0, $c(a4) */              wr32(m, a[4] + 0xCu, d[0]);
    /* 0x09B90A move.l #$21500, d0 */             d[0] = 0x21500u;
    /* 0x09B910 move.l #$c48ca, $60(a4) */        wr32(m, a[4] + 0x60u, 0xC48CAu);
    /* 0x09B918 cmpi.l #$32a00, $10(a4) */        cc = (int64_t)(int32_t)rd32(m, a[4] + 0x10u) - (int32_t)0x32A00u;
    /* 0x09B920 blt.b $9b930 */                   if (cc < 0) goto L09B930;
    /* 0x09B922 move.l #$42a00, d0 */             d[0] = 0x42A00u;
    /* 0x09B928 move.l #$c48d8, $60(a4) */        wr32(m, a[4] + 0x60u, 0xC48D8u);

L09B930:
    /* 0x09B930 move.w $11(a4), d1 */             d[1] = set_word(d[1], (uint16_t)(rd16(m, a[4] + 0x11u)));
    /* 0x09B934 addi.w #$100, d1 */               d[1] = set_word(d[1], (uint16_t)(d[1] + 0x100u));
    /* 0x09B938 divs.w d1, d0 */                  d[0] = divide_word(d[0], d[1], 1);
    /* 0x09B93A neg.w d0 */                       d[0] = set_word(d[0], (uint16_t)(0u - d[0]));
    /* 0x09B93C addi.w #$100, d0 */               cc = (int16_t)(d[0] + 0x100u);
    d[0] = set_word(d[0], (uint16_t)((uint32_t)cc));
    /* 0x09B940 bpl.b $9b944 */                   if (cc >= 0) goto L09B944;
    /* 0x09B942 moveq #$0, d0 */                  d[0] = 0x0u;

L09B944:
    /* 0x09B944 move.w d0, $44(a4) */             wr16(m, a[4] + 0x44u, d[0]);
    /* 0x09B948 move.l #$9b950, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9B950u);

/* Frame or task entry at 0x09B950. */
L09B950:
    /* 0x09B950 cmpi.l #$32000, -$3d04(a5) */     cc = (int64_t)(int32_t)rd32(m, a[5] - 0x3D04u) - (int32_t)0x32000u;
    /* 0x09B958 ble.b $9b98a */                   if (cc <= 0) goto L09B98A;
    /* 0x09B95A move.l -$294c(a5), d0 */          d[0] = rd32(m, a[5] - 0x294Cu);
    /* 0x09B95E add.l d0, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[0]);
    /* 0x09B962 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x09B968 sub.l -$3d04(a5), d0 */           d[0] = d[0] - rd32(m, a[5] - 0x3D04u);
    /* 0x09B96C movea.l $60(a4), a0 */            a[0] = rd32(m, a[4] + 0x60u);
    /* 0x09B970 move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x09B974 move.w $44(a4), d4 */             d[4] = set_word(d[4], (uint16_t)(rd16(m, a[4] + 0x44u)));
    /* 0x09B978 jsr $29f96.l */                   push_long(m, r, 0x09B97Eu);
    if (Gl_029F96(m, r) < 0) return -1;
    /* 0x09B97E addi.w #$c8, d1 */                d[1] = set_word(d[1], (uint16_t)(d[1] + 0xC8u));
    /* 0x09B982 cmpi.w #$190, d1 */               cc = (int64_t)(uint16_t)d[1] - (uint16_t)0x190u;
    /* 0x09B986 bhi.b $9b98a */                   if (cc > 0) goto L09B98A;
    /* 0x09B988 rts */                            a[7] += 4u;
    return 0;

L09B98A:
    /* 0x09B98A clr.w (a4) */                     wr16(m, a[4], 0u);
    /* 0x09B98C rts */                            a[7] += 4u;
    return 0;

/* Palette task. Each 0014F2 yields with the next PC on the stack. */
L09B9A6:
    /* 0x09B9A6 moveq #$0, d1 */                  d[1] = 0x0u;
    /* 0x09B9A8 lea.l $9b98e(pc), a0 */           a[0] = 0x9B98Eu;
    /* 0x09B9AC move.w #$7864, d0 */              d[0] = set_word(d[0], (uint16_t)(0x7864u));
    /* 0x09B9B0 moveq #$5, d7 */                  d[7] = 0x5u;

L09B9B2:
    /* 0x09B9B2 jsr $2c50.w */                    push_long(m, r, 0x09B9B6u);
    if (Gl_002C50(m, r) < 0) return -1;
    /* 0x09B9B6 move.w #$1, -(a7) */              push_word(m, r, 0x1u);
    /* 0x09B9BA jsr $14f2.l */                    push_long(m, r, 0x09B9C0u);
    return Gl_0014F2(m, r);

/* Frame or task entry at 0x09B9C0. */
L09B9C0:
    /* 0x09B9C0 addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x09B9C2 addq.l #$2, a0 */                 a[0] = a[0] + 0x2u;
    /* 0x09B9C4 addi.w #$80, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x80u));
    /* 0x09B9C8 dbra d7, $9b9b2 */                d[7] = set_word(d[7], (uint16_t)(d[7] - 1u));
    if ((uint16_t)d[7] != 0xffffu) goto L09B9B2;
    /* 0x09B9CC lea.l $9b99a(pc), a0 */           a[0] = 0x9B99Au;
    /* 0x09B9D0 move.w #$7c64, d0 */              d[0] = set_word(d[0], (uint16_t)(0x7C64u));
    /* 0x09B9D4 moveq #$5, d7 */                  d[7] = 0x5u;

L09B9D6:
    /* 0x09B9D6 jsr $2c50.w */                    push_long(m, r, 0x09B9DAu);
    if (Gl_002C50(m, r) < 0) return -1;
    /* 0x09B9DA move.w #$1, -(a7) */              push_word(m, r, 0x1u);
    /* 0x09B9DE jsr $14f2.l */                    push_long(m, r, 0x09B9E4u);
    return Gl_0014F2(m, r);

/* Frame or task entry at 0x09B9E4. */
L09B9E4:
    /* 0x09B9E4 addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x09B9E6 addq.l #$2, a0 */                 a[0] = a[0] + 0x2u;
    /* 0x09B9E8 addi.w #$80, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x80u));
    /* 0x09B9EC dbra d7, $9b9d6 */                d[7] = set_word(d[7], (uint16_t)(d[7] - 1u));
    if ((uint16_t)d[7] != 0xffffu) goto L09B9D6;
    /* 0x09B9F0 moveq #$e, d1 */                  d[1] = 0xEu;
    /* 0x09B9F2 move.w #$6804, d0 */              d[0] = set_word(d[0], (uint16_t)(0x6804u));
    /* 0x09B9F6 moveq #$7, d7 */                  d[7] = 0x7u;
    /* 0x09B9F8 move.w #$80, d6 */                d[6] = set_word(d[6], (uint16_t)(0x80u));

L09B9FC:
    /* 0x09B9FC move.w d6, d2 */                  d[2] = set_word(d[2], (uint16_t)(d[6]));
    /* 0x09B9FE lea.l $10ee4.l, a0 */             a[0] = 0x10EE4u;
    /* 0x09BA04 jsr $2d74.w */                    push_long(m, r, 0x09BA08u);
    if (Gl_002D74(m, r) < 0) return -1;
    /* 0x09BA08 move.w #$40, d2 */                d[2] = set_word(d[2], (uint16_t)(0x40u));
    /* 0x09BA0C lea.l $1370c.l, a0 */             a[0] = 0x1370Cu;
    /* 0x09BA12 jsr $2cca.w */                    push_long(m, r, 0x09BA16u);
    if (Gl_002CCA(m, r) < 0) return -1;
    /* 0x09BA16 addi.w #$40, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x40u));
    /* 0x09BA1A move.w #$1, -(a7) */              push_word(m, r, 0x1u);
    /* 0x09BA1E jsr $14f2.l */                    push_long(m, r, 0x09BA24u);
    return Gl_0014F2(m, r);

/* Frame or task entry at 0x09BA24. */
L09BA24:
    /* 0x09BA24 addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x09BA26 move.w d6, d2 */                  d[2] = set_word(d[2], (uint16_t)(d[6]));
    /* 0x09BA28 lea.l $10f02.l, a0 */             a[0] = 0x10F02u;
    /* 0x09BA2E jsr $2d74.w */                    push_long(m, r, 0x09BA32u);
    if (Gl_002D74(m, r) < 0) return -1;
    /* 0x09BA32 move.w #$40, d2 */                d[2] = set_word(d[2], (uint16_t)(0x40u));
    /* 0x09BA36 lea.l $1370c.l, a0 */             a[0] = 0x1370Cu;
    /* 0x09BA3C jsr $2cca.w */                    push_long(m, r, 0x09BA40u);
    if (Gl_002CCA(m, r) < 0) return -1;
    /* 0x09BA40 addi.w #$40, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x40u));
    /* 0x09BA44 move.w #$1, -(a7) */              push_word(m, r, 0x1u);
    /* 0x09BA48 jsr $14f2.l */                    push_long(m, r, 0x09BA4Eu);
    return Gl_0014F2(m, r);

/* Frame or task entry at 0x09BA4E. */
L09BA4E:
    /* 0x09BA4E addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x09BA50 subi.w #$10, d6 */                d[6] = set_word(d[6], (uint16_t)(d[6] - 0x10u));
    /* 0x09BA54 dbra d7, $9b9fc */                d[7] = set_word(d[7], (uint16_t)(d[7] - 1u));
    if ((uint16_t)d[7] != 0xffffu) goto L09B9FC;
    /* 0x09BA58 moveq #$e, d1 */                  d[1] = 0xEu;
    /* 0x09BA5A move.w #$6c04, d0 */              d[0] = set_word(d[0], (uint16_t)(0x6C04u));
    /* 0x09BA5E moveq #$7, d7 */                  d[7] = 0x7u;
    /* 0x09BA60 move.w #$80, d6 */                d[6] = set_word(d[6], (uint16_t)(0x80u));

L09BA64:
    /* 0x09BA64 move.w d6, d2 */                  d[2] = set_word(d[2], (uint16_t)(d[6]));
    /* 0x09BA66 lea.l $10f22.l, a0 */             a[0] = 0x10F22u;
    /* 0x09BA6C jsr $2d74.w */                    push_long(m, r, 0x09BA70u);
    if (Gl_002D74(m, r) < 0) return -1;
    /* 0x09BA70 move.w #$40, d2 */                d[2] = set_word(d[2], (uint16_t)(0x40u));
    /* 0x09BA74 lea.l $1370c.l, a0 */             a[0] = 0x1370Cu;
    /* 0x09BA7A jsr $2cca.w */                    push_long(m, r, 0x09BA7Eu);
    if (Gl_002CCA(m, r) < 0) return -1;
    /* 0x09BA7E addi.w #$40, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x40u));
    /* 0x09BA82 move.w #$1, -(a7) */              push_word(m, r, 0x1u);
    /* 0x09BA86 jsr $14f2.l */                    push_long(m, r, 0x09BA8Cu);
    return Gl_0014F2(m, r);

/* Frame or task entry at 0x09BA8C. */
L09BA8C:
    /* 0x09BA8C addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x09BA8E move.w d6, d2 */                  d[2] = set_word(d[2], (uint16_t)(d[6]));
    /* 0x09BA90 lea.l $10f02.l, a0 */             a[0] = 0x10F02u;
    /* 0x09BA96 jsr $2d74.w */                    push_long(m, r, 0x09BA9Au);
    if (Gl_002D74(m, r) < 0) return -1;
    /* 0x09BA9A move.w #$40, d2 */                d[2] = set_word(d[2], (uint16_t)(0x40u));
    /* 0x09BA9E lea.l $1370c.l, a0 */             a[0] = 0x1370Cu;
    /* 0x09BAA4 jsr $2cca.w */                    push_long(m, r, 0x09BAA8u);
    if (Gl_002CCA(m, r) < 0) return -1;
    /* 0x09BAA8 addi.w #$40, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x40u));
    /* 0x09BAAC move.w #$1, -(a7) */              push_word(m, r, 0x1u);
    /* 0x09BAB0 jsr $14f2.l */                    push_long(m, r, 0x09BAB6u);
    return Gl_0014F2(m, r);

/* Frame or task entry at 0x09BAB6. */
L09BAB6:
    /* 0x09BAB6 addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x09BAB8 subi.w #$10, d6 */                d[6] = set_word(d[6], (uint16_t)(d[6] - 0x10u));
    /* 0x09BABC dbra d7, $9ba64 */                d[7] = set_word(d[7], (uint16_t)(d[7] - 1u));
    if ((uint16_t)d[7] != 0xffffu) goto L09BA64;
    /* 0x09BAC0 jsr $16d0.l */                    push_long(m, r, 0x09BAC6u);
    return finish_task(m, r);

/* Select the spawn list for this variant. */
L09BAC6:
    /* 0x09BAC6 moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x09BAC8 move.b $43(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x43u));
    /* 0x09BACC cmpi.b #$ff, d0 */                cc = (int64_t)(int8_t)d[0] - (int8_t)0xFFu;
    /* 0x09BAD0 beq.w $9bc28 */                   if (cc == 0) goto L09BC28;
    /* 0x09BAD4 movea.l $9bb36(pc, d0.w), a3 */   a[3] = rd32(m, 0x9BB36u + (uint32_t)(int16_t)d[0] * 4u);
    /* 0x09BAD8 nop */                            (void)0;
    /* 0x09BADA move.w (a3)+, $64(a4) */          wr16(m, a[4] + 0x64u, rd16(m, a[3]));
    a[3] += 2u;
    /* 0x09BADE move.l a3, $60(a4) */             wr32(m, a[4] + 0x60u, a[3]);

/* Resume the spawn list at the saved cursor. */
L09BAE2:
    /* 0x09BAE2 movea.l $60(a4), a3 */            a[3] = rd32(m, a[4] + 0x60u);
    /* 0x09BAE6 move.w (a3)+, d4 */               cc = (int16_t)(rd16(m, a[3]));
    d[4] = set_word(d[4], (uint16_t)((uint32_t)cc));
    a[3] += 2u;
    /* 0x09BAE8 bmi.b $9bb32 */                   if (cc < 0) goto L09BB32;
    /* 0x09BAEA andi.l #$ff, d4 */                d[4] = d[4] & 0xFFu;
    /* 0x09BAF0 move.w (a3)+, d1 */               d[1] = set_word(d[1], (uint16_t)(rd16(m, a[3])));
    a[3] += 2u;
    /* 0x09BAF2 move.w (a3)+, d6 */               d[6] = set_word(d[6], (uint16_t)(rd16(m, a[3])));
    a[3] += 2u;
    /* 0x09BAF4 move.w d6, d2 */                  d[2] = set_word(d[2], (uint16_t)(d[6]));
    /* 0x09BAF6 ext.l d2 */                       d[2] = (uint32_t)(int16_t)d[2];
    /* 0x09BAF8 asl.l #$8, d2 */                  d[2] = d[2] << 0x8u;
    /* 0x09BAFA addi.w #$100, d6 */               d[6] = set_word(d[6], (uint16_t)(d[6] + 0x100u));
    /* 0x09BAFE muls.w d6, d1 */                  d[1] = (uint32_t)((int32_t)(int16_t)d[1] * (int32_t)(int16_t)d[6]);
    /* 0x09BB00 move.w #$ff80, d0 */              d[0] = set_word(d[0], (uint16_t)(0xFF80u));
    /* 0x09BB04 muls.w d6, d0 */                  d[0] = (uint32_t)((int32_t)(int16_t)d[0] * (int32_t)(int16_t)d[6]);
    /* 0x09BB06 move.l a3, $60(a4) */             wr32(m, a[4] + 0x60u, a[3]);
    /* 0x09BB0A move.w #$2f, d3 */                d[3] = set_word(d[3], (uint16_t)(0x2Fu));
    /* 0x09BB0E jsr $3a3b8.l */                   push_long(m, r, 0x09BB14u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;
    /* 0x09BB14 move.w $64(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x64u)));
    /* 0x09BB18 cmpi.l #$3a000, -$3d04(a5) */     cc = (int64_t)(int32_t)rd32(m, a[5] - 0x3D04u) - (int32_t)0x3A000u;
    /* 0x09BB20 ble.b $9bb24 */                   if (cc <= 0) goto L09BB24;
    /* 0x09BB22 lsr.w #$3, d0 */                  d[0] = set_word(d[0], (uint16_t)((uint16_t)d[0] >> 0x3u));

L09BB24:
    /* 0x09BB24 move.w d0, $34(a4) */             wr16(m, a[4] + 0x34u, d[0]);
    /* 0x09BB28 move.l #$9bae2, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9BAE2u);
    /* 0x09BB30 rts */                            a[7] += 4u;
    return 0;

L09BB32:
    /* 0x09BB32 clr.w (a4) */                     wr16(m, a[4], 0u);
    /* 0x09BB34 rts */                            a[7] += 4u;
    return 0;

L09BC28:
    /* 0x09BC28 move.l #$9b9a6, -(a7) */          push_long(m, r, 0x9B9A6u);
    /* 0x09BC2E move.w #$1, -(a7) */              push_word(m, r, 0x1u);
    /* 0x09BC32 jsr $16aa.l */                    push_long(m, r, 0x09BC38u);
    if (Gl_0016AA(m, r) < 0) return -1;
    /* 0x09BC38 addq.l #$6, a7 */                 a[7] = a[7] + 0x6u;
    /* 0x09BC3A sf.b $6914(a5) */                 wr8(m, a[5] + 0x6914u, 0u);
    /* 0x09BC3E sf.b $6915(a5) */                 wr8(m, a[5] + 0x6915u, 0u);
    /* 0x09BC42 move.b #$2, $6916(a5) */          wr8(m, a[5] + 0x6916u, 0x2u);
    /* 0x09BC48 moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x09BC4A moveq #$0, d1 */                  d[1] = 0x0u;
    /* 0x09BC4C move.l #$120000, d2 */            d[2] = 0x120000u;
    /* 0x09BC52 move.l #$4040403, d4 */           d[4] = 0x4040403u;
    /* 0x09BC58 move.w #$2f, d3 */                d[3] = set_word(d[3], (uint16_t)(0x2Fu));
    /* 0x09BC5C jsr $3a3b8.l */                   push_long(m, r, 0x09BC62u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;
    /* 0x09BC62 move.l #$fff90000, d0 */          d[0] = 0xFFF90000u;
    /* 0x09BC68 move.l #$fffa0000, d1 */          d[1] = 0xFFFA0000u;
    /* 0x09BC6E move.l #$1e0000, d2 */            d[2] = 0x1E0000u;
    /* 0x09BC74 move.l #$2020303, d4 */           d[4] = 0x2020303u;
    /* 0x09BC7A move.w #$2f, d3 */                d[3] = set_word(d[3], (uint16_t)(0x2Fu));
    /* 0x09BC7E jsr $3a3b8.l */                   push_long(m, r, 0x09BC84u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;
    /* 0x09BC84 move.l #$9bc8e, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9BC8Eu);
    /* 0x09BC8C rts */                            a[7] += 4u;
    return 0;

/* Frame or task entry at 0x09BC8E. */
L09BC8E:
    /* 0x09BC8E move.l #$80000, d0 */             d[0] = 0x80000u;
    /* 0x09BC94 move.l #$40000, d1 */             d[1] = 0x40000u;
    /* 0x09BC9A move.l #$1e0000, d2 */            d[2] = 0x1E0000u;
    /* 0x09BCA0 move.l #$2020303, d4 */           d[4] = 0x2020303u;
    /* 0x09BCA6 move.w #$2f, d3 */                d[3] = set_word(d[3], (uint16_t)(0x2Fu));
    /* 0x09BCAA jsr $3a3b8.l */                   push_long(m, r, 0x09BCB0u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;
    /* 0x09BCB0 move.l #$9bcba, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9BCBAu);
    /* 0x09BCB8 rts */                            a[7] += 4u;
    return 0;

/* Frame or task entry at 0x09BCBA. */
L09BCBA:
    /* 0x09BCBA moveq #$4, d4 */                  d[4] = 0x4u;
    /* 0x09BCBC move.w #$2f, d3 */                d[3] = set_word(d[3], (uint16_t)(0x2Fu));
    /* 0x09BCC0 jsr $3a3b8.l */                   push_long(m, r, 0x09BCC6u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;
    /* 0x09BCC6 moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x09BCC8 move.l d0, $6908(a5) */           wr32(m, a[5] + 0x6908u, d[0]);
    /* 0x09BCCC move.l d0, $690c(a5) */           wr32(m, a[5] + 0x690Cu, d[0]);
    /* 0x09BCD0 move.l #$9bcd8, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9BCD8u);

/* Frame or task entry at 0x09BCD8. */
L09BCD8:
    /* 0x09BCD8 cmpi.l #$fffe0000, -$3d04(a5) */  cc = (int64_t)(int32_t)rd32(m, a[5] - 0x3D04u) - (int32_t)0xFFFE0000u;
    /* 0x09BCE0 bge.w $9be84 */                   if (cc >= 0) goto L09BE84;

L09BCE4:
    /* 0x09BCE4 move.l #$9bcf0, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9BCF0u);
    /* 0x09BCEC bra.w $9be84 */                   goto L09BE84;

/* Frame or task entry at 0x09BCF0. */
L09BCF0:
    /* 0x09BCF0 move.l #$fff97800, d0 */          d[0] = 0xFFF97800u;
    /* 0x09BCF6 move.l #$169000, d1 */            d[1] = 0x169000u;
    /* 0x09BCFC move.l #$120000, d2 */            d[2] = 0x120000u;
    /* 0x09BD02 move.l #$1860002, d4 */           d[4] = 0x1860002u;
    /* 0x09BD08 move.w #$2f, d3 */                d[3] = set_word(d[3], (uint16_t)(0x2Fu));
    /* 0x09BD0C jsr $3a3b8.l */                   push_long(m, r, 0x09BD12u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;
    cc = a[1];
    /* 0x09BD12 beq.b $9bce4 */                   if (cc == 0) goto L09BCE4;
    /* 0x09BD14 move.l #$fff97800, d0 */          d[0] = 0xFFF97800u;
    /* 0x09BD1A move.l #$169000, d1 */            d[1] = 0x169000u;
    /* 0x09BD20 move.l #$130000, d2 */            d[2] = 0x130000u;
    /* 0x09BD26 move.l #$3030303, d4 */           d[4] = 0x3030303u;
    /* 0x09BD2C move.w #$2f, d3 */                d[3] = set_word(d[3], (uint16_t)(0x2Fu));
    /* 0x09BD30 jsr $3a3b8.l */                   push_long(m, r, 0x09BD36u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;

L09BD36:
    /* 0x09BD36 move.l #$9bd42, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9BD42u);
    /* 0x09BD3E bra.w $9be84 */                   goto L09BE84;

/* Frame or task entry at 0x09BD42. */
L09BD42:
    /* 0x09BD42 move.l #$fff5e000, d0 */          d[0] = 0xFFF5E000u;
    /* 0x09BD48 move.l #$15f000, d1 */            d[1] = 0x15F000u;
    /* 0x09BD4E move.l #$1a0000, d2 */            d[2] = 0x1A0000u;
    /* 0x09BD54 move.l #$10e0002, d4 */           d[4] = 0x10E0002u;
    /* 0x09BD5A move.w #$2f, d3 */                d[3] = set_word(d[3], (uint16_t)(0x2Fu));
    /* 0x09BD5E jsr $3a3b8.l */                   push_long(m, r, 0x09BD64u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;
    cc = a[1];
    /* 0x09BD64 beq.b $9bd36 */                   if (cc == 0) goto L09BD36;

L09BD66:
    /* 0x09BD66 move.l #$9bd72, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9BD72u);
    /* 0x09BD6E bra.w $9be84 */                   goto L09BE84;

/* Frame or task entry at 0x09BD72. */
L09BD72:
    /* 0x09BD72 move.l #$fffba000, d0 */          d[0] = 0xFFFBA000u;
    /* 0x09BD78 move.l #$1a4000, d1 */            d[1] = 0x1A4000u;
    /* 0x09BD7E move.l #$220000, d2 */            d[2] = 0x220000u;
    /* 0x09BD84 move.l #$d20002, d4 */            d[4] = 0xD20002u;
    /* 0x09BD8A move.w #$2f, d3 */                d[3] = set_word(d[3], (uint16_t)(0x2Fu));
    /* 0x09BD8E jsr $3a3b8.l */                   push_long(m, r, 0x09BD94u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;
    cc = a[1];
    /* 0x09BD94 beq.b $9bd66 */                   if (cc == 0) goto L09BD66;
    /* 0x09BD96 move.l #$9bda2, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9BDA2u);
    /* 0x09BD9E bra.w $9be84 */                   goto L09BE84;

/* Frame or task entry at 0x09BDA2. */
L09BDA2:
    /* 0x09BDA2 move.l #$fffd0800, d0 */          d[0] = 0xFFFD0800u;
    /* 0x09BDA8 move.l #$143000, d1 */            d[1] = 0x143000u;
    /* 0x09BDAE move.l #$150100, d2 */            d[2] = 0x150100u;
    /* 0x09BDB4 move.l #$4040403, d4 */           d[4] = 0x4040403u;
    /* 0x09BDBA move.w #$2f, d3 */                d[3] = set_word(d[3], (uint16_t)(0x2Fu));
    /* 0x09BDBE jsr $3a3b8.l */                   push_long(m, r, 0x09BDC4u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;
    /* 0x09BDC4 move.l #$9bdd0, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9BDD0u);
    /* 0x09BDCC bra.w $9be84 */                   goto L09BE84;

/* Frame or task entry at 0x09BDD0. */
L09BDD0:
    /* 0x09BDD0 move.l #$fff5e800, d0 */          d[0] = 0xFFF5E800u;
    /* 0x09BDD6 move.l #$10a000, d1 */            d[1] = 0x10A000u;
    /* 0x09BDDC move.l #$150200, d2 */            d[2] = 0x150200u;
    /* 0x09BDE2 move.l #$4040403, d4 */           d[4] = 0x4040403u;
    /* 0x09BDE8 move.w #$2f, d3 */                d[3] = set_word(d[3], (uint16_t)(0x2Fu));
    /* 0x09BDEC jsr $3a3b8.l */                   push_long(m, r, 0x09BDF2u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;
    /* 0x09BDF2 st.b $6914(a5) */                 wr8(m, a[5] + 0x6914u, 0xffu);
    /* 0x09BDF6 move.w #$b4, $66(a4) */           wr16(m, a[4] + 0x66u, 0xB4u);
    /* 0x09BDFC move.l #$9be04, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9BE04u);

/* Frame or task entry at 0x09BE04. */
L09BE04:
    /* 0x09BE04 subq.w #$1, $66(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x66u) - 0x1u);
    wr16(m, a[4] + 0x66u, (uint32_t)cc);
    /* 0x09BE08 bmi.b $9be36 */                   if (cc < 0) goto L09BE36;
    /* 0x09BE0A move.l #$400, d0 */               d[0] = 0x400u;
    /* 0x09BE10 move.l $6908(a5), d1 */           d[1] = rd32(m, a[5] + 0x6908u);
    /* 0x09BE14 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x09BE16 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x09BE18 add.l d0, d1 */                   d[1] = d[1] + d[0];
    /* 0x09BE1A move.l d1, $6908(a5) */           wr32(m, a[5] + 0x6908u, d[1]);
    /* 0x09BE1E move.l #$ffffec00, d0 */          d[0] = 0xFFFFEC00u;
    /* 0x09BE24 move.l $690c(a5), d1 */           d[1] = rd32(m, a[5] + 0x690Cu);
    /* 0x09BE28 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x09BE2A asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x09BE2C add.l d0, d1 */                   d[1] = d[1] + d[0];
    /* 0x09BE2E move.l d1, $690c(a5) */           wr32(m, a[5] + 0x690Cu, d[1]);
    /* 0x09BE32 bra.w $9be84 */                   goto L09BE84;

L09BE36:
    /* 0x09BE36 move.b #$1, $6915(a5) */          wr8(m, a[5] + 0x6915u, 0x1u);
    /* 0x09BE3C moveq #$5, d4 */                  d[4] = 0x5u;
    /* 0x09BE3E move.w #$2f, d3 */                d[3] = set_word(d[3], (uint16_t)(0x2Fu));
    /* 0x09BE42 jsr $3a3b8.l */                   push_long(m, r, 0x09BE48u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;
    /* 0x09BE48 move.l #$9be50, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9BE50u);

/* Frame or task entry at 0x09BE50. */
L09BE50:
    /* 0x09BE50 moveq #$8, d2 */                  d[2] = 0x8u;
    /* 0x09BE52 move.l $6908(a5), d1 */           d[1] = rd32(m, a[5] + 0x6908u);
    /* 0x09BE56 move.l d1, d0 */                  d[0] = d[1];
    /* 0x09BE58 asr.l d2, d0 */                   d[0] = shift_right(d[0], d[2]);
    /* 0x09BE5A sub.l d0, d1 */                   d[1] = d[1] - d[0];
    /* 0x09BE5C move.l d1, $6908(a5) */           wr32(m, a[5] + 0x6908u, d[1]);
    /* 0x09BE60 move.l $690c(a5), d1 */           d[1] = rd32(m, a[5] + 0x690Cu);
    /* 0x09BE64 move.l d1, d0 */                  d[0] = d[1];
    /* 0x09BE66 asr.l d2, d0 */                   d[0] = shift_right(d[0], d[2]);
    /* 0x09BE68 sub.l d0, d1 */                   d[1] = d[1] - d[0];
    /* 0x09BE6A move.l d1, $690c(a5) */           wr32(m, a[5] + 0x690Cu, d[1]);
    /* 0x09BE6E tst.b $6916(a5) */                cc = (int8_t)rd8(m, a[5] + 0x6916u);
    /* 0x09BE72 bmi.b $9be78 */                   if (cc < 0) goto L09BE78;
    /* 0x09BE74 bra.w $9be84 */                   goto L09BE84;

L09BE78:
    /* 0x09BE78 st.b $6915(a5) */                 wr8(m, a[5] + 0x6915u, 0xffu);
    /* 0x09BE7C sf.b $6914(a5) */                 wr8(m, a[5] + 0x6914u, 0u);
    /* 0x09BE80 clr.w (a4) */                     wr16(m, a[4], 0u);
    /* 0x09BE82 rts */                            a[7] += 4u;
    return 0;

L09BE84:
    /* 0x09BE84 move.l -$3d04(a5), d0 */          d[0] = rd32(m, a[5] - 0x3D04u);
    /* 0x09BE88 subi.l #$32400, d0 */             d[0] = d[0] - 0x32400u;
    /* 0x09BE8E neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x09BE90 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x09BE92 subq.w #$8, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] - 0x8u));
    /* 0x09BE94 move.w d0, $6910(a5) */           wr16(m, a[5] + 0x6910u, d[0]);
    /* 0x09BE98 move.l -$3d04(a5), d0 */          d[0] = rd32(m, a[5] - 0x3D04u);
    /* 0x09BE9C subi.l #$32400, d0 */             d[0] = d[0] - 0x32400u;
    /* 0x09BEA2 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x09BEA4 moveq #$a, d1 */                  d[1] = 0xAu;
    /* 0x09BEA6 asr.l d1, d0 */                   d[0] = shift_right(d[0], d[1]);
    /* 0x09BEA8 move.w d0, $6912(a5) */           wr16(m, a[5] + 0x6912u, d[0]);
    /* 0x09BEAC rts */                            a[7] += 4u;
    return 0;

/* Frame or task entry at 0x09BEAE. */
L09BEAE:
    /* 0x09BEAE move.b $43(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x43u));
    /* 0x09BEB2 cmpi.b #$2, d0 */                 cc = (int64_t)(uint8_t)d[0] - (uint8_t)0x2u;
    /* 0x09BEB6 bcs.b $9bed4 */                   if (cc < 0) goto L09BED4;
    /* 0x09BEB8 beq.w $9c58e */                   if (cc == 0) goto L09C58E;
    /* 0x09BEBC cmpi.b #$3, d0 */                 cc = (int64_t)(int8_t)d[0] - (int8_t)0x3u;
    /* 0x09BEC0 beq.w $9c1bc */                   if (cc == 0) goto L09C1BC;
    /* 0x09BEC4 cmpi.b #$4, d0 */                 cc = (int64_t)(int8_t)d[0] - (int8_t)0x4u;
    /* 0x09BEC8 beq.w $9c4fc */                   if (cc == 0) goto L09C4FC;
    /* 0x09BECC cmpi.b #$5, d0 */                 cc = (int64_t)(int8_t)d[0] - (int8_t)0x5u;
    /* 0x09BED0 beq.w $9c46a */                   if (cc == 0) return Gl_09C46A(m, r);

L09BED4:
    /* 0x09BED4 move.w #$29f, $36(a4) */          wr16(m, a[4] + 0x36u, 0x29Fu);
    /* 0x09BEDA move.w #$d8, $46(a4) */           wr16(m, a[4] + 0x46u, 0xD8u);
    /* 0x09BEE0 move.l #$c48e6, $60(a4) */        wr32(m, a[4] + 0x60u, 0xC48E6u);
    /* 0x09BEE8 tst.b $43(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x43u);
    /* 0x09BEEC beq.b $9bef6 */                   if (cc == 0) goto L09BEF6;
    /* 0x09BEEE move.l #$c48ec, $60(a4) */        wr32(m, a[4] + 0x60u, 0xC48ECu);

L09BEF6:
    /* 0x09BEF6 move.l #$80000, d0 */             d[0] = 0x80000u;
    /* 0x09BEFC move.w $11(a4), d1 */             d[1] = set_word(d[1], (uint16_t)(rd16(m, a[4] + 0x11u)));
    /* 0x09BF00 addi.w #$100, d1 */               d[1] = set_word(d[1], (uint16_t)(d[1] + 0x100u));
    /* 0x09BF04 divs.w d1, d0 */                  d[0] = divide_word(d[0], d[1], 1);
    /* 0x09BF06 neg.w d0 */                       d[0] = set_word(d[0], (uint16_t)(0u - d[0]));
    /* 0x09BF08 addi.w #$100, d0 */               cc = (int16_t)(d[0] + 0x100u);
    d[0] = set_word(d[0], (uint16_t)((uint32_t)cc));
    /* 0x09BF0C bpl.b $9bf10 */                   if (cc >= 0) goto L09BF10;
    /* 0x09BF0E moveq #$0, d0 */                  d[0] = 0x0u;

L09BF10:
    /* 0x09BF10 move.w d0, $44(a4) */             wr16(m, a[4] + 0x44u, d[0]);
    /* 0x09BF14 move.w $2(a4), d0 */              d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x2u)));
    /* 0x09BF18 andi.w #$1f, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] & 0x1Fu));
    /* 0x09BF1C add.w d0, d0 */                   d[0] = set_word(d[0], (uint16_t)(d[0] + d[0]));
    /* 0x09BF1E move.w d0, $64(a4) */             wr16(m, a[4] + 0x64u, d[0]);
    /* 0x09BF22 sf.b $68(a4) */                   wr8(m, a[4] + 0x68u, 0u);
    /* 0x09BF26 clr.w $6a(a4) */                  wr16(m, a[4] + 0x6Au, 0u);
    /* 0x09BF2A move.l #$9bf32, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9BF32u);

/* Frame or task entry at 0x09BF32. */
L09BF32:
    /* 0x09BF32 jsr $307f4.l */                   push_long(m, r, 0x09BF38u);
    if (run_state(m, r, 0x0307F4u) < 0) return -1;
    cc = (uint16_t)d[1];
    /* 0x09BF38 beq.b $9bf54 */                   if (cc == 0) goto L09BF54;
    /* 0x09BF3A move.w d1, d0 */                  d[0] = set_word(d[0], (uint16_t)(d[1]));
    /* 0x09BF3C andi.w #$3fff, d0 */              d[0] = set_word(d[0], (uint16_t)(d[0] & 0x3FFFu));
    /* 0x09BF40 sub.w d0, $36(a4) */              cc = (int16_t)(rd16(m, a[4] + 0x36u) - d[0]);
    wr16(m, a[4] + 0x36u, (uint32_t)cc);
    /* 0x09BF44 bmi.w $9c06a */                   if (cc < 0) return Gl_09C06A(m, r);
    /* 0x09BF48 tst.w -$7f62(a5) */               cc = (int16_t)rd16(m, a[5] - 0x7F62u);
    /* 0x09BF4C beq.b $9bf54 */                   if (cc == 0) goto L09BF54;
    /* 0x09BF4E move.w #$c2, d3 */                d[3] = set_word(d[3], (uint16_t)(0xC2u));
    /* 0x09BF52 bra.b $9bf58 */                   goto L09BF58;

L09BF54:
    /* 0x09BF54 move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));

L09BF58:
    /* 0x09BF58 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x09BF5E cmpi.l #$3a000, -$3d04(a5) */     cc = (int64_t)(int32_t)rd32(m, a[5] - 0x3D04u) - (int32_t)0x3A000u;
    /* 0x09BF66 ble.b $9bf76 */                   if (cc <= 0) goto L09BF76;
    /* 0x09BF68 addi.l #$1900, d0 */              d[0] = d[0] + 0x1900u;
    /* 0x09BF6E addi.l #$fffff000, d1 */          cc = (int64_t)(int32_t)d[1] - 0x1000;
    d[1] = d[1] + 0xFFFFF000u;
    /* 0x09BF74 ble.b $9bf82 */                   if (cc <= 0) goto L09BF82;

L09BF76:
    /* 0x09BF76 addi.l #$320, d0 */               d[0] = d[0] + 0x320u;
    /* 0x09BF7C addi.l #$fffffe00, d1 */          d[1] = d[1] + 0xFFFFFE00u;

L09BF82:
    /* 0x09BF82 add.l $6908(a5), d0 */            d[0] = d[0] + rd32(m, a[5] + 0x6908u);
    /* 0x09BF86 add.l $690c(a5), d1 */            d[1] = d[1] + rd32(m, a[5] + 0x690Cu);
    /* 0x09BF8A movem.l d0-d1, $8(a4) */          wr32(m, a[4] + 0x8u, d[0]);
    wr32(m, a[4] + 0x8u + 4u, d[1]);
    /* 0x09BF90 movea.l $60(a4), a0 */            a[0] = rd32(m, a[4] + 0x60u);
    /* 0x09BF94 move.w $44(a4), d4 */             d[4] = set_word(d[4], (uint16_t)(rd16(m, a[4] + 0x44u)));
    /* 0x09BF98 jsr $29f3a.l */                   push_long(m, r, 0x09BF9Eu);
    if (Gl_029F3A(m, r) < 0) return -1;
    /* 0x09BF9E movem.w d0-d1, $24(a4) */         wr16(m, a[4] + 0x24u, d[0]);
    wr16(m, a[4] + 0x24u + 2u, d[1]);
    /* 0x09BFA4 cmpi.w #$80, d0 */                cc = (int64_t)(int16_t)d[0] - (int16_t)0x80u;
    /* 0x09BFA8 bge.w $9c028 */                   if (cc >= 0) goto L09C028;
    /* 0x09BFAC cmpi.w #$ff38, d1 */              cc = (int64_t)(int16_t)d[1] - (int16_t)0xFF38u;
    /* 0x09BFB0 ble.w $9c028 */                   if (cc <= 0) goto L09C028;
    /* 0x09BFB4 tst.b $68(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x68u);
    /* 0x09BFB8 beq.b $9bfe2 */                   if (cc == 0) goto L09BFE2;
    /* 0x09BFBA subq.w #$1, $64(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x64u) - 0x1u);
    wr16(m, a[4] + 0x64u, (uint32_t)cc);
    /* 0x09BFBE bpl.b $9bfe2 */                   if (cc >= 0) goto L09BFE2;
    /* 0x09BFC0 move.w #$40, $64(a4) */           wr16(m, a[4] + 0x64u, 0x40u);
    /* 0x09BFC6 tst.b $6914(a5) */                cc = (int8_t)rd8(m, a[5] + 0x6914u);
    /* 0x09BFCA bpl.b $9bfe2 */                   if (cc >= 0) goto L09BFE2;
    /* 0x09BFCC moveq #$6, d3 */                  d[3] = 0x6u;
    /* 0x09BFCE movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x09BFD4 addi.l #$100, d2 */               d[2] = d[2] + 0x100u;
    /* 0x09BFDA moveq #$0, d4 */                  d[4] = 0x0u;
    /* 0x09BFDC jsr $3a51a.l */                   push_long(m, r, 0x09BFE2u);
    if (run_state(m, r, 0x03A51Au) < 0) return -1;

L09BFE2:
    /* 0x09BFE2 tst.b $68(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x68u);
    /* 0x09BFE6 bmi.b $9c018 */                   if (cc < 0) goto L09C018;
    /* 0x09BFE8 tst.w $24(a4) */                  cc = (int16_t)rd16(m, a[4] + 0x24u);
    /* 0x09BFEC bpl.b $9bffe */                   if (cc >= 0) goto L09BFFE;
    /* 0x09BFEE move.w $6910(a5), d0 */           d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] + 0x6910u)));
    /* 0x09BFF2 cmp.w $24(a4), d0 */              cc = (int64_t)(int16_t)d[0] - (int16_t)rd16(m, a[4] + 0x24u);
    /* 0x09BFF6 blt.b $9c026 */                   if (cc < 0) goto L09C026;
    /* 0x09BFF8 st.b $68(a4) */                   wr8(m, a[4] + 0x68u, 0xffu);
    /* 0x09BFFC bra.b $9c018 */                   goto L09C018;

L09BFFE:
    /* 0x09BFFE move.w $6912(a5), d0 */           d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] + 0x6912u)));
    /* 0x09C002 move.w $24(a4), d1 */             d[1] = set_word(d[1], (uint16_t)(rd16(m, a[4] + 0x24u)));
    /* 0x09C006 asr.w #$1, d1 */                  d[1] = set_word(d[1], (uint16_t)((uint32_t)((int16_t)d[1] >> 0x1u)));
    /* 0x09C008 sub.w d1, d0 */                   d[0] = set_word(d[0], (uint16_t)(d[0] - d[1]));
    /* 0x09C00A asr.w #$2, d1 */                  d[1] = set_word(d[1], (uint16_t)((uint32_t)((int16_t)d[1] >> 0x2u)));
    /* 0x09C00C add.w d1, d0 */                   d[0] = set_word(d[0], (uint16_t)(d[0] + d[1]));
    /* 0x09C00E cmp.w $24(a4), d0 */              cc = (int64_t)(int16_t)d[0] - (int16_t)rd16(m, a[4] + 0x24u);
    /* 0x09C012 blt.b $9c026 */                   if (cc < 0) goto L09C026;
    /* 0x09C014 st.b $68(a4) */                   wr8(m, a[4] + 0x68u, 0xffu);

L09C018:
    /* 0x09C018 move.w $44(a4), d4 */             d[4] = set_word(d[4], (uint16_t)(rd16(m, a[4] + 0x44u)));
    /* 0x09C01C move.w #$4, d2 */                 d[2] = set_word(d[2], (uint16_t)(0x4u));
    /* 0x09C020 jmp $3058a.l */                   return Gl_03058A(m, r);

L09C026:
    /* 0x09C026 rts */                            a[7] += 4u;
    return 0;

L09C028:
    /* 0x09C028 jsr $30880.l */                   push_long(m, r, 0x09C02Eu);
    if (run_state(m, r, 0x030880u) < 0) return -1;
    /* 0x09C02E clr.w (a4) */                     wr16(m, a[4], 0u);
    /* 0x09C030 rts */                            a[7] += 4u;
    return 0;

L09C1BC:
    /* 0x09C1BC jsr $9c278(pc) */                 push_long(m, r, 0x09C1C0u);
    if (run_state(m, r, 0x09C278u) < 0) return -1;
    /* 0x09C1C0 clr.w $6a(a4) */                  wr16(m, a[4] + 0x6Au, 0u);
    /* 0x09C1C4 move.l #$9c1cc, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9C1CCu);
    /* 0x09C1CC tst.b $6915(a5) */                cc = (int8_t)rd8(m, a[5] + 0x6915u);
    /* 0x09C1D0 bmi.w $9c24c */                   if (cc < 0) goto L09C24C;
    /* 0x09C1D4 movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x09C1DA addi.l #$100, d0 */               d[0] = d[0] + 0x100u;
    /* 0x09C1E0 addi.l #$fffffd00, d1 */          d[1] = d[1] + 0xFFFFFD00u;
    /* 0x09C1E6 add.l $6908(a5), d0 */            d[0] = d[0] + rd32(m, a[5] + 0x6908u);
    /* 0x09C1EA add.l $690c(a5), d1 */            d[1] = d[1] + rd32(m, a[5] + 0x690Cu);
    /* 0x09C1EE movem.l d0-d1, $8(a4) */          wr32(m, a[4] + 0x8u, d[0]);
    wr32(m, a[4] + 0x8u + 4u, d[1]);
    /* 0x09C1F4 move.w $11(a4), d1 */             d[1] = set_word(d[1], (uint16_t)(rd16(m, a[4] + 0x11u)));
    /* 0x09C1F8 addi.w #$100, d1 */               d[1] = set_word(d[1], (uint16_t)(d[1] + 0x100u));
    /* 0x09C1FC move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x09C200 sub.l -$2968(a5), d0 */           d[0] = d[0] - rd32(m, a[5] - 0x2968u);
    /* 0x09C204 divs.w d1, d0 */                  d[0] = divide_word(d[0], d[1], 1);
    /* 0x09C206 addi.w #$f0, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0xF0u));
    /* 0x09C20A cmpi.w #$1e0, d0 */               cc = (int64_t)(uint16_t)d[0] - (uint16_t)0x1E0u;
    /* 0x09C20E bhi.b $9c24c */                   if (cc > 0) goto L09C24C;
    /* 0x09C210 move.l $c(a4), d0 */              d[0] = rd32(m, a[4] + 0xCu);
    /* 0x09C214 divs.w d1, d0 */                  d[0] = divide_word(d[0], d[1], 1);
    /* 0x09C216 addi.w #$120, d0 */               d[0] = set_word(d[0], (uint16_t)(d[0] + 0x120u));
    /* 0x09C21A cmpi.w #$240, d0 */               cc = (int64_t)(uint16_t)d[0] - (uint16_t)0x240u;
    /* 0x09C21E bhi.b $9c24c */                   if (cc > 0) goto L09C24C;
    /* 0x09C220 move.b $40(a4), d2 */             d[2] = (d[2] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x40u));
    /* 0x09C224 ext.w d2 */                       d[2] = set_word(d[2], (uint16_t)((uint32_t)(int8_t)d[2]));
    /* 0x09C226 move.b $41(a4), d3 */             d[3] = (d[3] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x41u));
    /* 0x09C22A ext.w d3 */                       d[3] = set_word(d[3], (uint16_t)((uint32_t)(int8_t)d[3]));
    /* 0x09C22C move.b $42(a4), d4 */             d[4] = (d[4] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x42u));
    /* 0x09C230 ext.w d4 */                       d[4] = set_word(d[4], (uint16_t)((uint32_t)(int8_t)d[4]));
    /* 0x09C232 jsr $9c2a6(pc) */                 push_long(m, r, 0x09C236u);
    if (Gl_09C2A6(m, r) < 0) return -1;
    /* 0x09C236 btst.b #$0, $6b(a4) */            cc = rd8(m, a[4] + 0x6Bu) & (1u << (0x0u & 7u));
    /* 0x09C23C beq.b $9c246 */                   if (cc == 0) goto L09C246;
    /* 0x09C23E move.l $10(a4), d0 */             d[0] = rd32(m, a[4] + 0x10u);
    /* 0x09C242 jsr $9c37e(pc) */                 push_long(m, r, 0x09C246u);
    if (Gl_09C37E(m, r) < 0) return -1;

L09C246:
    /* 0x09C246 addq.w #$1, $6a(a4) */            wr16(m, a[4] + 0x6Au, rd16(m, a[4] + 0x6Au) + 0x1u);
    /* 0x09C24A rts */                            a[7] += 4u;
    return 0;

L09C24C:
    /* 0x09C24C move.l #$9c254, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9C254u);
    /* 0x09C254 btst.b #$0, $6b(a4) */            cc = rd8(m, a[4] + 0x6Bu) & (1u << (0x0u & 7u));
    /* 0x09C25A bne.b $9c266 */                   if (cc != 0) goto L09C266;
    /* 0x09C25C jsr $9c28c(pc) */                 push_long(m, r, 0x09C260u);
    if (Gl_09C28C(m, r) < 0) return -1;
    cc = d[0];
    /* 0x09C260 bne.b $9c26e */                   if (cc != 0) goto L09C26E;
    /* 0x09C262 bra.w $9c274 */                   goto L09C274;

L09C266:
    /* 0x09C266 move.l $10(a4), d0 */             d[0] = rd32(m, a[4] + 0x10u);
    /* 0x09C26A jsr $9c37e(pc) */                 push_long(m, r, 0x09C26Eu);
    if (Gl_09C37E(m, r) < 0) return -1;

L09C26E:
    /* 0x09C26E addq.w #$1, $6a(a4) */            wr16(m, a[4] + 0x6Au, rd16(m, a[4] + 0x6Au) + 0x1u);
    /* 0x09C272 rts */                            a[7] += 4u;
    return 0;

L09C274:
    /* 0x09C274 clr.w (a4) */                     wr16(m, a[4], 0u);
    /* 0x09C276 rts */                            a[7] += 4u;
    return 0;

/* ROM 0x09C278: Mark all sixteen child records as free. */
L09C278:
    /* 0x09C278 lea.l $80(a4), a0 */              a[0] = a[4] + 0x80u;
    /* 0x09C27C moveq #$f, d1 */                  d[1] = 0xFu;
    /* 0x09C27E moveq #$ff, d0 */                 d[0] = 0xFFFFFFFFu;

L09C280:
    /* 0x09C280 move.w d0, (a0) */                wr16(m, a[0], d[0]);
    /* 0x09C282 lea.l $10(a0), a0 */              a[0] = a[0] + 0x10u;
    /* 0x09C286 dbra d1, $9c280 */                d[1] = set_word(d[1], (uint16_t)(d[1] - 1u));
    if ((uint16_t)d[1] != 0xffffu) goto L09C280;
    /* 0x09C28A rts */                            a[7] += 4u;
    return 0;

L09C4FC:
    /* 0x09C4FC move.l #$fff60000, $8(a4) */      wr32(m, a[4] + 0x8u, 0xFFF60000u);
    /* 0x09C504 move.l #$120000, $10(a4) */       wr32(m, a[4] + 0x10u, 0x120000u);
    /* 0x09C50C clr.w $64(a4) */                  wr16(m, a[4] + 0x64u, 0u);
    /* 0x09C510 move.l #$9c518, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9C518u);
    /* 0x09C518 tst.b $6915(a5) */                cc = (int8_t)rd8(m, a[5] + 0x6915u);
    /* 0x09C51C bne.b $9c58a */                   if (cc != 0) goto L09C58A;
    /* 0x09C51E move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x09C522 addi.l #$100, d0 */               d[0] = d[0] + 0x100u;
    /* 0x09C528 add.l $6908(a5), d0 */            d[0] = d[0] + rd32(m, a[5] + 0x6908u);
    /* 0x09C52C move.l d0, $8(a4) */              wr32(m, a[4] + 0x8u, d[0]);
    /* 0x09C530 subq.w #$1, $64(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x64u) - 0x1u);
    wr16(m, a[4] + 0x64u, (uint32_t)cc);
    /* 0x09C534 bpl.b $9c588 */                   if (cc >= 0) goto L09C588;
    /* 0x09C536 move.w -$7f0a(a5), d2 */          d[2] = set_word(d[2], (uint16_t)(rd16(m, a[5] - 0x7F0Au)));
    /* 0x09C53A andi.l #$7ff, d2 */               d[2] = d[2] & 0x7FFu;
    /* 0x09C540 subi.l #$3ff, d2 */               d[2] = d[2] - 0x3FFu;
    /* 0x09C546 asl.l #$8, d2 */                  d[2] = d[2] << 0x8u;
    /* 0x09C548 add.l $10(a4), d2 */              d[2] = d[2] + rd32(m, a[4] + 0x10u);
    /* 0x09C54C move.l d2, d1 */                  d[1] = d[2];
    /* 0x09C54E asr.l #$8, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x8u);
    /* 0x09C550 addi.w #$100, d1 */               d[1] = set_word(d[1], (uint16_t)(d[1] + 0x100u));
    /* 0x09C554 muls.w #$110, d1 */               d[1] = (uint32_t)((int32_t)(int16_t)d[1] * (int32_t)(int16_t)0x110u);
    /* 0x09C558 move.w -$7f08(a5), d0 */          d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] - 0x7F08u)));
    /* 0x09C55C andi.l #$fff, d0 */               d[0] = d[0] & 0xFFFu;
    /* 0x09C562 subi.l #$7ff, d0 */               d[0] = d[0] - 0x7FFu;
    /* 0x09C568 asl.l #$8, d0 */                  d[0] = d[0] << 0x8u;
    /* 0x09C56A add.l $8(a4), d0 */               d[0] = d[0] + rd32(m, a[4] + 0x8u);
    /* 0x09C56E moveq #$6, d3 */                  d[3] = 0x6u;
    /* 0x09C570 moveq #$1, d4 */                  d[4] = 0x1u;
    /* 0x09C572 jsr $3a51a.l */                   push_long(m, r, 0x09C578u);
    if (run_state(m, r, 0x03A51Au) < 0) return -1;
    /* 0x09C578 move.w -$7f0a(a5), d0 */          d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] - 0x7F0Au)));
    /* 0x09C57C rol.w #$3, d0 */                  d[0] = set_word(d[0], (uint16_t)(rotate_right(d[0], 0u - 0x3u, 16u)));
    /* 0x09C57E andi.w #$3, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] & 0x3u));
    /* 0x09C582 addq.w #$8, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] + 0x8u));
    /* 0x09C584 move.w d0, $64(a4) */             wr16(m, a[4] + 0x64u, d[0]);

L09C588:
    /* 0x09C588 rts */                            a[7] += 4u;
    return 0;

L09C58A:
    /* 0x09C58A clr.w (a4) */                     wr16(m, a[4], 0u);
    /* 0x09C58C rts */                            a[7] += 4u;
    return 0;

L09C58E:
    /* 0x09C58E move.l #$130000, d0 */            d[0] = 0x130000u;
    /* 0x09C594 move.w $11(a4), d1 */             d[1] = set_word(d[1], (uint16_t)(rd16(m, a[4] + 0x11u)));
    /* 0x09C598 addi.w #$100, d1 */               d[1] = set_word(d[1], (uint16_t)(d[1] + 0x100u));
    /* 0x09C59C divs.w d1, d0 */                  d[0] = divide_word(d[0], d[1], 1);
    /* 0x09C59E neg.w d0 */                       d[0] = set_word(d[0], (uint16_t)(0u - d[0]));
    /* 0x09C5A0 addi.w #$100, d0 */               cc = (int16_t)(d[0] + 0x100u);
    d[0] = set_word(d[0], (uint16_t)((uint32_t)cc));
    /* 0x09C5A4 bpl.b $9c5a8 */                   if (cc >= 0) goto L09C5A8;
    /* 0x09C5A6 moveq #$0, d0 */                  d[0] = 0x0u;

L09C5A8:
    /* 0x09C5A8 move.w d0, $44(a4) */             wr16(m, a[4] + 0x44u, d[0]);
    /* 0x09C5AC clr.w $64(a4) */                  wr16(m, a[4] + 0x64u, 0u);
    /* 0x09C5B0 move.l #$9c5b8, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9C5B8u);
    /* 0x09C5B8 subq.w #$1, $40(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x40u) - 0x1u);
    wr16(m, a[4] + 0x40u, (uint32_t)cc);
    /* 0x09C5BC bmi.w $9c63a */                   if (cc < 0) goto L09C63A;
    /* 0x09C5C0 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x09C5C6 addi.l #$100, d0 */               d[0] = d[0] + 0x100u;
    /* 0x09C5CC addi.l #$fffffd00, d1 */          d[1] = d[1] + 0xFFFFFD00u;
    /* 0x09C5D2 add.l $6908(a5), d0 */            d[0] = d[0] + rd32(m, a[5] + 0x6908u);
    /* 0x09C5D6 add.l $690c(a5), d1 */            d[1] = d[1] + rd32(m, a[5] + 0x690Cu);
    /* 0x09C5DA movem.l d0-d1, $8(a4) */          wr32(m, a[4] + 0x8u, d[0]);
    wr32(m, a[4] + 0x8u + 4u, d[1]);
    /* 0x09C5E0 move.w #$da, d3 */                d[3] = set_word(d[3], (uint16_t)(0xDAu));
    /* 0x09C5E4 lea.l $c48f2.l, a0 */             a[0] = 0xC48F2u;
    /* 0x09C5EA move.w $44(a4), d4 */             d[4] = set_word(d[4], (uint16_t)(rd16(m, a[4] + 0x44u)));
    /* 0x09C5EE jsr $29f3a.l */                   push_long(m, r, 0x09C5F4u);
    if (Gl_029F3A(m, r) < 0) return -1;
    /* 0x09C5F4 movem.w d0-d1, $24(a4) */         wr16(m, a[4] + 0x24u, d[0]);
    wr16(m, a[4] + 0x24u + 2u, d[1]);
    /* 0x09C5FA subq.w #$1, $64(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x64u) - 0x1u);
    wr16(m, a[4] + 0x64u, (uint32_t)cc);
    /* 0x09C5FE bpl.b $9c638 */                   if (cc >= 0) goto L09C638;
    /* 0x09C600 moveq #$6, d3 */                  d[3] = 0x6u;
    /* 0x09C602 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x09C608 addi.l #$100, d2 */               d[2] = d[2] + 0x100u;
    /* 0x09C60E moveq #$1, d4 */                  d[4] = 0x1u;
    /* 0x09C610 move.l -$7f0a(a5), d5 */          d[5] = rd32(m, a[5] - 0x7F0Au);
    /* 0x09C614 andi.l #$3f000, d5 */             d[5] = d[5] & 0x3F000u;
    /* 0x09C61A subi.l #$1f800, d5 */             d[5] = d[5] - 0x1F800u;
    /* 0x09C620 add.l d5, d1 */                   d[1] = d[1] + d[5];
    /* 0x09C622 jsr $3a51a.l */                   push_long(m, r, 0x09C628u);
    if (run_state(m, r, 0x03A51Au) < 0) return -1;
    /* 0x09C628 move.w -$7f0a(a5), d0 */          d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] - 0x7F0Au)));
    /* 0x09C62C andi.w #$1f, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] & 0x1Fu));
    /* 0x09C630 addi.w #$10, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x10u));
    /* 0x09C634 move.w d0, $64(a4) */             wr16(m, a[4] + 0x64u, d[0]);

L09C638:
    /* 0x09C638 rts */                            a[7] += 4u;
    return 0;

L09C63A:
    /* 0x09C63A move.w #$c1, $64(a4) */           wr16(m, a[4] + 0x64u, 0xC1u);
    /* 0x09C640 move.l #$9c648, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9C648u);
    /* 0x09C648 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x09C64E addi.l #$100, d0 */               d[0] = d[0] + 0x100u;
    /* 0x09C654 addi.l #$fffffd00, d1 */          d[1] = d[1] + 0xFFFFFD00u;
    /* 0x09C65A add.l $6908(a5), d0 */            d[0] = d[0] + rd32(m, a[5] + 0x6908u);
    /* 0x09C65E add.l $690c(a5), d1 */            d[1] = d[1] + rd32(m, a[5] + 0x690Cu);
    /* 0x09C662 movem.l d0-d1, $8(a4) */          wr32(m, a[4] + 0x8u, d[0]);
    wr32(m, a[4] + 0x8u + 4u, d[1]);
    /* 0x09C668 move.w #$da, d3 */                d[3] = set_word(d[3], (uint16_t)(0xDAu));
    /* 0x09C66C lea.l $c48f2.l, a0 */             a[0] = 0xC48F2u;
    /* 0x09C672 move.w $44(a4), d4 */             d[4] = set_word(d[4], (uint16_t)(rd16(m, a[4] + 0x44u)));
    /* 0x09C676 jsr $29f3a.l */                   push_long(m, r, 0x09C67Cu);
    if (Gl_029F3A(m, r) < 0) return -1;
    /* 0x09C67C movem.w d0-d1, $24(a4) */         wr16(m, a[4] + 0x24u, d[0]);
    wr16(m, a[4] + 0x24u + 2u, d[1]);
    /* 0x09C682 subq.w #$1, $64(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x64u) - 0x1u);
    wr16(m, a[4] + 0x64u, (uint32_t)cc);
    /* 0x09C686 bmi.w $9c6d6 */                   if (cc < 0) goto L09C6D6;
    /* 0x09C68A move.w $64(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x64u)));
    /* 0x09C68E cmpi.w #$18, d0 */                cc = (int64_t)(uint16_t)d[0] - (uint16_t)0x18u;
    /* 0x09C692 bcs.b $9c6d4 */                   if (cc < 0) goto L09C6D4;
    /* 0x09C694 cmpi.w #$60, d0 */                cc = (int64_t)(uint16_t)d[0] - (uint16_t)0x60u;
    /* 0x09C698 bls.b $9c6a2 */                   if (cc <= 0) goto L09C6A2;
    /* 0x09C69A andi.w #$1f, d0 */                cc = (int16_t)(d[0] & 0x1Fu);
    d[0] = set_word(d[0], (uint16_t)((uint32_t)cc));
    /* 0x09C69E bne.b $9c6d4 */                   if (cc != 0) goto L09C6D4;
    /* 0x09C6A0 bra.b $9c6a8 */                   goto L09C6A8;

L09C6A2:
    /* 0x09C6A2 andi.w #$7, d0 */                 cc = (int16_t)(d[0] & 0x7u);
    d[0] = set_word(d[0], (uint16_t)((uint32_t)cc));
    /* 0x09C6A6 bne.b $9c6d4 */                   if (cc != 0) goto L09C6D4;

L09C6A8:
    /* 0x09C6A8 moveq #$6, d3 */                  d[3] = 0x6u;
    /* 0x09C6AA movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x09C6B0 addi.l #$100, d2 */               d[2] = d[2] + 0x100u;
    /* 0x09C6B6 move.l #$ff, d4 */                d[4] = 0xFFu;
    /* 0x09C6BC move.l -$7f0a(a5), d5 */          d[5] = rd32(m, a[5] - 0x7F0Au);
    /* 0x09C6C0 andi.l #$3f000, d5 */             d[5] = d[5] & 0x3F000u;
    /* 0x09C6C6 subi.l #$1f800, d5 */             d[5] = d[5] - 0x1F800u;
    /* 0x09C6CC add.l d5, d1 */                   d[1] = d[1] + d[5];
    /* 0x09C6CE jsr $3a51a.l */                   push_long(m, r, 0x09C6D4u);
    if (run_state(m, r, 0x03A51Au) < 0) return -1;

L09C6D4:
    /* 0x09C6D4 rts */                            a[7] += 4u;
    return 0;

L09C6D6:
    /* 0x09C6D6 move.w #$55, -(a7) */             push_word(m, r, 0x55u);
    /* 0x09C6DA jsr $b562a.l */                   push_long(m, r, 0x09C6E0u);
    if (run_state(m, r, 0x0B562Au) < 0) return -1;
    /* 0x09C6E0 addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x09C6E2 jsr $9c278(pc) */                 push_long(m, r, 0x09C6E6u);
    if (run_state(m, r, 0x09C278u) < 0) return -1;
    /* 0x09C6E6 clr.w $6a(a4) */                  wr16(m, a[4] + 0x6Au, 0u);
    /* 0x09C6EA move.w #$da, $46(a4) */           wr16(m, a[4] + 0x46u, 0xDAu);
    /* 0x09C6F0 move.l #$9c6f8, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9C6F8u);
    /* 0x09C6F8 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x09C6FE addi.l #$100, d0 */               d[0] = d[0] + 0x100u;
    /* 0x09C704 addi.l #$fffffd00, d1 */          d[1] = d[1] + 0xFFFFFD00u;
    /* 0x09C70A add.l $6908(a5), d0 */            d[0] = d[0] + rd32(m, a[5] + 0x6908u);
    /* 0x09C70E add.l $690c(a5), d1 */            d[1] = d[1] + rd32(m, a[5] + 0x690Cu);
    /* 0x09C712 movem.l d0-d1, $8(a4) */          wr32(m, a[4] + 0x8u, d[0]);
    wr32(m, a[4] + 0x8u + 4u, d[1]);
    /* 0x09C718 cmpi.w #$5c, $6a(a4) */           cc = (int64_t)(uint16_t)rd16(m, a[4] + 0x6Au) - (uint16_t)0x5Cu;
    /* 0x09C71E bcc.b $9c76c */                   if (cc >= 0) goto L09C76C;
    /* 0x09C720 lea.l $c48f2.l, a0 */             a[0] = 0xC48F2u;
    /* 0x09C726 move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x09C72A move.w $44(a4), d4 */             d[4] = set_word(d[4], (uint16_t)(rd16(m, a[4] + 0x44u)));
    /* 0x09C72E move.w $6a(a4), d6 */             d[6] = set_word(d[6], (uint16_t)(rd16(m, a[4] + 0x6Au)));
    /* 0x09C732 subq.w #$8, d6 */                 cc = (int16_t)(d[6] - 0x8u);
    d[6] = set_word(d[6], (uint16_t)((uint32_t)cc));
    /* 0x09C734 bmi.b $9c760 */                   if (cc < 0) goto L09C760;
    /* 0x09C736 lsr.w #$2, d6 */                  cc = (int16_t)((uint16_t)d[6] >> 0x2u);
    d[6] = set_word(d[6], (uint16_t)((uint32_t)cc));
    /* 0x09C738 beq.b $9c74a */                   if (cc == 0) goto L09C74A;
    /* 0x09C73A cmpi.w #$9, d6 */                 cc = (int64_t)(uint16_t)d[6] - (uint16_t)0x9u;
    /* 0x09C73E bcc.b $9c754 */                   if (cc >= 0) goto L09C754;
    /* 0x09C740 move.w d6, d3 */                  d[3] = set_word(d[3], (uint16_t)(d[6]));
    /* 0x09C742 add.w d3, d3 */                   d[3] = set_word(d[3], (uint16_t)(d[3] + d[3]));
    /* 0x09C744 addi.w #$ae, d3 */                d[3] = set_word(d[3], (uint16_t)(d[3] + 0xAEu));
    /* 0x09C748 bra.b $9c74e */                   goto L09C74E;

L09C74A:
    /* 0x09C74A andi.w #$c0, d3 */                d[3] = set_word(d[3], (uint16_t)(d[3] & 0xC0u));

L09C74E:
    /* 0x09C74E subi.l #$500, d2 */               d[2] = d[2] - 0x500u;

L09C754:
    /* 0x09C754 add.w d6, d4 */                   d[4] = set_word(d[4], (uint16_t)(d[4] + d[6]));
    /* 0x09C756 cmpi.w #$ff, d4 */                cc = (int64_t)(uint16_t)d[4] - (uint16_t)0xFFu;
    /* 0x09C75A bcs.b $9c760 */                   if (cc < 0) goto L09C760;
    /* 0x09C75C move.w #$ff, d4 */                d[4] = set_word(d[4], (uint16_t)(0xFFu));

L09C760:
    /* 0x09C760 jsr $29f3a.l */                   push_long(m, r, 0x09C766u);
    if (Gl_029F3A(m, r) < 0) return -1;
    /* 0x09C766 movem.w d0-d1, $24(a4) */         wr16(m, a[4] + 0x24u, d[0]);
    wr16(m, a[4] + 0x24u + 2u, d[1]);

L09C76C:
    /* 0x09C76C move.w $6a(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x6Au)));
    /* 0x09C770 btst.b #$0, d0 */                 cc = d[0] & (1u << (0x0u & 31u));
    /* 0x09C774 bne.b $9c7c0 */                   if (cc != 0) goto L09C7C0;
    /* 0x09C776 lsr.w #$1, d0 */                  d[0] = set_word(d[0], (uint16_t)((uint16_t)d[0] >> 0x1u));
    /* 0x09C778 cmpi.w #$37, d0 */                cc = (int64_t)(uint16_t)d[0] - (uint16_t)0x37u;
    /* 0x09C77C bhi.w $9c812 */                   if (cc > 0) goto L09C812;
    /* 0x09C780 moveq #$0, d4 */                  d[4] = 0x0u;
    /* 0x09C782 move.b $f8ae(a16, d0.w), d4 */    d[4] = (d[4] & 0xffffff00u) | (uint8_t)(rd8(m, 0x9C032u + (uint32_t)(int16_t)d[0]));
    /* 0x09C788 neg.w d4 */                       d[4] = set_word(d[4], (uint16_t)(0u - d[4]));
    /* 0x09C78A addi.w #$100, d4 */               d[4] = set_word(d[4], (uint16_t)(d[4] + 0x100u));
    /* 0x09C78E move.w $44(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x44u)));
    /* 0x09C792 neg.w d0 */                       d[0] = set_word(d[0], (uint16_t)(0u - d[0]));
    /* 0x09C794 addi.w #$100, d0 */               d[0] = set_word(d[0], (uint16_t)(d[0] + 0x100u));
    /* 0x09C798 mulu.w d0, d4 */                  d[4] = (uint32_t)((uint32_t)(uint16_t)d[4] * (uint32_t)(uint16_t)d[0]);
    /* 0x09C79A lsr.l #$8, d4 */                  d[4] = (uint32_t)d[4] >> 0x8u;
    /* 0x09C79C neg.w d4 */                       d[4] = set_word(d[4], (uint16_t)(0u - d[4]));
    /* 0x09C79E addi.w #$100, d4 */               d[4] = set_word(d[4], (uint16_t)(d[4] + 0x100u));
    /* 0x09C7A2 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x09C7A8 subi.l #$400, d2 */               d[2] = d[2] - 0x400u;
    /* 0x09C7AE lea.l $c4e94.l, a0 */             a[0] = 0xC4E94u;
    /* 0x09C7B4 move.w #$ca, d3 */                d[3] = set_word(d[3], (uint16_t)(0xCAu));
    /* 0x09C7B8 moveq #$2, d5 */                  d[5] = 0x2u;
    /* 0x09C7BA jsr $2a04e.l */                   push_long(m, r, 0x09C7C0u);
    if (Gl_02A04E(m, r) < 0) return -1;

L09C7C0:
    /* 0x09C7C0 cmpi.w #$4e, $6a(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x6Au) - (int16_t)0x4Eu;
    /* 0x09C7C6 bne.b $9c7e4 */                   if (cc != 0) goto L09C7E4;
    /* 0x09C7C8 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x09C7CE addi.l #$400, d2 */               d[2] = d[2] + 0x400u;
    /* 0x09C7D4 move.l #$3030303, d4 */           d[4] = 0x3030303u;
    /* 0x09C7DA move.w #$2f, d3 */                d[3] = set_word(d[3], (uint16_t)(0x2Fu));
    /* 0x09C7DE jsr $3a3b8.l */                   push_long(m, r, 0x09C7E4u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;

L09C7E4:
    /* 0x09C7E4 cmpi.w #$4e, $6a(a4) */           cc = (int64_t)(uint16_t)rd16(m, a[4] + 0x6Au) - (uint16_t)0x4Eu;
    /* 0x09C7EA bcs.b $9c80c */                   if (cc < 0) goto L09C80C;
    /* 0x09C7EC moveq #$2, d2 */                  d[2] = 0x2u;
    /* 0x09C7EE moveq #$2, d3 */                  d[3] = 0x2u;
    /* 0x09C7F0 moveq #$2, d4 */                  d[4] = 0x2u;
    /* 0x09C7F2 jsr $9c2a6(pc) */                 push_long(m, r, 0x09C7F6u);
    if (Gl_09C2A6(m, r) < 0) return -1;
    /* 0x09C7F6 btst.b #$0, $6b(a4) */            cc = rd8(m, a[4] + 0x6Bu) & (1u << (0x0u & 7u));
    /* 0x09C7FC beq.b $9c80c */                   if (cc == 0) goto L09C80C;
    /* 0x09C7FE move.l $10(a4), d0 */             d[0] = rd32(m, a[4] + 0x10u);
    /* 0x09C802 subi.l #$100, d0 */               d[0] = d[0] - 0x100u;
    /* 0x09C808 jsr $9c37e(pc) */                 push_long(m, r, 0x09C80Cu);
    if (Gl_09C37E(m, r) < 0) return -1;

L09C80C:
    /* 0x09C80C addq.w #$1, $6a(a4) */            wr16(m, a[4] + 0x6Au, rd16(m, a[4] + 0x6Au) + 0x1u);
    /* 0x09C810 rts */                            a[7] += 4u;
    return 0;

L09C812:
    /* 0x09C812 move.l #$9c81a, $4(a4) */         wr32(m, a[4] + 0x4u, 0x9C81Au);
    /* 0x09C81A btst.b #$0, $6b(a4) */            cc = rd8(m, a[4] + 0x6Bu) & (1u << (0x0u & 7u));
    /* 0x09C820 bne.b $9c82c */                   if (cc != 0) goto L09C82C;
    /* 0x09C822 jsr $9c28c(pc) */                 push_long(m, r, 0x09C826u);
    if (Gl_09C28C(m, r) < 0) return -1;
    cc = d[0];
    /* 0x09C826 bne.b $9c83a */                   if (cc != 0) goto L09C83A;
    /* 0x09C828 bra.w $9c840 */                   goto L09C840;

L09C82C:
    /* 0x09C82C move.l $10(a4), d0 */             d[0] = rd32(m, a[4] + 0x10u);
    /* 0x09C830 subi.l #$100, d0 */               d[0] = d[0] - 0x100u;
    /* 0x09C836 jsr $9c37e(pc) */                 push_long(m, r, 0x09C83Au);
    if (Gl_09C37E(m, r) < 0) return -1;

L09C83A:
    /* 0x09C83A addq.w #$1, $6a(a4) */            wr16(m, a[4] + 0x6Au, rd16(m, a[4] + 0x6Au) + 0x1u);
    /* 0x09C83E rts */                            a[7] += 4u;
    return 0;

L09C840:
    /* 0x09C840 subq.b #$1, $6916(a5) */          wr8(m, a[5] + 0x6916u, rd8(m, a[5] + 0x6916u) - 0x1u);
    /* 0x09C844 clr.w (a4) */                     wr16(m, a[4], 0u);
    /* 0x09C846 rts */                            a[7] += 4u;
    return 0;

/* Local subroutine at 0x0B55EA. */
L0B55EA:
    /* 0x0B55EA lea.l $7122(a5), a2 */            a[2] = a[5] + 0x7122u;
    /* 0x0B55EE moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x0B55F0 move.b (a2)+, d0 */               d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[2]));
    a[2] += 1u;
    /* 0x0B55F2 move.b d0, (a1, d1.w) */          wr8(m, a[1] + (uint32_t)(int16_t)d[1], d[0]);
    /* 0x0B55F6 subq.w #$1, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] - 0x1u));
    /* 0x0B55F8 bra.b $b55fe */                   goto L0B55FE;

L0B55FA:
    /* 0x0B55FA move.b (a2)+, (a1, d1.w) */       wr8(m, a[1] + (uint32_t)(int16_t)d[1], rd8(m, a[2]));
    a[2] += 1u;

L0B55FE:
    /* 0x0B55FE addq.w #$1, d1 */                 d[1] = set_word(d[1], (uint16_t)(d[1] + 0x1u));
    /* 0x0B5600 andi.w #$3ff, d1 */               d[1] = set_word(d[1], (uint16_t)(d[1] & 0x3FFu));
    /* 0x0B5604 dbra d0, $b55fa */                d[0] = set_word(d[0], (uint16_t)(d[0] - 1u));
    if ((uint16_t)d[0] != 0xffffu) goto L0B55FA;
    /* 0x0B5608 rts */                            a[7] += 4u;
    return 0;

/* Local subroutine at 0x0B562A. */
L0B562A:
    /* 0x0B562A tst.b -$5d1c(a5) */               cc = (int8_t)rd8(m, a[5] - 0x5D1Cu);
    /* 0x0B562E bmi.b $b563e */                   if (cc < 0) goto L0B563E;
    /* 0x0B5630 tst.b -$5d50(a5) */               cc = (int8_t)rd8(m, a[5] - 0x5D50u);
    /* 0x0B5634 beq.b $b563c */                   if (cc == 0) goto L0B563C;
    /* 0x0B5636 tst.b -$5cf7(a5) */               cc = (int8_t)rd8(m, a[5] - 0x5CF7u);
    /* 0x0B563A bne.b $b563e */                   if (cc != 0) goto L0B563E;

L0B563C:
    /* 0x0B563C rts */                            a[7] += 4u;
    return 0;

L0B563E:
    /* 0x0B563E tst.b -$7f5c(a5) */               cc = (int8_t)rd8(m, a[5] - 0x7F5Cu);
    /* 0x0B5642 bmi.b $b563c */                   if (cc < 0) goto L0B563C;
    /* 0x0B5644 movem.l d0-d2/a0-a2, -(a7) */     push_long(m, r, a[2]);
    push_long(m, r, a[1]);
    push_long(m, r, a[0]);
    push_long(m, r, d[2]);
    push_long(m, r, d[1]);
    push_long(m, r, d[0]);
    /* 0x0B5648 tst.b $70a0(a5) */                cc = (int8_t)rd8(m, a[5] + 0x70A0u);
    /* 0x0B564C bne.b $b5688 */                   if (cc != 0) goto L0B5688;
    /* 0x0B564E move.w $1c(a7), d0 */             cc = (int16_t)(rd16(m, a[7] + 0x1Cu));
    d[0] = set_word(d[0], (uint16_t)((uint32_t)cc));
    /* 0x0B5652 bmi.b $b5688 */                   if (cc < 0) goto L0B5688;
    /* 0x0B5654 move.w $b5eb4.l, d2 */            d[2] = set_word(d[2], (uint16_t)(rd16(m, 0xB5EB4u)));
    /* 0x0B565A cmp.w d2, d0 */                   cc = (int64_t)(int16_t)d[0] - (int16_t)d[2];
    /* 0x0B565C bgt.b $b5688 */                   if (cc > 0) goto L0B5688;
    /* 0x0B565E lea.l $c00000.l, a1 */            a[1] = 0xC00000u;
    /* 0x0B5664 move.w $480(a1), d1 */            d[1] = set_word(d[1], (uint16_t)(rd16(m, a[1] + 0x480u)));
    /* 0x0B5668 lsr.w #$1, d1 */                  d[1] = set_word(d[1], (uint16_t)((uint16_t)d[1] >> 0x1u));
    /* 0x0B566A movea.l $709c(a5), a0 */          a[0] = rd32(m, a[5] + 0x709Cu);
    /* 0x0B566E movea.l (a0, d0.w * 4), a0 */     a[0] = rd32(m, a[0] + (uint32_t)(int16_t)d[0] * 4u);
    /* 0x0B5672 moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x0B5674 move.b (a0)+, d0 */               d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[0]));
    a[0] += 1u;
    /* 0x0B5676 move.w $b568e(pc, d0.w), d0 */    d[0] = set_word(d[0], (uint16_t)(rd16(m, 0xB568Eu + (uint32_t)(int16_t)d[0] * 2u)));
    /* 0x0B567A nop */                            (void)0;
    /* 0x0B567C nop */                            (void)0;
    /* 0x0B567E jsr $b568e(pc, d0.w) */           push_long(m, r, 0xB5682u);
    switch (0xB568Eu + (int16_t)d[0]) {
    case 0x0B5698u: if (Gl_0B5698(m, r) < 0) return -1; break;
    case 0x0B570Au: if (run_state(m, r, 0x0B570Au) < 0) return -1; break;
    case 0x0B574Eu: if (run_state(m, r, 0x0B574Eu) < 0) return -1; break;
    case 0x0B57BAu: if (run_state(m, r, 0x0B57BAu) < 0) return -1; break;
    case 0x0B57D0u: if (run_state(m, r, 0x0B57D0u) < 0) return -1; break;
    default: return -1;
    }
    /* 0x0B5682 add.w d1, d1 */                   d[1] = set_word(d[1], (uint16_t)(d[1] + d[1]));
    /* 0x0B5684 move.w d1, $480(a1) */            wr16(m, a[1] + 0x480u, d[1]);

L0B5688:
    /* 0x0B5688 movem.l (a7)+, d0-d2/a0-a2 */     d[0] = rd32(m, a[7]);
    d[1] = rd32(m, a[7] + 4u);
    d[2] = rd32(m, a[7] + 8u);
    a[0] = rd32(m, a[7] + 12u);
    a[1] = rd32(m, a[7] + 16u);
    a[2] = rd32(m, a[7] + 20u);
    a[7] += 24u;
    /* 0x0B568C rts */                            a[7] += 4u;
    return 0;

/* Local subroutine at 0x0B570A. */
L0B570A:
    /* 0x0B570A moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x0B570C move.b (a0), d0 */                d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[0]));
    /* 0x0B570E andi.w #$7f, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] & 0x7Fu));
    /* 0x0B5712 lea.l $70a2(a5), a2 */            a[2] = a[5] + 0x70A2u;
    /* 0x0B5716 move.b (a0), (a2, d0.w) */        wr8(m, a[2] + (uint32_t)(int16_t)d[0], rd8(m, a[0]));
    /* 0x0B571A lea.l $7122(a5), a2 */            a[2] = a[5] + 0x7122u;
    /* 0x0B571E move.w #$381, (a2)+ */            wr16(m, a[2], 0x381u);
    a[2] += 2u;
    /* 0x0B5722 move.b (a0), (a2)+ */             wr8(m, a[2], rd8(m, a[0]));
    a[2] += 1u;
    /* 0x0B5724 bsr.w $b55ea */                   push_long(m, r, 0x0B5728u);
    if (run_state(m, r, 0x0B55EAu) < 0) return -1;
    /* 0x0B5728 lea.l $7122(a5), a2 */            a[2] = a[5] + 0x7122u;
    /* 0x0B572C move.w #$486, (a2)+ */            wr16(m, a[2], 0x486u);
    a[2] += 2u;
    /* 0x0B5730 move.b (a0), (a2)+ */             wr8(m, a[2], rd8(m, a[0]));
    a[2] += 1u;
    /* 0x0B5732 move.b $1(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x1u));
    a[2] += 1u;
    /* 0x0B5736 bsr.w $b55ea */                   push_long(m, r, 0x0B573Au);
    if (run_state(m, r, 0x0B55EAu) < 0) return -1;
    /* 0x0B573A lea.l $7122(a5), a2 */            a[2] = a[5] + 0x7122u;
    /* 0x0B573E move.w #$488, (a2)+ */            wr16(m, a[2], 0x488u);
    a[2] += 2u;
    /* 0x0B5742 move.b (a0), (a2)+ */             wr8(m, a[2], rd8(m, a[0]));
    a[2] += 1u;
    /* 0x0B5744 move.b $2(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x2u));
    a[2] += 1u;
    /* 0x0B5748 bsr.w $b55ea */                   push_long(m, r, 0x0B574Cu);
    if (run_state(m, r, 0x0B55EAu) < 0) return -1;
    /* 0x0B574C rts */                            a[7] += 4u;
    return 0;

/* Local subroutine at 0x0B574E. */
L0B574E:
    /* 0x0B574E moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x0B5750 move.b (a0), d0 */                d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[0]));
    /* 0x0B5752 subi.w #$1, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] - 0x1u));
    /* 0x0B5756 asl.w #$3, d0 */                  d[0] = set_word(d[0], (uint16_t)(d[0] << 0x3u));
    /* 0x0B5758 add.b $2(a0), d0 */               d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[0] + rd8(m, a[0] + 0x2u));
    /* 0x0B575C pea.l $7075(a5, d0.w) */          push_long(m, r, a[5] + 0x7075u + (uint32_t)(int16_t)d[0]);
    /* 0x0B5762 move.b $7075(a5, d0.w), d0 */     cc = (int8_t)(rd8(m, a[5] + 0x7075u + (uint32_t)(int16_t)d[0]));
    d[0] = (d[0] & 0xffffff00u) | (uint8_t)((uint32_t)cc);
    /* 0x0B5768 beq.b $b577e */                   if (cc == 0) goto L0B577E;
    /* 0x0B576A lea.l $7122(a5), a2 */            a[2] = a[5] + 0x7122u;
    /* 0x0B576E move.w #$58f, (a2)+ */            wr16(m, a[2], 0x58Fu);
    a[2] += 2u;
    /* 0x0B5772 move.b (a0), (a2)+ */             wr8(m, a[2], rd8(m, a[0]));
    a[2] += 1u;
    /* 0x0B5774 move.b $2(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x2u));
    a[2] += 1u;
    /* 0x0B5778 move.b d0, (a2)+ */               wr8(m, a[2], d[0]);
    a[2] += 1u;
    /* 0x0B577A bsr.w $b55ea */                   push_long(m, r, 0x0B577Eu);
    if (run_state(m, r, 0x0B55EAu) < 0) return -1;

L0B577E:
    /* 0x0B577E lea.l $7122(a5), a2 */            a[2] = a[5] + 0x7122u;
    /* 0x0B5782 move.w #$68d, (a2)+ */            wr16(m, a[2], 0x68Du);
    a[2] += 2u;
    /* 0x0B5786 move.b (a0), (a2)+ */             wr8(m, a[2], rd8(m, a[0]));
    a[2] += 1u;
    /* 0x0B5788 move.b $2(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x2u));
    a[2] += 1u;
    /* 0x0B578C move.b $3(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x3u));
    a[2] += 1u;
    /* 0x0B5790 move.b $4(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x4u));
    a[2] += 1u;
    /* 0x0B5794 bsr.w $b55ea */                   push_long(m, r, 0x0B5798u);
    if (run_state(m, r, 0x0B55EAu) < 0) return -1;
    /* 0x0B5798 lea.l $7122(a5), a2 */            a[2] = a[5] + 0x7122u;
    /* 0x0B579C move.w #$68e, (a2)+ */            wr16(m, a[2], 0x68Eu);
    a[2] += 2u;
    /* 0x0B57A0 move.b (a0), (a2)+ */             wr8(m, a[2], rd8(m, a[0]));
    a[2] += 1u;
    /* 0x0B57A2 move.b $2(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x2u));
    a[2] += 1u;
    /* 0x0B57A6 move.b $5(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x5u));
    a[2] += 1u;
    /* 0x0B57AA move.b $1(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x1u));
    a[2] += 1u;
    /* 0x0B57AE bsr.w $b55ea */                   push_long(m, r, 0x0B57B2u);
    if (run_state(m, r, 0x0B55EAu) < 0) return -1;
    /* 0x0B57B2 movea.l (a7)+, a2 */              a[2] = rd32(m, a[7]);
    a[7] += 4u;
    /* 0x0B57B4 move.b $5(a0), (a2) */            wr8(m, a[2], rd8(m, a[0] + 0x5u));
    /* 0x0B57B8 rts */                            a[7] += 4u;
    return 0;

/* Local subroutine at 0x0B57BA. */
L0B57BA:
    /* 0x0B57BA moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x0B57BC move.b (a0)+, d0 */               d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[0]));
    a[0] += 1u;
    /* 0x0B57BE bra.b $b57ca */                   goto L0B57CA;

L0B57C0:
    /* 0x0B57C0 move.b (a0)+, (a1, d1.w) */       wr8(m, a[1] + (uint32_t)(int16_t)d[1], rd8(m, a[0]));
    a[0] += 1u;
    /* 0x0B57C4 addq.w #$1, d1 */                 d[1] = set_word(d[1], (uint16_t)(d[1] + 0x1u));
    /* 0x0B57C6 andi.w #$3ff, d1 */               d[1] = set_word(d[1], (uint16_t)(d[1] & 0x3FFu));

L0B57CA:
    /* 0x0B57CA dbra d0, $b57c0 */                d[0] = set_word(d[0], (uint16_t)(d[0] - 1u));
    if ((uint16_t)d[0] != 0xffffu) goto L0B57C0;
    /* 0x0B57CE rts */                            a[7] += 4u;
    return 0;

/* Local subroutine at 0x0B57D0. */
L0B57D0:
    /* 0x0B57D0 rts */                            a[7] += 4u;
    return 0;
}

int Gl_09B03C(const f3mem_t *m, f3regs_t *r)
{
    /* A normal call starts at the initializer. A saved PC can also
     * identify a later callback in the same ROM span. */
    uint32_t entry = r->pc;
    switch (entry) {
    case 0x09B0C0u:
    case 0x09B12Cu:
    case 0x09B198u:
    case 0x09B39Au:
    case 0x09B3FEu:
    case 0x09B758u:
    case 0x09B7BCu:
    case 0x09B842u:
    case 0x09B87Cu:
    case 0x09B8BEu:
    case 0x09B950u:
    case 0x09B9A6u:
    case 0x09B9C0u:
    case 0x09B9E4u:
    case 0x09BA24u:
    case 0x09BA4Eu:
    case 0x09BA8Cu:
    case 0x09BAB6u:
    case 0x09BAC6u:
    case 0x09BAE2u:
    case 0x09BC8Eu:
    case 0x09BCBAu:
    case 0x09BCD8u:
    case 0x09BCF0u:
    case 0x09BD42u:
    case 0x09BD72u:
    case 0x09BDA2u:
    case 0x09BDD0u:
    case 0x09BE04u:
    case 0x09BE50u:
    case 0x09BEAEu:
    case 0x09BF32u:
        break;
    default: entry = 0x09B03Cu; break;
    }
    uint32_t sp = r->a[7];
    int result = run_state(m, r, entry);
    /* The palette task returns through the scheduler on its selected stack. */
    if (result == 0 && (entry < 0x09B9A6u || entry >= 0x09BAC6u) && r->a[7] == sp + 4u)
        r->pc = rd32(m, sp) & 0xffffffu;
    return result;
}
