/* ROM 0x15A3A4: second half of the platform-bounce step of a stage actor
 * (entered by fall-through from 0x15A314, so the D5/A0/A2 frame pushed there is
 * already on the stack; A2 = the actor record).  It subtracts the vertical step
 * D0 from the long at A2+0x18, probes the tile under (D2.w,D5.w) with 0x0BD516
 * and, while the actor is still above ground, rewrites the vertical step at
 * A2+0x06 from the tile-height row found in the descending table at
 * long[A5+0x984] (long at A2+0x1C negative) or the ascending one at
 * long[A5+0x988] (otherwise).  It then damps A2+0x1C and A2+0x18 by a quarter,
 * mirrors the step at A2+0x18 unless A5-0x785E{2:2} is set, and either lands
 * (both residual speeds <= 6 in magnitude, A2+0x20 cleared) or hands the actor
 * to 0x15A452.  It ends by popping D5/A0/A2 from the caller's frame and rts. */
#include "ea_auto.h"

/* 0x0BD5D8: walk the strip table at long[A5+0x984].  D0.w is first reduced to
 * the bucket (D0.w - w[A5+0x998]) >> 2 and D1.w to (D1.w - w[A5+0x99A]) >> 1;
 * an unsigned compare against w[A5+0x99C] / w[A5+0x99E] leaves D0.w = 0x8000
 * and A0 = 0x0BD5AE.  On a hit D0.w becomes the row key and A0 one word past
 * it plus its own offset word.  D2 is scratch here (saved on the stack). */
static void ea_bd5d8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], a0, idx;

    wr16(m, sp - 2u, (uint16_t)d2);              /* 0x0BD5D8 move.w d2,-(a7) */
    sp -= 2u;

    /* 0x0BD5DA sub.w $998(a5),d0 ; 0x0BD5DE asr.w #2,d0 ;
     * 0x0BD5E0 cmp.w $99c(a5),d0 ; 0x0BD5E4 bcc.b $bd612 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u)));
    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 2));
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu))
        goto miss;

    /* 0x0BD5E6 move.w d1,d2 ; 0x0BD5E8 sub.w $99a(a5),d2 ;
     * 0x0BD5EC asr.w #1,d2 ; 0x0BD5EE cmp.w $99e(a5),d2 ; 0x0BD5F2 bcc.b */
    d2 = set_word(d2, (uint16_t)d1);
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x099Au)));
    d2 = set_word(d2, (uint16_t)((int16_t)(uint16_t)d2 >> 1));
    if ((uint16_t)d2 >= rd16(m, a5 + 0x099Eu))
        goto miss;

    /* 0x0BD5F4 movea.l $984(a5),a0 */
    a0 = rd32(m, a5 + 0x0984u);

    /* 0x0BD5F8 move.w (a0,d0.w*2),d0 ; 0x0BD5FC neg.w d0 ;
     * 0x0BD5FE adda.w -2(a0,d0.w*2),a0 ; 0x0BD602 subq.w #4,a0 */
    idx = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    d0 = set_word(d0, rd16(m, a0 + idx * 2u));
    d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));
    idx = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + idx * 2u - 2u);
    a0 -= 4u;

    /* 0x0BD604 addq.w #4,a0 ; 0x0BD606 cmp.w (a0),d1 ; 0x0BD608 blt.b $bd604:
     * advance while the row key lies above D1.w */
    do {
        a0 += 4u;
    } while ((int16_t)rd16(m, a0) > (int16_t)(uint16_t)d1);

    /* 0x0BD60A move.w (a0)+,d0 ; 0x0BD60C adda.w (a0),a0 */
    d0 = set_word(d0, rd16(m, a0));
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    goto done;

miss:
    /* 0x0BD612 move.w #$8000,d0 ; 0x0BD616 movea.l #$bd5ae,a0 */
    d0 = set_word(d0, 0x8000u);
    a0 = 0x000BD5AEu;

done:
    /* 0x0BD60E move.w (a7)+,d2 ; 0x0BD610 rts */
    r->d[0] = d0;
    r->d[2] = set_word(d2, rd16(m, sp));
    r->a[0] = a0;
    r->a[7] = sp + 2u + 4u;
}

/* 0x0BD642: the same walk on the table at long[A5+0x988]: advance while the
 * row key lies below D1.w; out of range gives D0.w = 0x7FFF. */
static void ea_bd642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], a0, idx;

    wr16(m, sp - 2u, (uint16_t)d2);              /* 0x0BD642 move.w d2,-(a7) */
    sp -= 2u;

    /* 0x0BD644 sub.w $998(a5),d0 ; asr.w #2 ; cmp.w $99c(a5),d0 ;
     * 0x0BD64E bcc.b $bd67c */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u)));
    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 2));
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu))
        goto miss;

    /* 0x0BD650 move.w d1,d2 ; sub.w $99a(a5),d2 ; asr.w #1 ;
     * 0x0BD658 cmp.w $99e(a5),d2 ; 0x0BD65C bcc.b */
    d2 = set_word(d2, (uint16_t)d1);
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x099Au)));
    d2 = set_word(d2, (uint16_t)((int16_t)(uint16_t)d2 >> 1));
    if ((uint16_t)d2 >= rd16(m, a5 + 0x099Eu))
        goto miss;

    /* 0x0BD65E movea.l $988(a5),a0 */
    a0 = rd32(m, a5 + 0x0988u);

    /* 0x0BD662 move.w (a0,d0.w*2),d0 ; neg.w d0 ;
     * 0x0BD668 adda.w -2(a0,d0.w*2),a0 ; 0x0BD66C subq.w #4,a0 */
    idx = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    d0 = set_word(d0, rd16(m, a0 + idx * 2u));
    d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));
    idx = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + idx * 2u - 2u);
    a0 -= 4u;

    /* 0x0BD66E addq.w #4,a0 ; 0x0BD670 cmp.w (a0),d1 ; 0x0BD672 bgt.b $bd66e:
     * advance while the row key lies below D1.w */
    do {
        a0 += 4u;
    } while ((int16_t)rd16(m, a0) < (int16_t)(uint16_t)d1);

    /* 0x0BD674 move.w (a0)+,d0 ; 0x0BD676 adda.w (a0),a0 */
    d0 = set_word(d0, rd16(m, a0));
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    goto done;

miss:
    /* 0x0BD67C move.w #$7fff,d0 ; 0x0BD680 movea.l #$bd5ae,a0 */
    d0 = set_word(d0, 0x7FFFu);
    a0 = 0x000BD5AEu;

done:
    /* 0x0BD678 move.w (a7)+,d2 ; 0x0BD67A rts */
    r->d[0] = d0;
    r->d[2] = set_word(d2, rd16(m, sp));
    r->a[0] = a0;
    r->a[7] = sp + 2u + 4u;
}

int Ea_15A3A4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];                 /* frame: d5, a0, a2, return PC */
    const uint32_t a2 = r->a[2];
    int16_t s;

    /* 0x15A3A4 sub.l d0,$18(a2) */
    wr32(m, a2 + 0x18u, rd32(m, a2 + 0x18u) - r->d[0]);

    /* 0x15A3A8 move.w d5,d1 ; 0x15A3AA move.w d2,d0 ; 0x15A3AC jsr $bd516.l.
     * 0x0BD516 leaves D0.w = 0 when the probed tile bit is clear and 0xFFFF
     * when it is set. */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[5]);
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);
    push_long(m, r, 0x15A3B2u);
    Ea_0BD516(m, r);

    /* 0x15A3B2 beq.w $15a434 */
    if ((uint16_t)r->d[0] == 0u)
        goto L_A434;

    /* 0x15A3B6 move.w $2(a2),d4 */
    r->d[4] = set_word(r->d[4], rd16(m, a2 + 0x02u));

    /* 0x15A3BA tst.l $1c(a2) ; 0x15A3BE bpl.b $15a3d0 */
    if ((int32_t)rd32(m, a2 + 0x1Cu) < 0) {
        /* 0x15A3C0 move.w d3,d1 ; 0x15A3C2 move.w d4,d0 ;
         * 0x15A3C4 jsr $bd5d8.l ; 0x15A3CA addq.w #1,d0 ;
         * 0x15A3CC add.w d0,d0 ; 0x15A3CE bra.b $15a3de */
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]);
        push_long(m, r, 0x15A3CAu);
        ea_bd5d8(m, r);
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0]));
    } else {
        /* 0x15A3D0 move.w d3,d1 ; 0x15A3D2 move.w d4,d0 ;
         * 0x15A3D4 jsr $bd642.l ; 0x15A3DA subq.w #1,d0 ;
         * 0x15A3DC add.w d0,d0 */
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]);
        push_long(m, r, 0x15A3DAu);
        ea_bd642(m, r);
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0]));
    }

    /* 0x15A3DE swap d0 ; 0x15A3E0 clr.w d0: the doubled delta lands in the
     * high word.  0x15A3E2 neg.l $6(a2) ; 0x15A3E6 add.l d0,$6(a2) */
    r->d[0] = (uint32_t)(uint16_t)r->d[0] << 16;
    wr32(m, a2 + 0x06u, 0u - rd32(m, a2 + 0x06u));
    wr32(m, a2 + 0x06u, rd32(m, a2 + 0x06u) + r->d[0]);

    /* 0x15A3EA move.w $1c(a2),d0 ; 0x15A3EE asr.w #2,d0 ;
     * 0x15A3F0 sub.w d0,$1c(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x1Cu));
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)(uint16_t)r->d[0] >> 2));
    wr16(m, a2 + 0x1Cu, (uint16_t)(rd16(m, a2 + 0x1Cu) - (uint16_t)r->d[0]));

    /* 0x15A3F4 neg.w $1c(a2) */
    wr16(m, a2 + 0x1Cu, (uint16_t)(0u - rd16(m, a2 + 0x1Cu)));

    /* 0x15A3F8 move.w $18(a2),d0 ; 0x15A3FC asr.w #2,d0 ;
     * 0x15A3FE sub.w d0,$1c(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x18u));
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)(uint16_t)r->d[0] >> 2));
    wr16(m, a2 + 0x1Cu, (uint16_t)(rd16(m, a2 + 0x1Cu) - (uint16_t)r->d[0]));

    /* 0x15A402 bftst -$785e(a5){2:2} ; 0x15A408 bne.b $15a40e: bits 2..3
     * counted from the MSB of the byte at A5-0x785E (mask 0x30). */
    if ((rd8(m, a5 - 0x785Eu) & 0x30u) == 0u)
        wr32(m, a2 + 0x18u, 0u - rd32(m, a2 + 0x18u));  /* 0x15A40A neg.l */

    /* 0x15A40E move.w $18(a2),d0 ; 0x15A412 tst.w d0 ;
     * 0x15A414 bge.b $15a418 ; 0x15A416 neg.w d0 ;
     * 0x15A418 cmpi.w #6,d0 ; 0x15A41C bgt.w $15a434 */
    s = (int16_t)rd16(m, a2 + 0x18u);
    if (s < 0)
        s = (int16_t)(0u - (uint16_t)s);
    r->d[0] = set_word(r->d[0], (uint16_t)s);
    if (s > 6)
        goto L_A434;

    /* 0x15A420 move.w $1c(a2),d0 ; 0x15A424 tst.w d0 ;
     * 0x15A426 bge.b $15a42a ; 0x15A428 neg.w d0 ;
     * 0x15A42A cmpi.w #6,d0 ; 0x15A42E bgt.w $15a434 */
    s = (int16_t)rd16(m, a2 + 0x1Cu);
    if (s < 0)
        s = (int16_t)(0u - (uint16_t)s);
    r->d[0] = set_word(r->d[0], (uint16_t)s);
    if (s > 6)
        goto L_A434;

    /* 0x15A432 bra.b $15a446: landed, clear the pending flag at A2+0x20. */
    wr16(m, a2 + 0x20u, 0u);                            /* 0x15A446 */
    goto epilogue_landed;

L_A434:
    /* 0x15A434 tst.w $22(a2) ; 0x15A438 bne.w $15a440 ; 0x15A43C bsr.w $15a452 */
    if (rd16(m, a2 + 0x22u) == 0u) {
        push_long(m, r, 0x15A440u);
        Ea_15A452(m, r);
    }

    /* 0x15A440 movem.l (a7)+,d5/a0/a2 ; 0x15A444 rts */
    r->d[5] = rd32(m, sp + 0u);
    r->a[0] = rd32(m, sp + 4u);
    r->a[2] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u;
    r->pc = 0x15A444u;
    return 0;

epilogue_landed:
    /* 0x15A44C movem.l (a7)+,d5/a0/a2 ; 0x15A450 rts */
    r->d[5] = rd32(m, sp + 0u);
    r->a[0] = rd32(m, sp + 4u);
    r->a[2] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u;
    r->pc = 0x15A450u;
    return 0;
}
