/* ROM 0x009612: tile/character viewer input loop (adjust scroll/count/palette bank via Kk_009952, redraw via Kk_0096BE/0x0095EA/0x0095F8, exit to 0x0096E2), yielding via 0x000A86.
 * ROM 0x009646: Ghidra's separate entry for the immediate word ($0001) of the cmpi.b #$1,$1399(a5) at 0x009644, mid-instruction inside this routine (covered by this translation).
 */
#include "kk_auto.h"

/* ROM 0x0022B2: write inline null-terminated byte string after return address as words to -(A0) with D6 high byte, advancing return address to even boundary. */
static void sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                /* 0x0022B2 movea.l (a7), a1 */
    uint32_t a0 = r->a[0];
    uint32_t d6 = r->d[6];

    for (;;) {
        uint8_t b = rd8(m, a1++);                                  /* 0x0022B4 move.b (a1)+, d6 */
        d6 = (d6 & 0xFFFFFF00u) | b;
        if (b == 0u)                                               /* 0x0022B6 beq.b $22bc */
            break;
        a0 -= 2u;                                                  /* 0x0022B8 move.w d6, -(a0) */
        wr16(m, a0, (uint16_t)d6);
    }
    a1 = (a1 + 1u) & ~1u;                                          /* 0x0022BC..0x0022C4 align return addr */
    wr32(m, r->a[7], a1);
    r->d[6] = d6;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
}

/* ROM 0x0024D6: clear tile/sprite preview buffers via Kk_001FC4 and Kk_001FC6. */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0)
        return -1;
    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE move.l #$200, d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x003Fu;                   /* 0x0024F4 move.w #$3f, d0 */
    return Kk_001FC6(m, r);                                        /* 0x0024F8 jmp $1fc6.l */
}

/* ROM 0x009844: print CODE, COLOR, and WIDTH hex readouts via sKk_0022B2 and Kk_002370. */
static int sKk_009844(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                                      /* 0x009844 move.l d0, -(a7) */
    r->a[0] = 0x0061CEC8u;                                         /* 0x009846 lea.l $61cec8.l, a0 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | 0x8100u;                   /* 0x00984C move.w #$8100, d6 */
    push_long(m, r, 0x00009854u);                                  /* 0x009850 jsr $22b2.w ("CODE:") */
    sKk_0022B2(m, r);
    push_long(m, r, 0x0000985Eu);                                  /* 0x00985A jsr $2370.w */
    if (Kk_002370(m, r) < 0)
        return -1;
    r->a[0] = 0x0061CEB2u;                                         /* 0x00985E lea.l $61ceb2.l, a0 */
    push_long(m, r, 0x00009868u);                                  /* 0x009864 jsr $22b2.w ("COLOR:") */
    sKk_0022B2(m, r);
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x009870 swap d0 */
    r->d[0] &= 0xFFFF00FFu;                                        /* 0x009872 andi.w #$ff, d0 */
    push_long(m, r, 0x0000987Au);                                  /* 0x009876 jsr $2370.w */
    if (Kk_002370(m, r) < 0)
        return -1;
    r->a[0] = 0x0061CE9Au;                                         /* 0x00987A lea.l $61ce9a.l, a0 */
    push_long(m, r, 0x00009884u);                                  /* 0x009880 jsr $22b2.w ("WIDTH:") */
    sKk_0022B2(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1];         /* 0x00988C move.w d1, d0 */
    push_long(m, r, 0x00009892u);                                  /* 0x00988E jsr $2370.w */
    if (Kk_002370(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x009892 move.l (a7)+, d0 */
    r->a[7] += 8u;                                                 /* pop d0 + rts */
    return 0;
}

int Kk_009612(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d3b;

    switch (r->pc) {
    case 0x009662u: goto L_009662;
    case 0x009612u: goto L_009612;
    case 0x00961Au: goto L_00961A;
    default: return -1;
    }

L_0095EA:
    push_long(m, r, r->d[1]);                                      /* 0x0095EA movem.l d0-d1, -(a7) */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x000095F4u);                                  /* 0x0095EE jsr $24d6.l */
    if (sKk_0024D6(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0095F4 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

L_0095F8:
    r->a[0] = 0x0061CED0u;                                         /* 0x0095F8 lea.l $61ced0.l, a0 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | 0x8300u;                   /* 0x0095FE move.w #$8300, d6 */
    push_long(m, r, 0x00009606u);                                  /* 0x009602 jsr $22b2.w ("SCN") */
    sKk_0022B2(m, r);
    push_long(m, r, 0x0000960Eu);                                  /* 0x00960A bsr.w $9844 */
    if (sKk_009844(m, r) < 0)
        return -1;
    push_long(m, r, 0x00009612u);                                  /* 0x00960E bsr.w $96be */
    if (Kk_0096BE(m, r) < 0)
        return -1;

L_009612:
    push_word(m, r, 1u);                                           /* 0x009612 move.w #$1, -(a7) */
    push_long(m, r, 0x0000961Au);                                  /* 0x009616 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00961A:
    r->a[7] += 2u;                                                 /* 0x00961A addq.l #$2, a7 */
    push_long(m, r, 0x00009620u);                                  /* 0x00961C bsr.w $9952 */
    if (Kk_009952(m, r) < 0)
        return -1;
    d3b = (uint8_t)r->d[3];

    if ((d3b & 0x01u) == 0u) {                                     /* 0x009620..0x009624 btst.b #$0, d3 ; beq.b $9666 */
        uint16_t d0w = (uint16_t)r->d[0];
        uint16_t d1w = (uint16_t)r->d[1];
        if ((d3b & 0x40u) == 0u) {                                 /* 0x009666..0x00966A btst.b #$6, d3 ; bne.b $9672 */
            d0w = (uint16_t)(d0w - 0x1000u);                       /* 0x00966C subi.w #$1000, d0 */
            d0w = (uint16_t)(d0w + d1w);                           /* 0x009670 add.w d1, d0 */
        }
        d0w = (uint16_t)(d0w - d1w);                               /* 0x009672 sub.w d1, d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        push_long(m, r, 0x00009676u);                              /* 0x009674 bsr.b $96be */
        if (Kk_0096BE(m, r) < 0)
            return -1;
        goto L_0095F8;                                             /* 0x009676 bra.w $95f8 */
    }
    if ((d3b & 0x02u) == 0u) {                                     /* 0x009626..0x00962A btst.b #$1, d3 ; beq.b $967a */
        uint16_t d0w = (uint16_t)r->d[0];
        uint16_t d1w = (uint16_t)r->d[1];
        if ((d3b & 0x40u) == 0u) {                                 /* 0x00967A..0x00967E btst.b #$6, d3 ; bne.b $9686 */
            d0w = (uint16_t)(d0w + 0x1000u);                       /* 0x009680 addi.w #$1000, d0 */
            d0w = (uint16_t)(d0w - d1w);                           /* 0x009684 sub.w d1, d0 */
        }
        d0w = (uint16_t)(d0w + d1w);                               /* 0x009686 add.w d1, d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        push_long(m, r, 0x0000968Au);                              /* 0x009688 bsr.b $96be */
        if (Kk_0096BE(m, r) < 0)
            return -1;
        goto L_0095F8;                                             /* 0x00968A bra.w $95f8 */
    }
    if ((d3b & 0x08u) == 0u) {                                     /* 0x00962C..0x009630 btst.b #$3, d3 ; beq.b $968e */
        uint16_t d1w = (uint16_t)r->d[1];
        if (d1w >= 0x0014u)                                        /* 0x00968E..0x009692 cmpi.w #$14, d1 ; bcc.w $9612 */
            goto L_009612;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(d1w + 1u);  /* 0x009696 addq.w #$1, d1 */
        goto L_0095EA;                                             /* 0x009698 bra.w $95ea */
    }
    if ((d3b & 0x04u) == 0u) {                                     /* 0x009632..0x009636 btst.b #$2, d3 ; beq.b $969c */
        uint16_t d1w = (uint16_t)r->d[1];
        if (d1w < 0x0002u)                                         /* 0x00969C..0x0096A0 cmpi.w #$2, d1 ; bcs.w $9612 */
            goto L_009612;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(d1w - 1u);  /* 0x0096A4 subq.w #$1, d1 */
        goto L_0095EA;                                             /* 0x0096A6 bra.w $95ea */
    }
    if ((d3b & 0x10u) == 0u) {                                     /* 0x009638..0x00963C btst.b #$4, d3 ; beq.b $96aa */
        uint32_t d0 = (r->d[0] >> 16) | (r->d[0] << 16);           /* 0x0096AA swap d0 */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + 1u);     /* 0x0096AC addq.b #$1, d0 */
        r->d[0] = (d0 >> 16) | (d0 << 16);                         /* 0x0096AE swap d0 */
        goto L_0095EA;                                             /* 0x0096B0 bra.w $95ea */
    }
    if ((d3b & 0x20u) == 0u) {                                     /* 0x00963E..0x009642 btst.b #$5, d3 ; beq.b $96b4 */
        uint32_t d0 = (r->d[0] >> 16) | (r->d[0] << 16);           /* 0x0096B4 swap d0 */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 - 1u);     /* 0x0096B6 subq.b #$1, d0 */
        r->d[0] = (d0 >> 16) | (d0 << 16);                         /* 0x0096B8 swap d0 */
        goto L_0095EA;                                             /* 0x0096BA bra.w $95ea */
    }

    if (rd8(m, a5 + 0x1399u) == 1u) {                              /* 0x009644..0x00964A cmpi.b #$1, $1399(a5) ; beq.b $9654 */
        uint16_t d3w = rd16(m, a5 + 0x138Cu);                      /* 0x009654 move.w $138c(a5), d3 */
        d3w &= 0x1010u;                                            /* 0x009658 andi.w #$1010, d3 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
        if (d3w != 0x1000u)                                        /* 0x00965C..0x009660 cmpi.w #$1000, d3 ; bne.b $9612 */
            goto L_009612;
    } else if ((d3b & 0x80u) != 0u) {                              /* 0x00964C..0x009650 btst.b #$7, d3 ; bne.b $9612 */
        goto L_009612;
    } else {
        r->pc = 0x009662u;                                         /* 0x009652 bra.b $9662 */
    }
L_009662:
    r->pc = 0x0096E2u;                                             /* 0x009662 jmp $96e2(pc) */
    return 0;
}
