/* ROM 0x00A00C: unpack 16-bit color D0.w via 0x009D94 into A5+0x27E4..0x27EA, remap R/G/B bytes through ROM table 0x00A09E, and return 24-bit RGB in D0.l. */
#include "kk_auto.h"

/* ROM 0x009D94: split packed 16-bit F3 color word D0.w into 5-bit R/G/B components and 1-bit LSB at A5+0x27E4..0x27EA. */
static void sKk_009D94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = d0w;                                            /* 0x009D94 move.w d0,d1 */
    uint16_t d2w = d0w;                                            /* 0x009D96 move.w d0,d2 */
    uint16_t d3w = d0w;                                            /* 0x009D98 move.w d0,d3 */

    d0w &= 0xF008u;                                                /* 0x009D9A andi.w #$f008,d0 */
    d1w &= 0x0F04u;                                                /* 0x009D9E andi.w #$f04,d1 */
    d2w &= 0x00F2u;                                                /* 0x009DA2 andi.w #$f2,d2 */
    d3w &= 0x0001u;                                                /* 0x009DA6 andi.w #$1,d3 */

    if ((d0w & (1u << 3)) != 0u) {                                 /* 0x009DAA..0x009DAE bclr.b #$3,d0 ; beq.b $9db4 */
        d0w = (uint16_t)((d0w & ~(1u << 3)) | (1u << 11));         /* 0x009DB0 bset.b #$b,d0 */
    }
    if ((d1w & (1u << 2)) != 0u) {                                 /* 0x009DB4..0x009DB8 bclr.b #$2,d1 ; beq.b $9dbe */
        d1w = (uint16_t)((d1w & ~(1u << 2)) | (1u << 7));          /* 0x009DBA bset.b #$7,d1 */
    }
    if ((d2w & (1u << 1)) != 0u) {                                 /* 0x009DBE..0x009DC2 bclr.b #$1,d2 ; beq.b $9dc8 */
        d2w = (uint16_t)((d2w & ~(1u << 1)) | (1u << 3));          /* 0x009DC4 bset.b #$3,d2 */
    }

    d0w = (uint16_t)((d0w << 5) | (d0w >> 11));                    /* 0x009DC8 rol.w #$5,d0 */
    d1w = (uint16_t)(d1w >> 7);                                    /* 0x009DCA lsr.w #$7,d1 */
    d2w = (uint16_t)(d2w >> 3);                                    /* 0x009DCC lsr.w #$3,d2 */

    wr16(m, a5 + 0x27E4u, d0w);                                    /* 0x009DCE move.w d0,$27e4(a5) */
    wr16(m, a5 + 0x27E6u, d1w);                                    /* 0x009DD2 move.w d1,$27e6(a5) */
    wr16(m, a5 + 0x27E8u, d2w);                                    /* 0x009DD6 move.w d2,$27e8(a5) */
    wr16(m, a5 + 0x27EAu, d3w);                                    /* 0x009DDA move.w d3,$27ea(a5) */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                                 /* 0x009DDE rts */
}

int Kk_00A00C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x0000A09Eu;                                     /* 0x00A01E lea.l $a09e(pc),a0 */
    uint32_t d0, d1, d2;
    int16_t idx0, idx1, idx2;

    push_long(m, r, r->d[3]);                                      /* 0x00A00C move.l d3,-(a7) */
    push_long(m, r, 0x0000A012u);                                  /* 0x00A00E jsr $9d94(pc) */
    sKk_009D94(m, r);

    idx0 = (int16_t)rd16(m, a5 + 0x27E4u);                         /* 0x00A012 move.w $27e4(a5),d0 */
    idx1 = (int16_t)rd16(m, a5 + 0x27E6u);                         /* 0x00A016 move.w $27e6(a5),d1 */
    idx2 = (int16_t)rd16(m, a5 + 0x27E8u);                         /* 0x00A01A move.w $27e8(a5),d2 */

    d0 = (uint32_t)rd8(m, a0 + (uint32_t)(int32_t)idx0);           /* 0x00A022..0x00A02E move.b (a0,d0.w),d0 ; andi.l #$ff,d0 */
    d1 = (uint32_t)rd8(m, a0 + (uint32_t)(int32_t)idx1);           /* 0x00A026..0x00A034 move.b (a0,d1.w),d1 ; andi.l #$ff,d1 */
    d2 = (uint32_t)rd8(m, a0 + (uint32_t)(int32_t)idx2);           /* 0x00A02A..0x00A03A move.b (a0,d2.w),d2 ; andi.l #$ff,d2 */

    d0 = ((d0 & 0xFFFFu) << 16) | (d0 >> 16);                      /* 0x00A040 swap d0 */
    d1 = (uint32_t)(uint16_t)(d1 << 8);                            /* 0x00A042 lsl.w #$8,d1 */
    d1 = (uint32_t)(uint16_t)(d1 + d2);                            /* 0x00A044 add.w d2,d1 */
    d0 = d0 + d1;                                                  /* 0x00A046 add.l d1,d0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->d[3] = rd32(m, r->a[7]);                                    /* 0x00A048 move.l (a7)+,d3 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x00A04A rts */
    return 0;
}
