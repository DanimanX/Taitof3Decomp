/* ROM 0x068FAC: (re)build the 8-entry 0x20-byte block table at A4+0x80 from
 * the 32-bit seed at A5-0x7F0A; the number of live blocks is (seed&3)+3 and is
 * stored at A4+0x62.  Each live block gets type 2, a random-ish angle byte
 * built from rotations of the seed, speeds from the ROM sin/cos tables 0x9F76
 * and 0x9EF6 scaled by ((seed ror 2)&0x1FF)+0x300, and copies of A4+8/A4+0xC. */
#include "gl_auto.h"

/* ROM 0x009E5E: sine-ish lookup, word table at 0x9F76, index D0&0xFF. */
static int32_t sGl_009E5E(const f3mem_t *m, uint32_t *a0, uint32_t d0)
{
    *a0 = 0x009F76u;                                    /* 0x009E5E lea */
    return (int32_t)(int16_t)rd16(m, 0x009F76u + (d0 & 0xFFu) * 2u); /* 0x009E62..0x009E5A */
}

/* ROM 0x009E4E: cosine-ish lookup, word table at 0x9EF6, index D0&0xFF. */
static int32_t sGl_009E4E(const f3mem_t *m, uint32_t *a0, uint32_t d0)
{
    *a0 = 0x009EF6u;                                    /* 0x009E4E lea */
    return (int32_t)(int16_t)rd16(m, 0x009EF6u + (d0 & 0xFFu) * 2u); /* 0x009E52..0x009E5A */
}

int Gl_068FAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d5 = r->d[5], d7;
    uint32_t a0 = r->a[0];
    uint32_t a3;
    uint16_t w;
    int i;

    d7 = rd32(m, r->a[5] - 0x7F0Au);                    /* 0x068FAC move.l -$7f0a(a5),d7 */
    d0 = (d0 & 0xFFFF0000u) | (d7 & 0xFFFFu);           /* 0x068FB0 move.w d7,d0 */
    d0 = (d0 & 0xFFFF0000u) | ((d0 & 3u) + 3u);         /* 0x068FB2 andi.w #$3 ; 0x068FB6 addq.w #$3 */
    wr16(m, a4 + 0x62u, d0 & 0xFFFFu);                  /* 0x068FB8 move.w d0,$62(a4) */
    a3 = a4 + 0x80u;                                    /* 0x068FBC lea.l $80(a4),a3 */
    /* 0x068FC0 move.w #$7,d6: eight dbra passes over the blocks */
    d5 = (d5 & 0xFFFF0000u) | (d0 & 0xFFFFu);           /* 0x068FC4 move.w d0,d5 */

    for (i = 0; i < 8; i++) {
        wr8(m, a3, 0u);                                 /* 0x068FC6 clr.b (a3) */
        if ((int16_t)(d5 & 0xFFFFu) <= 0) {             /* 0x068FC8 tst.w d5 ; 0x068FCA ble */
            a3 += 0x20u;                                /* 0x069060 adda.w #$20,a3 */
            continue;                                   /* 0x069064 dbra d6 */
        }
        d7 = (d7 >> 3) | (d7 << 29);                    /* 0x068FCE ror.l #$3,d7 */
        wr8(m, a3 + 0u, 2u);                            /* 0x068FD0 move.b #$2,(a3) */
        wr16(m, a3 + 4u, 5u);                           /* 0x068FD4 move.w #$5,$4(a3) */
        wr8(m, a3 + 6u, 0u);                            /* 0x068FDA clr.b $6(a3) */

        d0 = (d0 & 0xFFFF0000u) | (d7 & 0xFFFFu);       /* 0x068FDE move.w d7,d0 */
        w = (uint16_t)(d0 & 0xFFFFu);
        w = (uint16_t)((w << 5) | (w >> 11));           /* 0x068FE0 rol.w #$5,d0 */
        w = (uint16_t)~w;                               /* 0x068FE2 not.w d0 */
        d0 = (d0 & 0xFFFFFF00u) | (w & 3u);             /* 0x068FE4 andi.b #$3,d0 */
        wr8(m, a3 + 1u, d0 & 0xFFu);                    /* 0x068FE8 move.b d0,$1(a3) */

        d0 = (d0 & 0xFFFF0000u) | (d7 & 0xFFFFu);       /* 0x068FEC move.w d7,d0 */
        w = (uint16_t)(d0 & 0xFFFFu);
        w = (uint16_t)((w >> 5) | (w << 11));           /* 0x068FEE ror.w #$5,d0 */
        w = (uint16_t)~w;                               /* 0x068FF0 not.w d0 */
        d0 = (d0 & 0xFFFFFF00u) | (w & 3u);             /* 0x068FF2 andi.b #$3,d0 */
        d0 = (d0 & 0xFFFFFF00u) | (((d0 & 0xFFu) + 2u) & 0xFFu); /* 0x068FF6 addq.b #$2,d0 */
        wr8(m, a3 + 3u, d0 & 0xFFu);                    /* 0x068FF8 move.b d0,$3(a3) */

        d0 = (d0 & 0xFFFF0000u) | (d7 & 0xFFFFu);       /* 0x068FFC move.w d7,d0 */
        d0 = (d0 & 0xFFFF0000u) | (d0 & 0x1Fu);         /* 0x068FFE andi.w #$1f,d0 */
        d0 = (d0 & 0xFFFF0000u) | (((d0 & 0xFFFFu) - 0x10u) & 0xFFFFu); /* 0x069002 subi.w #$10,d0 */
        d0 = (d0 & 0xFFFFFF00u) | (((d0 & 0xFFu) + rd8(m, a4 + 0x41u)) & 0xFFu); /* 0x069006 add.b $41(a4),d0 */

        d2 = d7;                                        /* 0x06900A move.l d7,d2 */
        d2 = (d2 >> 2) | (d2 << 30);                    /* 0x06900C ror.l #$2,d2 */
        d2 = (d2 & 0xFFFF0000u) | (d2 & 0x1FFu);        /* 0x06900E andi.w #$1ff,d2 */
        d2 = (d2 & 0xFFFF0000u) | (((d2 & 0xFFFFu) + 0x300u) & 0xFFFFu); /* 0x069012 addi.w #$300,d2 */
        d1 = (d1 & 0xFFFFFF00u) | (d0 & 0xFFu);         /* 0x069016 move.b d0,d1 */

        r->a[7] = sp - 4u;                              /* 0x069018 jsr $9e5e.l */
        wr32(m, r->a[7], 0x06901Eu);
        d0 = (uint32_t)sGl_009E5E(m, &a0, d0);
        r->a[7] = sp;
        d0 = (uint32_t)((int32_t)d0 * (int32_t)(int16_t)(d2 & 0xFFFFu)); /* 0x06901E muls.w d2,d0 */
        d0 = (uint32_t)((int32_t)d0 >> 8);              /* 0x069020 asr.l #$8,d0 */
        d0 = (uint32_t)((int32_t)d0 >> 6);              /* 0x069022 asr.l #$6,d0 */
        wr32(m, a3 + 0x14u, d0);                        /* 0x069024 move.l d0,$14(a3) */

        d0 = (d0 & 0xFFFFFF00u) | (d1 & 0xFFu);         /* 0x069028 move.b d1,d0 */
        r->a[7] = sp - 4u;                              /* 0x06902A jsr $9e4e.l */
        wr32(m, r->a[7], 0x069030u);
        d0 = (uint32_t)sGl_009E4E(m, &a0, d0);
        r->a[7] = sp;
        d0 = (uint32_t)((int32_t)d0 * (int32_t)(int16_t)(d2 & 0xFFFFu)); /* 0x069030 muls.w d2,d0 */
        d0 = (uint32_t)((int32_t)d0 >> 8);              /* 0x069032 asr.l #$8,d0 */
        d0 = (uint32_t)((int32_t)d0 >> 6);              /* 0x069034 asr.l #$6,d0 */
        wr32(m, a3 + 0x18u, d0);                        /* 0x069036 move.l d0,$18(a3) */

        d2 = (d2 & 0xFFFF0000u) | ((d2 & 0xFFFFu) >> 5); /* 0x06903A lsr.w #$5,d2 */
        wr8(m, a3 + 7u, d2 & 0xFFu);                    /* 0x06903C move.b d2,$7(a3) */
        d2 = (d2 & 0xFFFF0000u) | ((d2 & 0xFFFFu) >> 1); /* 0x069040 lsr.w #$1,d2 */
        wr8(m, a3 + 7u, (rd8(m, a3 + 7u) + (d2 & 0xFFu)) & 0xFFu); /* 0x069042 add.b d2,$7(a3) */

        wr32(m, a3 + 8u, rd32(m, a4 + 8u));             /* 0x069046 move.l $8(a4),$8(a3) */
        wr32(m, a3 + 0xCu, rd32(m, a4 + 0xCu));         /* 0x06904C move.l $c(a4),$c(a3) */
        wr32(m, a3 + 0x10u, 0u);                        /* 0x069052 clr.l $10(a3) */
        wr32(m, a3 + 0x1Cu, 0u);                        /* 0x069056 clr.l $1c(a3) */
        wr8(m, a3 + 2u, 0u);                            /* 0x06905A clr.b $2(a3) */
        d5 = (d5 & 0xFFFF0000u) | (((d5 & 0xFFFFu) - 1u) & 0xFFFFu); /* 0x06905E subq.w #$1,d5 */
        a3 += 0x20u;                                    /* 0x069060 adda.w #$20,a3 */
        /* 0x069064 dbra d6 */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[5] = d5;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | 0xFFFFu;        /* dbra d6 ends at -1 */
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[3] = a3;
    r->a[7] = sp + 4u;                                  /* 0x069068 rts */
    return 0;
}
