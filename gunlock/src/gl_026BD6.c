/* ROM 0x026BD6: clamp shot level A4+0x82 and spawn player shot via 0x0273BC */
#include "gl_auto.h"

/* ROM 0x0B562A: queue sound effect ID (word at SP+4) into sound DPRAM */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0B562A tst.b -$5d1c(a5) ; bmi.b $b563e */
    if ((rd8(m, r->a[5] - 0x5D1Cu) & 0x80u) == 0u) {
        /* 0x0B5630 tst.b -$5d50(a5) ; beq.b $b563c ; tst.b -$5cf7(a5) ; bne.b $b563e */
        if (rd8(m, r->a[5] - 0x5D50u) == 0u || rd8(m, r->a[5] - 0x5CF7u) == 0u) {
            /* 0x0B563C rts */
            r->a[7] += 4u;
            return 0;
        }
    }
    /* 0x0B563E tst.b -$7f5c(a5) ; bmi.b $b563c */
    if ((rd8(m, r->a[5] - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0B5644..0x0B568C (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x0273BC: allocate shot slot and spawn player shot */
static int sGl_0273BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a1;
    uint16_t d2w, d3w, d6w, d7w;
    uint32_t d0, d1, d6;

    /* 0x0273BC movem.l d0-d3/d6-d7/a0,-(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    d0 = r->d[0];
    d1 = r->d[1];
    d2w = (uint16_t)r->d[2];
    d3w = (uint16_t)r->d[3];

    /* 0x0273C0 tst.w d3 ; bne.b $273d6 */
    if (d3w == 0u) {
        /* 0x0273C4 move.w #$4000,d3 ; addq.w #$1,-$30c8(a5) ; move.w -$30c8(a5),d6 ; lea.l -$32d8(a5),a1 */
        d3w = 0x4000u;
        d6w = (uint16_t)(rd16(m, r->a[5] - 0x30C8u) + 1u);
        wr16(m, r->a[5] - 0x30C8u, d6w);
        a1 = r->a[5] - 0x32D8u;
    } else {
        /* 0x0273D6 move.w #$8000,d3 ; addq.w #$1,-$30c6(a5) ; move.w -$30c6(a5),d6 ; lea.l -$31c8(a5),a1 */
        d3w = 0x8000u;
        d6w = (uint16_t)(rd16(m, r->a[5] - 0x30C6u) + 1u);
        wr16(m, r->a[5] - 0x30C6u, d6w);
        a1 = r->a[5] - 0x31C8u;
    }

    /* 0x0273E6 move.w #$7,d7 */
    d7w = 7u;
    for (;;) {
        /* 0x0273EA tst.w (a1) ; bmi.b $27400 */
        if ((rd16(m, a1) & 0x8000u) != 0u) {
            break;
        }
        /* 0x0273EE lea.l $20(a1),a1 ; dbra d7,$273ea */
        a1 += 0x20u;
        d7w = (uint16_t)(d7w - 1u);
        if (d7w == 0xFFFFu) {
            /* 0x0273F6 movem.l (a7)+,d0-d3/d6-d7/a0 ; suba.l a1,a1 ; tst.l a1 ; rts */
            r->d[0] = rd32(m, r->a[7]);
            r->d[1] = rd32(m, r->a[7] + 0x04u);
            r->d[2] = rd32(m, r->a[7] + 0x08u);
            r->d[3] = rd32(m, r->a[7] + 0x0Cu);
            r->d[6] = rd32(m, r->a[7] + 0x10u);
            r->d[7] = rd32(m, r->a[7] + 0x14u);
            r->a[0] = rd32(m, r->a[7] + 0x18u);
            r->a[1] = 0u;
            r->a[7] += 0x20u;
            return 0;
        }
    }

    /* 0x027400 add.w d6,d6 ; andi.w #$f,d6 ; move.w d6,(a1) */
    d6w = (uint16_t)((d6w + d6w) & 0x0Fu);
    wr16(m, a1, d6w);
    /* 0x027408 move.b #$3,$2(a1) ; sf.b $3(a1) */
    wr8(m, a1 + 2u, 3u);
    wr8(m, a1 + 3u, 0u);
    /* 0x027412 cmpi.w #$5,d2 ; bls.b $2741a ; moveq #$5,d2 */
    if (d2w > 5u) {
        d2w = 5u;
    }
    /* 0x02741A move.w d2,$4(a1) */
    wr16(m, a1 + 4u, d2w);

    /* 0x02741E tst.w d3 ; bmi.b $27436 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    r->a[1] = a1;

    if ((d3w & 0x8000u) == 0u) {
        /* 0x027422 move.b d2,-$30c4(a5) ; move.w $27530(pc,d2.w*2),-(a7) ; jsr $b562a.l */
        wr8(m, r->a[5] - 0x30C4u, (uint8_t)d2w);
        push_word(m, r, rd16(m, 0x00027530u + (uint32_t)(int32_t)(int16_t)d2w * 2u));
        push_long(m, r, 0x00027432u);
        if (sGl_0B562A(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;
    } else if (rd8(m, r->a[5] - 0x30C4u) != (uint8_t)d2w) {
        uint16_t sfx;
        if ((rd8(m, r->a[5] - 0x30C4u) & 0x80u) != 0u) {
            sfx = rd16(m, 0x00027530u + (uint32_t)(int32_t)(int16_t)d2w * 2u);
        } else {
            sfx = rd16(m, 0x0002753Cu + (uint32_t)(int32_t)(int16_t)d2w * 2u);
        }
        push_word(m, r, sfx);
        push_long(m, r, 0x0002744Eu);
        if (sGl_0B562A(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;
    }

    /* 0x027460 move.w d2,d6 ; lsl.w #$3,d6 ; lea.l $274c4(pc,d6.w*2),a0 ; nop */
    d6w = (uint16_t)(d2w << 3);
    a0 = 0x000274C4u + (uint32_t)(int32_t)(int16_t)d6w * 2u;
    /* 0x02746A tst.b -$5d1a(a5) ; beq.b $27480 ; tst.b -$5d18(a5) ; beq.b $27480 */
    if (rd8(m, r->a[5] - 0x5D1Au) != 0u && rd8(m, r->a[5] - 0x5D18u) != 0u) {
        /* 0x027476 addq.l #$2,a0 ; add.w $27524(pc,d2.w*2),d3 */
        a0 += 2u;
        d3w = (uint16_t)(d3w + rd16(m, 0x00027524u + (uint32_t)(int32_t)(int16_t)d2w * 2u));
    } else {
        /* 0x027480 add.w (a0)+,d3 */
        d3w = (uint16_t)(d3w + rd16(m, a0));
        a0 += 2u;
    }
    /* 0x027482 move.w d3,$6(a1) ; move.l d0,$8(a1) */
    wr16(m, a1 + 6u, d3w);
    wr32(m, a1 + 8u, d0);
    /* 0x02748A move.w (a0)+,d6 ; ext.l d6 ; asl.l #$8,d6 ; add.l d6,d1 ; move.l d1,$c(a1) */
    d6 = (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    a0 += 2u;
    d6 <<= 8;
    d1 += d6;
    wr32(m, a1 + 0x0Cu, d1);
    /* 0x027496 moveq #$0,d6 ; move.w (a0)+,d6 ; lsl.l #$8,d6 ; move.l d6,$10(a1) */
    d6 = (uint32_t)rd16(m, a0) << 8;
    a0 += 2u;
    wr32(m, a1 + 0x10u, d6);
    /* 0x0274A0 moveq #$0,d6 ; move.w (a0)+,d6 ; lsl.l #$8,d6 ; move.l d6,$14(a1) */
    d6 = (uint32_t)rd16(m, a0) << 8;
    a0 += 2u;
    wr32(m, a1 + 0x14u, d6);
    /* 0x0274AA moveq #$0,d6 ; move.w (a0)+,d6 ; lsl.l #$8,d6 ; move.l d6,$18(a1) */
    d6 = (uint32_t)rd16(m, a0) << 8;
    a0 += 2u;
    wr32(m, a1 + 0x18u, d6);
    /* 0x0274B4 move.w (a0)+,$1c(a1) ; move.w (a0)+,$1e(a1) */
    wr16(m, a1 + 0x1Cu, rd16(m, a0));
    a0 += 2u;
    wr16(m, a1 + 0x1Eu, rd16(m, a0));
    a0 += 2u;

    /* 0x0274BC movem.l (a7)+,d0-d3/d6-d7/a0 ; tst.l a1 ; rts */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 0x04u);
    r->d[2] = rd32(m, r->a[7] + 0x08u);
    r->d[3] = rd32(m, r->a[7] + 0x0Cu);
    r->d[6] = rd32(m, r->a[7] + 0x10u);
    r->d[7] = rd32(m, r->a[7] + 0x14u);
    r->a[0] = rd32(m, r->a[7] + 0x18u);
    r->a[1] = a1;
    r->a[7] += 0x20u;
    return 0;
}

int Gl_026BD6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w;

    /* 0x026BD6 moveq #$0,d2 ; move.b $82(a4),d2 */
    d2w = rd8(m, r->a[4] + 0x82u);
    /* 0x026BDC cmpi.w #$5,d2 ; bls.b $26be4 ; moveq #$5,d2 */
    if (d2w > 5u) {
        d2w = 5u;
    }
    r->d[2] = d2w;
    /* 0x026BE4 move.l $8(a4),d0 ; move.l $c(a4),d1 ; move.w (a4),d3 */
    r->d[0] = rd32(m, r->a[4] + 0x08u);
    r->d[1] = rd32(m, r->a[4] + 0x0Cu);
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4]));
    /* 0x026BEE jsr $273bc(pc) */
    push_long(m, r, 0x00026BF2u);
    if (sGl_0273BC(m, r) < 0) {
        return -1;
    }
    /* 0x026BF2 beq.b $26bf8 ; clr.w $a0(a4) */
    if (r->a[1] != 0u) {
        wr16(m, r->a[4] + 0xA0u, 0u);
    }
    /* 0x026BF8 rts */
    r->a[7] += 4u;
    return 0;
}
