/* ROM 0x0746C8: initialize trail/beam burst object at A4, step first segment via 0x048FA0, queue renderer 0x0748F2 via 0x02947A, and tail-jump to 0x074BCC. */
#include "gl_auto.h"

/* 0x049E5C: clear animation flag at (A3) and word at A3+2, store byte D0 at A3+1. */
static void s049E5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    wr8(m, a3 + 0x0000u, 0u);                     /* 0x049E5C sf.b (a3) */
    wr8(m, a3 + 0x0001u, (uint8_t)r->d[0]);       /* 0x049E5E move.b d0,$1(a3) */
    wr16(m, a3 + 0x0002u, 0u);                    /* 0x049E62 clr.w $2(a3) */
    r->a[7] += 4u;                                /* 0x049E66 rts */
}

/* 0x048FA0: 8-octant (sin, cos) vector lookup scaled by speed D1 into (D0, D1). */
static void s048FA0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = d1w;
    uint16_t d0w;
    uint8_t d0b;
    uint32_t a0;

    /* 0x048FA0..0x048FA6 */
    d1w = (uint16_t)(((uint16_t)(d1w << 2) + d2w) << 3);
    r->d[1] = set_word(r->d[1], d1w);

    /* 0x048FA8..0x048FB0 */
    d0b = (uint8_t)(r->d[0] + 4u);
    d0w = (uint16_t)(d0b & 0xF8u);
    d0b = (uint8_t)d0w;
    d2w = (uint16_t)(d0w >> 5);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[2] = set_word(r->d[2], d2w);

    /* 0x048FB2 jmp ([$48fb8,pc,d2.w*4]) */
    switch (d2w) {
    case 0u:                                      /* 0x048FD8 */
        d0w = (uint16_t)(d0w + d1w);
        r->d[0] = set_word(r->d[0], d0w);
        a0 = 0x049078u + (uint32_t)(int32_t)(int16_t)d0w;
        r->d[0] = rd32(m, a0);
        r->d[1] = rd32(m, a0 + 4u);
        r->a[0] = a0 + 4u;
        break;
    case 1u:                                      /* 0x048FE6 */
        d0b = (uint8_t)((uint8_t)(-(int8_t)d0b) + 0x40u);
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b);
        d0w = (uint16_t)(d0w + d1w);
        a0 = 0x049078u + (uint32_t)(int32_t)(int16_t)d0w;
        r->d[1] = rd32(m, a0);
        r->d[0] = rd32(m, a0 + 4u);
        r->a[0] = a0 + 4u;
        break;
    case 2u:                                      /* 0x048FFA */
        d0b = (uint8_t)(d0b - 0x40u);
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b);
        d0w = (uint16_t)(d0w + d1w);
        a0 = 0x049078u + (uint32_t)(int32_t)(int16_t)d0w;
        r->d[1] = rd32(m, a0);
        r->d[0] = (uint32_t)(-(int32_t)rd32(m, a0 + 4u));
        r->a[0] = a0 + 4u;
        break;
    case 3u:                                      /* 0x04900E */
        d0b = (uint8_t)((uint8_t)(-(int8_t)d0b) + 0x80u);
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b);
        d0w = (uint16_t)(d0w + d1w);
        a0 = 0x049078u + (uint32_t)(int32_t)(int16_t)d0w;
        r->d[0] = (uint32_t)(-(int32_t)rd32(m, a0));
        r->d[1] = rd32(m, a0 + 4u);
        r->a[0] = a0 + 4u;
        break;
    case 4u:                                      /* 0x049024 */
        d0b = (uint8_t)(d0b - 0x80u);
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b);
        d0w = (uint16_t)(d0w + d1w);
        a0 = 0x049078u + (uint32_t)(int32_t)(int16_t)d0w;
        r->d[0] = (uint32_t)(-(int32_t)rd32(m, a0));
        r->d[1] = (uint32_t)(-(int32_t)rd32(m, a0 + 4u));
        r->a[0] = a0 + 4u;
        break;
    case 5u:                                      /* 0x04903A */
        d0b = (uint8_t)((uint8_t)(-(int8_t)d0b) + 0xC0u);
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b);
        d0w = (uint16_t)(d0w + d1w);
        a0 = 0x049078u + (uint32_t)(int32_t)(int16_t)d0w;
        r->d[1] = (uint32_t)(-(int32_t)rd32(m, a0));
        r->d[0] = (uint32_t)(-(int32_t)rd32(m, a0 + 4u));
        r->a[0] = a0 + 4u;
        break;
    case 6u:                                      /* 0x049052 */
        d0b = (uint8_t)(d0b - 0xC0u);
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b);
        d0w = (uint16_t)(d0w + d1w);
        a0 = 0x049078u + (uint32_t)(int32_t)(int16_t)d0w;
        r->d[1] = (uint32_t)(-(int32_t)rd32(m, a0));
        r->d[0] = rd32(m, a0 + 4u);
        r->a[0] = a0 + 4u;
        break;
    default:                                      /* 0x049066 */
        d0b = (uint8_t)(-(int8_t)d0b);
        d0w = (uint16_t)((d0w & 0xFF00u) | d0b);
        d0w = (uint16_t)(d0w + d1w);
        a0 = 0x049078u + (uint32_t)(int32_t)(int16_t)d0w;
        r->d[0] = rd32(m, a0);
        r->d[1] = (uint32_t)(-(int32_t)rd32(m, a0 + 4u));
        r->a[0] = a0 + 4u;
        break;
    }

    r->a[7] += 4u;                                /* rts */
}

int Gl_0746C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a3, d0, d1, d2, d3;
    uint16_t d7;

    /* 0x0746C8 tst.b -$34ef(a5) ; 0x0746CC beq.w $748ee */
    if (rd8(m, a5 - 0x34EFu) == 0u)
        goto L748EE;
    /* 0x0746D0 tst.w -$5ce4(a5) ; 0x0746D4 bne.w $748ee */
    if (rd16(m, a5 - 0x5CE4u) != 0u)
        goto L748EE;

    /* 0x0746D8..0x0746F4 */
    wr32(m, a4 + 0x0004u, 0x00074734u);
    wr16(m, a4 + 0x0034u, 0x001Fu);
    wr8(m, a4 + 0x0037u, 0u);
    wr8(m, a4 + 0x0036u, 0u);
    wr8(m, a4 + 0x0040u, rd8(m, a4 + 0x0038u));
    wr16(m, a4 + 0x0046u, 0x00E0u);

    /* 0x0746FA..0x074706 clear 32 slot flags at A4+0x60 */
    d7 = 0x001Fu;
    a3 = a4 + 0x0060u;
    do {
        wr8(m, a3, 0u);                           /* 0x074700 sf.b (a3) */
        a3 += 8u;                                 /* 0x074702 lea.l $8(a3),a3 */
        d7 = (uint16_t)(d7 - 1u);                 /* 0x074706 dbra d7,$74700 */
    } while (d7 != 0xFFFFu);

    /* 0x07470A movem.l $8(a4),d0-d1 ; 0x074710 movem.l d0-d1,$28(a4) */
    d0 = rd32(m, a4 + 0x0008u);
    d1 = rd32(m, a4 + 0x000Cu);
    wr32(m, a4 + 0x0028u, d0);
    wr32(m, a4 + 0x002Cu, d1);

    /* 0x074716 moveq #$0,d0 ; 0x074718 lea.l $30(a4),a3 ; 0x07471C jsr $49e5c.l */
    r->d[0] = 0u;
    r->a[3] = a4 + 0x0030u;
    push_long(m, r, 0x00074722u);
    s049E5C(m, r);

    /* 0x074722 subi.l #$800,$c(a4) ; 0x07472A moveq #$1f,d7 ; 0x07472C lea.l $60(a4),a3 */
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) - 0x00000800u);
    d7 = 0x001Fu;
    a3 = a4 + 0x0060u;

    /* 0x074802 move.b $38(a4),d0 ; 0x074806 move.w #$10,d1 ; 0x07480A jsr $48fa0.l */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u);
    r->d[1] = set_word(r->d[1], 0x0010u);
    push_long(m, r, 0x00074810u);
    s048FA0(m, r);

    /* 0x074810..0x074824 */
    d0 = r->d[0];
    d1 = r->d[1];
    d2 = (uint32_t)((int32_t)d0 >> 1) + rd32(m, a4 + 0x0008u);
    d3 = (uint32_t)((int32_t)d1 >> 1) + rd32(m, a4 + 0x000Cu);
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + d0);
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + d1);
    r->d[2] = d2;
    r->d[3] = d3;

    /* 0x074828..0x074870 */
    do {
        if (rd8(m, a3) == 0u && rd8(m, a4 + 0x0036u) == 0u) {
            /* 0x074834..0x07484E */
            wr8(m, a4 + 0x0036u, 0xFFu);
            wr8(m, a3, 1u);
            wr8(m, a3 + 1u, rd8(m, a4 + 0x0038u));
            d2 = (uint32_t)((int32_t)d2 >> 8);
            d3 = (uint32_t)((int32_t)d3 >> 8);
            r->d[2] = d2;
            r->d[3] = d3;
            wr16(m, a3 + 2u, (uint16_t)d2);
            wr16(m, a3 + 4u, (uint16_t)d3);
            wr16(m, a3 + 6u, 0u);
        }
        /* 0x074852 cmpi.b #$b,(a3) ; 0x074856 bcs.b $7486c */
        if (rd8(m, a3) >= 0x0Bu) {
            /* 0x074858 (no capture reaches it yet, not counted) */
            r->d[0] = (uint32_t)((int32_t)(int16_t)rd16(m, a3 + 2u) << 8);
            r->d[1] = (uint32_t)((int32_t)(int16_t)rd16(m, a3 + 4u) << 8);
            push_long(m, r, 0x0007486Cu);
            if (Gl_0258D8(m, r) < 0)
                return -1;
        }
        a3 += 8u;                                 /* 0x07486C lea.l $8(a3),a3 */
        d7 = (uint16_t)(d7 - 1u);                 /* 0x074870 dbra d7,$74828 */
    } while (d7 != 0xFFFFu);

    r->a[3] = a3;
    r->d[7] = set_word(r->d[7], d7);

    /* 0x074874 move.w #$100,d0 ; 0x074878 lea.l $748f2(pc),a0 ; 0x07487C jsr $2947a.l */
    r->d[0] = set_word(r->d[0], 0x0100u);
    r->a[0] = 0x000748F2u;
    push_long(m, r, 0x00074882u);
    if (Gl_02947A(m, r) < 0)
        return -1;

    /* 0x074882 movem.l $28(a4),d0-d1 ; 0x074888 lea.l $30(a4),a3 ; 0x07488C jmp $74bcc(pc) */
    r->d[0] = rd32(m, a4 + 0x0028u);
    r->d[1] = rd32(m, a4 + 0x002Cu);
    r->a[3] = a4 + 0x0030u;
    return Gl_074BCC(m, r);

L748EE:
    /* 0x0748EE (no capture reaches it yet, not counted) */
    wr16(m, a4, 0u);
    r->a[7] = sp + 4u;
    return 0;
}
