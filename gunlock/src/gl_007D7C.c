/* ROM 0x007D7C: start P2 game on 2P Start with credits/flags valid; clear P2 score HUD, send coin/start cmd via 0x0B51FC/0x0B51C8, init P2 struct at 0x026C0C */
#include "gl_auto.h"

/* ROM 0x002922: zero D0 rows x D1 columns of words in tilemap A0 (stride 0x80) */
static int sGl_002922(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d7 = 0u;

    push_word(m, r, (uint16_t)r->d[7]);                 /* 0x002922 move.w d7, -(a7) */
    d1 = (uint16_t)(d1 - 1u);                           /* 0x002926 subq.w #$1, d1 */
    d0 = (uint16_t)(d0 - 1u);                           /* 0x002928 subq.w #$1, d0 */
    a0 += 2u;                                           /* 0x00292A addq.l #$2, a0 */

    for (;;) {
        uint16_t inner = d1;
        push_long(m, r, a0);                            /* 0x00292C move.l a0, -(a7) */
        push_word(m, r, d1);                            /* 0x00292E move.w d1, -(a7) */
        for (;;) {
            a0 -= 2u;
            wr16(m, a0, d7);                            /* 0x002930 move.w d7, -(a0) */
            if (inner-- == 0u) break;                   /* 0x002932 dbra d1, $2930 */
        }
        d1 = rd16(m, r->a[7]); r->a[7] += 2u;           /* 0x002936 move.w (a7)+, d1 */
        a0 = rd32(m, r->a[7]); r->a[7] += 4u;           /* 0x002938 movea.l (a7)+, a0 */
        a0 += 0x80u;                                    /* 0x00293A lea.l $80(a0), a0 */
        if (d0-- == 0u) break;                          /* 0x00293E dbra d0, $292c */
    }

    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1);
    r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));      /* 0x002942 move.w (a7)+, d7 */
    r->a[7] += 2u;
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x002944 rts */
    return 0;
}

/* ROM 0x0078BC: draw P2 score at 0x61CA4C via Gl_001ED0 */
static int sGl_0078BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    r->d[1] = set_word(r->d[1], 0x4A00u);               /* 0x0078BC move.w #$4a00, d1 */
    r->d[2] = set_word(r->d[2], 0x4A00u);               /* 0x0078C0 move.w d1, d2 */
    r->d[1] = set_word(r->d[1], 0x4600u);               /* 0x0078C2 move.w #$4600, d1 */
    r->a[0] = 0x0061CA4Cu;                              /* 0x0078C6 lea.l $61ca4c.l, a0 */
    r->d[0] = rd32(m, a5 - 0x5D12u);                    /* 0x0078CC move.l -$5d12(a5), d0 */
    push_long(m, r, 0x000078D4u);                       /* 0x0078D0 jsr $1ed0.w */
    if (Gl_001ED0(m, r) < 0) return -1;

    d0 = rd32(m, a5 - 0x5D12u);                         /* 0x0078D4 move.l -$5d12(a5), d0 */
    r->d[0] = d0;
    if (d0 > rd32(m, a5 - 0x5D06u)) {                   /* 0x0078D8..0x0078DC cmp.l -$5d06(a5), d0 ; bls.b $78ba (no capture reaches it yet, not counted) */
        wr32(m, a5 - 0x5D06u, d0);
        r->d[1] = set_word(r->d[1], 0x4800u);
        r->d[2] = set_word(r->d[2], 0x4800u);
        r->d[1] = set_word(r->d[1], 0x4400u);
        r->a[0] = 0x0061C54Cu;
        r->d[0] = rd32(m, a5 - 0x5D06u);
        return Gl_001ED0(m, r);
    }

    r->a[7] += 4u;                                      /* 0x0078BA rts */
    return 0;
}

/* ROM 0x0B54F2: push one byte from SP+4 into sound ring buffer at A5-0x7F02 (head A5-0x7E80, tail A5-0x7E7E) */
static int sGl_0B54F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x7F02u;                         /* 0x0B54F2 lea.l -$7f02(a5), a0 */
    uint16_t d0 = rd16(m, a5 - 0x7E80u);                /* 0x0B54F6 move.w -$7e80(a5), d0 */

    wr8(m, a0 + (uint32_t)(int16_t)d0, rd8(m, r->a[7] + 4u)); /* 0x0B54FA move.b $4(a7), (a0, d0.w) */
    d0 = (uint16_t)(d0 + 1u);                           /* 0x0B5500 addq.w #$1, d0 */
    if (d0 == 0x0080u) d0 = 0u;                         /* 0x0B5502..0x0B5508 cmpi.w #$80,d0 ; bne / moveq #0,d0 */
    r->a[0] = a0;
    if (d0 == rd16(m, a5 - 0x7E7Eu)) {                  /* 0x0B550A..0x0B550E cmp.w -$7e7e(a5), d0 ; bne $b5514 (no capture reaches it yet, not counted) */
        r->d[0] = 0u;                                   /* 0x0B5510 moveq #$0, d0 */
        r->a[7] += 4u;                                  /* 0x0B5512..0x0B551A rts */
        return 0;
    }
    wr16(m, a5 - 0x7E80u, d0);                          /* 0x0B5514 move.w d0, -$7e80(a5) */
    r->d[0] = 1u;                                       /* 0x0B5518 moveq #$1, d0 */
    r->a[7] += 4u;                                      /* 0x0B551A rts */
    return 0;
}

/* ROM 0x0B551C: format 32-bit unsigned value at A6+8 as ASCII decimal string into A6+12 padded with A6+16 to width A6+18 */
static int sGl_0B551C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_a6 = r->a[6];
    uint32_t a6;
    uint32_t d7, d4, d5, a0;
    uint16_t d1, d2, d3;

    push_long(m, r, sv_a6);                             /* 0x0B551C link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;
    push_long(m, r, r->a[0]);                           /* 0x0B5520 movem.l d1-d5/d7/a0, -(a7) */
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);

    d7 = rd32(m, a6 + 8u);                              /* 0x0B5524 move.l $8(a6), d7 */
    a0 = rd32(m, a6 + 12u);                             /* 0x0B5528 movea.l $c(a6), a0 */
    d1 = rd16(m, a6 + 16u);                             /* 0x0B552C move.w $10(a6), d1 */
    d2 = rd16(m, a6 + 18u);                             /* 0x0B5530 move.w $12(a6), d2 */

    {
        uint16_t q = (uint16_t)(d7 / 10000u);           /* 0x0B5534 divu.w #$2710, d7 */
        uint16_t rem = (uint16_t)(d7 % 10000u);
        d5 = (uint32_t)q;                               /* 0x0B5538..0x0B553A clr.l d5 ; move.w d7, d5 */
        d7 = (uint32_t)rem;                             /* 0x0B553C..0x0B553E clr.w d7 ; swap d7 */
    }
    d3 = 8u;                                            /* 0x0B5540 moveq #$8, d3 */
    d4 = 1000u;                                         /* 0x0B5542 move.l #$3e8, d4 */

    for (;;) {
        uint16_t q = (uint16_t)(d5 / (uint16_t)d4);     /* 0x0B5548 divu.w d4, d5 */
        uint16_t rem = (uint16_t)(d5 % (uint16_t)d4);
        d5 = ((uint32_t)rem << 16) | q;
        if (q > 0u || (int16_t)d3 <= 1) break;          /* 0x0B554A..0x0B5554 cmpi #0,d5 ; bhi / cmpi #1,d3 ; ble */
        d3 = (uint16_t)(d3 - 1u);                       /* 0x0B5556 subq.w #$1, d3 */
        if (d3 == 4u) {                                 /* 0x0B5558..0x0B555C cmpi.w #$4, d3 ; bne $b5568 */
            d4 = 1000u;                                 /* 0x0B555E move.l #$3e8, d4 */
            d5 = d7;                                    /* 0x0B5564 move.l d7, d5 */
        } else {
            uint16_t dq = (uint16_t)(d4 / 10u);         /* 0x0B5568 divu.w #$a, d4 */
            d4 = (uint32_t)dq;                          /* 0x0B556C andi.l #$ffff, d4 */
            d5 = (uint32_t)rem;                         /* 0x0B5572..0x0B5574 clr.w d5 ; swap d5 */
        }
    }

    d2 = (uint16_t)(d2 - d3);                           /* 0x0B5578 sub.w d3, d2 */
    while ((int16_t)d2 > 0) {                           /* 0x0B557A..0x0B557E cmpi.w #0,d2 ; ble $b5586 */
        wr8(m, a0++, (uint8_t)d1);                      /* 0x0B5580 move.b d1, (a0)+ */
        d2 = (uint16_t)(d2 - 1u);                       /* 0x0B5582 subq.w #$1, d2 */
    }

    for (;;) {
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)(d5 | 0x30u); /* 0x0B5586 ori.w #$30, d5 */
        wr8(m, a0++, (uint8_t)d5);                      /* 0x0B558A move.b d5, (a0)+ */
        if ((int16_t)d3 <= 1) break;                    /* 0x0B558C..0x0B5590 cmpi.w #$1, d3 ; ble $b55b6 */
        d3 = (uint16_t)(d3 - 1u);                       /* 0x0B5592 subq.w #$1, d3 */
        if (d3 == 4u) {                                 /* 0x0B5594..0x0B5598 cmpi.w #$4, d3 ; bne $b55a4 */
            d4 = 1000u;                                 /* 0x0B559A move.l #$3e8, d4 */
            d5 = d7;                                    /* 0x0B55A0 move.l d7, d5 */
        } else {
            uint16_t dq = (uint16_t)(d4 / 10u);         /* 0x0B55A4 divu.w #$a, d4 */
            uint16_t rem = (uint16_t)(d5 >> 16);
            d4 = (uint32_t)dq;                          /* 0x0B55A8 andi.l #$ffff, d4 */
            d5 = (uint32_t)rem;                         /* 0x0B55AE..0x0B55B0 clr.w d5 ; swap d5 */
        }
        {
            uint16_t q = (uint16_t)(d5 / (uint16_t)d4); /* 0x0B55B2 divu.w d4, d5 */
            uint16_t rem = (uint16_t)(d5 % (uint16_t)d4);
            d5 = ((uint32_t)rem << 16) | q;
        }
    }

    wr8(m, a0++, 0u);                                   /* 0x0B55B6 move.b #$0, (a0)+ */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;          /* 0x0B55BA movem.l (a7)+, d1-d5/d7/a0 */
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] = a6;                                       /* 0x0B55BE unlk a6 */
    r->a[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0B55C0 rts */
    return 0;
}

/* ROM 0x0B5498: convert 32-bit value at A6+8 to A6+12 BCD bytes and push into sound ring buffer */
static int sGl_0B5498(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sv_a6 = r->a[6];
    uint32_t a6, a0;
    uint16_t nbytes, d2;

    push_long(m, r, sv_a6);                             /* 0x0B5498 link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;
    push_long(m, r, r->d[2]);                           /* 0x0B549C movem.l d2, -(a7) */

    nbytes = rd16(m, a6 + 12u);                         /* 0x0B54A0 move.w $c(a6), d0 */
    push_word(m, r, (uint16_t)(nbytes << 1));           /* 0x0B54A4..0x0B54A6 asl.w #1, d0 ; move.w d0, -(a7) */
    push_word(m, r, 0x0030u);                           /* 0x0B54A8 move.w #$30, -(a7) */
    push_long(m, r, a5 - 0x7E7Cu);                      /* 0x0B54AC pea.l -$7e7c(a5) */
    push_long(m, r, rd32(m, a6 + 8u));                  /* 0x0B54B0 move.l $8(a6), -(a7) */
    push_long(m, r, 0x000B54B8u);                       /* 0x0B54B4 bsr.w $b551c */
    sGl_0B551C(m, r);
    r->a[7] += 12u;                                     /* 0x0B54B8 lea.l $c(a7), a7 */

    a0 = a5 - 0x7E7Cu;                                  /* 0x0B54BC lea.l -$7e7c(a5), a0 */
    d2 = (uint16_t)(nbytes - 1u);                       /* 0x0B54C0..0x0B54C4 move.w $c(a6), d2 ; subq.w #1, d2 */
    for (;;) {
        uint8_t hi = (uint8_t)((rd8(m, a0++) - 0x30u) << 4); /* 0x0B54C6..0x0B54CC */
        uint8_t lo = (uint8_t)(rd8(m, a0++) - 0x30u);   /* 0x0B54CE..0x0B54D0 */
        uint8_t b = (uint8_t)(hi | lo);                 /* 0x0B54D4 or.b d1, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | lo;
        push_long(m, r, a0);                            /* 0x0B54D6 movem.l a0, -(a7) */
        r->a[7] -= 2u;                                  /* 0x0B54DA move.b d0, -(a7) */
        wr8(m, r->a[7], b);
        push_long(m, r, 0x000B54E0u);                   /* 0x0B54DC bsr.w $b54f2 */
        sGl_0B54F2(m, r);
        r->a[7] += 2u;                                  /* 0x0B54E0 addq.l #$2, a7 */
        a0 = rd32(m, r->a[7]); r->a[7] += 4u;           /* 0x0B54E2 movem.l (a7)+, a0 */
        if (d2-- == 0u) break;                          /* 0x0B54E6 dbra d2, $b54c6 */
    }

    r->a[0] = a0;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;          /* 0x0B54EA movem.l (a7)+, d2 */
    r->a[7] = a6;                                       /* 0x0B54EE unlk a6 */
    r->a[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0B54F0 rts */
    return 0;
}

/* ROM 0x0B51FC: send 2-byte BCD packet with opcode 0xB0 | byte(A6+8) and word(A6+10) */
static int sGl_0B51FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_a6 = r->a[6];
    uint32_t a6;
    uint8_t cmd;

    push_long(m, r, sv_a6);                             /* 0x0B51FC link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    cmd = (uint8_t)(rd8(m, a6 + 8u) | 0xB0u);           /* 0x0B5200..0x0B5204 move.b $8(a6), d0 ; ori.b #$b0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | cmd;
    r->a[7] -= 2u;                                      /* 0x0B5208 move.b d0, -(a7) */
    wr8(m, r->a[7], cmd);
    push_long(m, r, 0x000B520Eu);                       /* 0x0B520A bsr.w $b54f2 */
    sGl_0B54F2(m, r);
    r->a[7] += 2u;                                      /* 0x0B520E addq.l #$2, a7 */

    push_word(m, r, 2u);                                /* 0x0B5216 move.w #$2, -(a7) */
    push_long(m, r, (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 10u)); /* 0x0B5210..0x0B521A */
    push_long(m, r, 0x000B5220u);                       /* 0x0B521C bsr.w $b5498 */
    sGl_0B5498(m, r);
    r->a[7] += 6u;                                      /* 0x0B5220 addq.l #$6, a7 */

    r->a[7] -= 2u;                                      /* 0x0B5222 move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000B522Au);                       /* 0x0B5226 bsr.w $b54f2 */
    sGl_0B54F2(m, r);
    r->a[7] += 2u;                                      /* 0x0B522A addq.l #$2, a7 */

    r->a[7] = a6;                                       /* 0x0B522C unlk a6 */
    r->a[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0B522E rts */
    return 0;
}

/* ROM 0x026C0C: initialize P2 player object at A5-0x33EC */
static int sGl_026C0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = a5 - 0x33ECu;                         /* 0x026C0C lea.l -$33ec(a5), a4 */
    uint16_t d0, off;
    uint32_t a0;

    wr16(m, a4, 1u);                                    /* 0x026C10 move.w #$1, (a4) */
    wr32(m, a4 + 0x08u, 0x00003000u);                   /* 0x026C14 move.l #$3000, $8(a4) */
    wr32(m, a4 + 0x0Cu, 0xFFFFC000u);                   /* 0x026C1C move.l #$ffffc000, $c(a4) */
    wr32(m, a4 + 0x10u, 0u);                            /* 0x026C24 move.l #$0, $10(a4) */
    d0 = (uint16_t)rd8(m, a5 - 0x5D4Eu);                /* 0x026C2C..0x026C2E moveq #0,d0 ; move.b -$5d4e(a5),d0 */
    wr16(m, a4 + 0x80u, d0);                            /* 0x026C32 move.w d0, $80(a4) */
    wr16(m, a4 + 0x82u, 0u);                            /* 0x026C36 clr.w $82(a4) */
    wr32(m, a4 + 0x04u, 0x00026CD8u);                   /* 0x026C3A move.l #$26cd8, $4(a4) */
    wr8(m, a4 + 0x28u, 0u);                             /* 0x026C42 sf.b $28(a4) */
    wr8(m, a4 + 0x29u, 0xFFu);                          /* 0x026C46 st.b $29(a4) */
    wr8(m, a4 + 0x85u, 0u);                             /* 0x026C4A sf.b $85(a4) */
    wr16(m, a4 + 0xA0u, 0xFFFFu);                       /* 0x026C4E move.w #$ffff, $a0(a4) */
    wr32(m, a4 + 0x88u, 0x00008000u);                   /* 0x026C54 move.l #$8000, $88(a4) */
    wr32(m, a4 + 0x60u, 0x80008000u);                   /* 0x026C5C..0x026C62 move.l #$80008000,d0 ; move.l d0,$60(a4) */
    wr32(m, a4 + 0x64u, 0x80008000u);                   /* 0x026C66 move.l d0, $64(a4) */
    wr32(m, a4 + 0xA4u, 0xFFFFFFFFu);                   /* 0x026C6A move.l #$ffffffff, $a4(a4) */
    wr16(m, a4 + 0xB0u, 0x0300u);                       /* 0x026C72 move.w #$300, $b0(a4) */
    wr8(m, a4 + 0xB2u, 1u);                             /* 0x026C78 move.b #$1, $b2(a4) */
    wr16(m, a4 + 0x98u, 0u);                            /* 0x026C7E clr.w $98(a4) */
    wr16(m, a4 + 0x9Cu, 0x0059u);                       /* 0x026C82 move.w #$59, $9c(a4) */

    d0 = (uint16_t)(rd8(m, a5 - 0x5D4Du) & 3u);         /* 0x026C88..0x026C8C move.b -$5d4d(a5), d0 ; andi.w #$3, d0 */
    off = rd16(m, 0x00026CB0u + (uint32_t)d0 * 2u);     /* 0x026C90 move.w $26cb0(pc, d0.w*2), d0 */
    a0 = 0x00026CB0u + (uint32_t)(int16_t)off;          /* 0x026C96 lea.l $26cb0(pc, d0.w), a0 */
    wr32(m, a4 + 0xD4u, rd32(m, a0));                   /* 0x026C9A move.l (a0), $d4(a4) */
    if (rd32(m, a4 + 0xD4u) != 0xFFFFFFFFu) {           /* 0x026C9E..0x026CA6 cmpi.l #$ffffffff,$d4(a4) ; beq */
        a0 += 4u;                                       /* 0x026CA8 addq.l #$4, a0 */
    }
    wr32(m, a4 + 0xD8u, a0);                            /* 0x026CAA move.l a0, $d8(a4) */

    r->d[0] = set_word(0x80008000u, off);
    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                      /* 0x026CAE rts */
    return 0;
}

int Gl_007D7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cred;

    if (rd8(m, a5 - 0x5D18u) != 0u) {                   /* 0x007D7C..0x007D80 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                  /* 0x007CC6 rts */
        return 0;
    }
    if ((rd8(m, a5 - 0x7F65u) & 0x80u) != 0u) {         /* 0x007D84..0x007D8A (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, a5 - 0x5D52u) != 0u) {                   /* 0x007D8E..0x007D92 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) {         /* 0x007D96..0x007D9A (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, a5 - 0x5CF8u) & 0x80u) != 0u) {         /* 0x007D9E..0x007DA2 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, a5 - 0x5D17u) != 0u) {                   /* 0x007DA6..0x007DAA (no capture reaches it yet, not counted) */
        if (rd8(m, a5 - 0x5D4Cu) == 0u) {
            r->a[7] += 4u;
            return 0;
        }
    }

    if (rd16(m, 0x000FFFFEu) == 2u && rd8(m, a5 - 0x5D17u) != 0u && rd16(m, a5 - 0x5D90u) != 0u) {
        return -1;                                      /* 0x007DB4..0x007DF6 (no capture reaches it yet, not counted) */
    }

    cred = rd16(m, a5 - 0x5D9Cu);                       /* 0x007DBE tst.w -$5d9c(a5) */
    if (cred == 0u) {                                   /* 0x007DC2 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    wr16(m, a5 - 0x5D9Cu, (uint16_t)(cred - 1u));       /* 0x007DC6 subq.w #$1, -$5d9c(a5) */

    r->a[0] = 0x0061C748u;                              /* 0x007DFC lea.l $61c748.l, a0 */
    r->d[0] = 0x0Eu;                                    /* 0x007E02 moveq #$e, d0 */
    r->d[1] = 2u;                                       /* 0x007E04 moveq #$2, d1 */
    push_long(m, r, 0x00007E0Au);                       /* 0x007E06 jsr $2922.w */
    sGl_002922(m, r);

    wr32(m, a5 - 0x5D12u, 0u);                          /* 0x007E0A clr.l -$5d12(a5) */
    push_long(m, r, 0x00007E12u);                       /* 0x007E0E jsr $78bc(pc) */
    if (sGl_0078BC(m, r) < 0) return -1;

    if (rd8(m, a5 - 0x5D17u) != 0u) {                   /* 0x007E12..0x007E16 (no capture reaches it yet, not counted) */
        return -1;
    }
    push_word(m, r, rd16(m, a5 - 0x5CEEu));             /* 0x007E18 move.w -$5cee(a5), -(a7) */
    r->a[7] -= 2u;                                      /* 0x007E1C move.b #$1, -(a7) */
    wr8(m, r->a[7], 1u);
    push_long(m, r, 0x00007E26u);                       /* 0x007E20 jsr $b51fc.l */
    sGl_0B51FC(m, r);
    r->a[7] += 4u;                                      /* 0x007E26 addq.l #$4, a7 */

    wr16(m, a5 - 0x5D18u, 0xFFFFu);                     /* 0x007E3A move.w #$ffff, -$5d18(a5) */
    return sGl_026C0C(m, r);                            /* 0x007E40 jmp $26c0c.l */
}
