/* ROM 0x01BEFA: airborne state of the enemy physics 0x01BEAC: gravity from
 * the table 0x01BDD0 (or the scripted path 0x01C1E6 stepping +0x56) moves the
 * y position +0x0A and the vertical speed +0x40; landing sets script 3; past
 * the height +0x49 the per-object routine at +0x3A runs and the 2-bit drift
 * bytes +0x52/+0x53 pick one of four x updates. Rejoins the loop check
 * 0x01C032. */
#include "bb_auto.h"

/* per-object routine at +0x3A (jsr ([a4]) with every register saved). */
static int hook(const f3mem_t *m, f3regs_t *r, uint32_t a6, uint32_t ret)
{
    uint32_t a4 = a6 + 0x3Au, fn;
    f3regs_t sv;
    int i;

    r->a[4] = a4;                              /* 0x01BF7E lea $3a(a6),a4 */
    fn = rd32(m, a4);
    if (fn == 0u)                              /* 0x01BF82 tst.l (a4) ; 0x01BF84 beq */
        return 0;
    sv = *r;
    for (i = 0; i < 8; i++)                    /* 0x01BF86 movem.l d0-d7/a0-a6,-(a7) */
        wr32(m, r->a[7] - 60u + 4u * (uint32_t)i, r->d[i]);
    for (i = 0; i < 7; i++)
        wr32(m, r->a[7] - 28u + 4u * (uint32_t)i, r->a[i]);
    r->a[7] -= 60u;
    push_long(m, r, ret);                      /* 0x01BF8A jsr ([a4]) */
    if (fn == 0x00018D64u) {
        if (Bb_018D64(m, r) < 0)
            return -1;
    } else if (fn == 0x000BD71Cu) {
        if (Bb_0BD71C(m, r) < 0)
            return -1;
    } else if (fn == 0x000BDA2Au) {
        if (Bb_0BDA2A(m, r) < 0)
            return -1;
    } else
        return -1;
    sv.sr = r->sr;
    *r = sv;                                   /* 0x01BF8E movem.l (a7)+,d0-d7/a0-a6 */
    return 0;
}

int Bb_01BEFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0, v, d1, d2, h;
    uint16_t sp4c, k;
    uint32_t d0;

    sp4c = rd16(m, a6 + 0x4Cu);                /* 0x01BEFA tst.b $50(a6) ; 0x01BEFE bne 0x01BF1E */
    if (rd8(m, a6 + 0x50u) == 0u) {
        d0 = rd32(m, 0x0001BDD0u + (uint32_t)(int32_t)(int16_t)sp4c * 4u); /* 0x01BF00-0x01BF04 */
        v = rd32(m, a6 + 0x40u) + d0;          /* 0x01BF0C add.l d0,$40(a6) */
        wr32(m, a6 + 0x40u, v);
        d0 = v;                                /* 0x01BF10 move.l $40(a6),d0 */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d0); /* 0x01BF14 add.l d0,$a(a6) */
    } else {
        a0 = rd32(m, 0x0001C1E6u + (uint32_t)(int32_t)(int16_t)sp4c * 4u); /* 0x01BF1E-0x01BF22 */
        k = rd16(m, a6 + 0x56u);               /* 0x01BF28 move.w $56(a6),d0 */
        r->a[0] = a0;
        wr16(m, a6 + 0x56u, (uint16_t)(k + 1u)); /* 0x01BF2C addq.w #1,$56(a6) */
        d0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)k * 4u); /* 0x01BF30 */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d0); /* 0x01BF34 add.l d0,$a(a6) */
        wr32(m, a6 + 0x40u, d0);               /* 0x01BF38 move.l d0,$40(a6) */
        v = d0;
    }
    r->d[0] = d0;
    if (!(v & 0x80000000u)) {                  /* 0x01BF3C bmi 0x01BF54 */
        r->a[7] -= 4u; wr32(m, r->a[7], a6);   /* 0x01BF3E pea (a6) */
        r->a[7] -= 2u; wr16(m, r->a[7], 3u);   /* 0x01BF40 move.w #$3,-(a7) */
        push_long(m, r, 0x0001BF4Au);          /* 0x01BF44 jsr 0x01B308 */
        if (Bb_01B308(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x01BF4A adda.w #6,a7 */
        wr16(m, a6 + 0x16u, 3u);               /* 0x01BF4E move.w #$3,$16(a6) */
    }
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a6 + 0x0Au); /* 0x01BF54 move.w $a(a6),d0 */
    r->d[0] = d0;
    if (((uint8_t)d0 - rd8(m, a6 + 0x49u)) & 0x80u) { /* 0x01BF58 cmp.b $49(a6),d0 ; 0x01BF5C bmi 0x01BF70 */
        if (rd8(m, a6 + 1u) & 0x02u)           /* 0x01BF70 btst #1,$1(a6) ; 0x01BF76 beq */
            wr8(m, a6 + 0x52u, 0u);            /* 0x01BF78 clr.b $52(a6) */
        if (hook(m, r, a6, 0x0001BF8Eu) < 0)   /* 0x01BF7E-0x01BF8E */
            return -1;
        sp4c = rd16(m, a6 + 0x4Cu);            /* 0x01BF92 move.w $4c(a6),d0 */
        if (rd8(m, a6 + 0x50u) != 0u)          /* 0x01BF96 tst.b $50(a6) ; 0x01BF9A beq */
            d0 = rd32(m, 0x0001C61Au + (uint32_t)(int32_t)(int16_t)sp4c * 4u); /* 0x01BF9C */
        else
            d0 = rd32(m, 0x0001BE14u + (uint32_t)(int32_t)(int16_t)sp4c * 4u); /* 0x01BFA4 */
        r->d[0] = d0;
        d1 = rd8(m, a6 + 0x52u) & 3u;          /* 0x01BFAC bfextu $52(a6){6:2},d1 */
        d2 = rd8(m, a6 + 0x53u) & 3u;          /* 0x01BFB2 bfextu $53(a6){6:2},d2 */
        d1 = (d1 << 2) + d2;                   /* 0x01BFB8 lsl.w #2,d1 ; 0x01BFBA add.w d2,d1 */
        r->d[1] = d1; r->d[2] = d2;
        h = rd32(m, 0x0001BFC2u + d1 * 4u);    /* 0x01BFBC jmp ([$1bfc2,pc,d1.w*4]) */
        switch (h) {
        case 0x0001C002u:                      /* 0x01C002 sub.l d0,$6(a6) */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d0);
            break;
        case 0x0001C008u:                      /* 0x01C008 asr.l #1,d0 ; sub.l d0,$6(a6) */
            d0 = (uint32_t)((int32_t)d0 >> 1);
            r->d[0] = d0;
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d0);
            break;
        case 0x0001C010u:                      /* 0x01C010 add.l d0,$6(a6) */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0);
            break;
        case 0x0001C016u:                      /* 0x01C016 asr.l #1,d0 ; add.l d0,$6(a6) */
            d0 = (uint32_t)((int32_t)d0 >> 1);
            r->d[0] = d0;
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0);
            break;
        case 0x0001C032u:                      /* 0x01C032: no x update */
            break;
        default:
            return -1;
        }
    } else {
        r->a[7] -= 4u; wr32(m, r->a[7], a6);   /* 0x01BF5E pea (a6) */
        r->a[7] -= 2u; wr16(m, r->a[7], 3u);   /* 0x01BF60 move.w #$3,-(a7) */
        push_long(m, r, 0x0001BF68u);          /* 0x01BF64 jsr 0x01BE54 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x01BF68 adda.w #6,a7 */
    }
    return 0;                                  /* 0x01BF6C / 0x01C01C bra.w 0x01C032 */
}
