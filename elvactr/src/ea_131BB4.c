/* ROM 0x131BB4: tail of the loop that seeds one free 0x20-byte record at A2
 * with random fields; it writes the record's +0x14 long, then branches into
 * the shared loop tail at 0x131BCE (D6 += 0x10, dbra D7 -> 0x131AF4), which
 * scans the record table at A5-0x4F70 for the next free slot and seeds it,
 * until D7 expires.  0x131AF4 first reads A5+0x34F2: when that word is
 * negative it resets the (A0) 3-word state byte pair through the swap
 * handlers of the table at A1, then seeds a record.  The entry's own path is
 * the 0x131BB4 fragment, so the loop it falls into is translated too.
 *
 *   131AF4  move.w $34f2(a5),d0 ; bpl 0x131B36
 *   131AFC  (A0)=1 ; 2(A0)=2 ; 4(A0)=3 ; jsr 0x1338 ; A2=[A1+(D0&3)*4] ; jsr (A2)
 *           jsr 0x1338 ; A2=[A1+(D0&3)*4] ; jsr (A2) ; $34f2(a5)=2 ; D0=2
 *   131B36  D3.w = (A0,D0.w*2) ; $34f2(a5)-- ; A2=A5-0x4F70 ; D2=0x20 ; D1=0x9F
 *   131B48  tst.w (A2) ; bne 0x131BC6 ; else seed the record (8 RNG calls)
 *   131BC6  adda.l D2,A2 ; dbra D1,0x131B48 ; else rts at 0x131BCC
 *   131BCE  addi.w #$10,D6 ; dbra D7,0x131AF4 ; rts at 0x131BD6
 *
 * 0x1338 (Ea_001338) is the memory-stateful RNG; the A1 table holds
 * 0x131BD6 (bare rts = no-op), Ea_131BE8 / Ea_131BF4 / Ea_131C04. */
#include "ea_auto.h"

/* 0x131B1A / 0x131B2A: jsr (A2) with A2 from the A1 handler table. */
static int ea_jsr_swap(const f3mem_t *m, f3regs_t *r, uint32_t target, uint32_t ret)
{
    switch (target) {
    case 0x00131BD6u:                  /* bare rts: call is a no-op */
        return 0;
    case 0x00131BE8u:
        push_long(m, r, ret);
        return Ea_131BE8(m, r);
    case 0x00131BF4u:
        push_long(m, r, ret);
        return Ea_131BF4(m, r);
    case 0x00131C04u:
        push_long(m, r, ret);
        return Ea_131C04(m, r);
    default:
        return -1;                     /* not decompiled */
    }
}

int Ea_131BB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint16_t cnt;

    /* 0x131BB4 ext.l d0 ; 0x131BB6 lsl.l #$2,d0 ; 0x131BB8 addi.l #$fffc0000,d0 */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    d0 = (d0 << 2) + 0xFFFC0000u;
    wr32(m, a2 + 0x14u, d0);                       /* 0x131BBE move.l d0,$14(a2) */

    for (;;) {                                     /* 0x131BC2 bra.w $131bce */
        /* 0x131BCE addi.w #$10,d6 */
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)((d6 & 0xFFFFu) + 0x10u);
        /* 0x131BD2 dbra d7,$131af4 */
        cnt = (uint16_t)((d7 & 0xFFFFu) - 1u);
        d7 = (d7 & 0xFFFF0000u) | cnt;
        if (cnt == 0xFFFFu)
            break;                                 /* 0x131BD6 rts */

        /* 0x131AF4 move.w $34f2(a5),d0 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 + 0x34F2u);
        if ((int16_t)(uint16_t)d0 < 0) {           /* 0x131AF8 bpl.w $131b36 */
            /* 0x131AFC move.w #$1,(a0) ; 0x131B00 ; 0x131B06 */
            wr16(m, a0 + 0x00u, 1u);
            wr16(m, a0 + 0x02u, 2u);
            wr16(m, a0 + 0x04u, 3u);

            push_long(m, r, 0x00131B1Cu);          /* 0x131B0C jsr $1338.l */
            Ea_001338(m, r);
            /* 0x131B12 andi.w #$3,d0 ; 0x131B16 movea.l (a1,d0.w*4),a2 */
            d0 = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));
            a2 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u);
            if (ea_jsr_swap(m, r, a2, 0x00131B1Cu) < 0)   /* 0x131B1A jsr (a2) */
                return -1;

            push_long(m, r, 0x00131B2Au);          /* 0x131B1C jsr $1338.l */
            Ea_001338(m, r);
            /* 0x131B22 andi.w #$3,d0 ; 0x131B26 movea.l (a1,d0.w*4),a2 */
            d0 = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));
            a2 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u);
            if (ea_jsr_swap(m, r, a2, 0x00131B2Au) < 0)   /* 0x131B2A jsr (a2) */
                return -1;

            wr16(m, a5 + 0x34F2u, 2u);             /* 0x131B2C move.w #$2,$34f2(a5) */
            d0 = set_word(d0, 2u);                 /* 0x131B32 move.w #$2,d0 */
        }

        /* 0x131B36 move.w (a0,d0.w*2),d3 */
        d3 = (d3 & 0xFFFF0000u) |
             rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u);
        /* 0x131B3A subq.w #$1,$34f2(a5) */
        wr16(m, a5 + 0x34F2u, (uint16_t)(rd16(m, a5 + 0x34F2u) - 1u));
        /* 0x131B3E lea -$4f70(a5),a2 ; 0x131B42 moveq #$20,d2 ; 0x131B44 move.w #$9f,d1 */
        a2 = a5 - 0x4F70u;
        d2 = 0x20u;
        d1 = (d1 & 0xFFFF0000u) | 0x009Fu;

        for (;;) {
            if (rd16(m, a2) != 0u) {               /* 0x131B48 tst.w (a2) ; 0x131B4A bne.w $131bc6 */
                a2 += d2;                          /* 0x131BC6 adda.l d2,a2 */
                cnt = (uint16_t)((d1 & 0xFFFFu) - 1u);   /* 0x131BC8 dbra d1,$131b48 */
                d1 = (d1 & 0xFFFF0000u) | cnt;
                if (cnt == 0xFFFFu)
                    goto ea_rts;                   /* 0x131BCC rts */
                continue;
            }

            /* 0x131B4E move.w d3,(a2) */
            wr16(m, a2 + 0x00u, (uint16_t)d3);

            push_long(m, r, 0x00131B56u);          /* 0x131B50 jsr $1338.l */
            Ea_001338(m, r);
            d0 = r->d[0] & 3u;                     /* 0x131B56 andi.l #$3,d0 */
            {   /* 0x131B5C divu.w #$2,d0 ; 0x131B60 swap d0 */
                uint32_t q = (d0 & 0xFFFFu) / 2u;      /* quotient -> low word */
                uint32_t rem = (d0 & 0xFFFFu) % 2u;    /* remainder -> high word */
                d0 = (rem << 16) | (q & 0xFFFFu);
                d0 = (d0 << 16) | (d0 >> 16);
            }
            wr16(m, a2 + 0x02u, (uint16_t)d0);     /* 0x131B62 move.w d0,$2(a2) */

            push_long(m, r, 0x00131B6Cu);          /* 0x131B66 jsr $1338.l */
            Ea_001338(m, r);
            /* 0x131B6C andi.w #$3,d0 */
            d0 = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));
            wr16(m, a2 + 0x04u, (uint16_t)d0);     /* 0x131B70 move.w d0,$4(a2) */

            wr16(m, a2 + 0x06u, (uint16_t)d5);     /* 0x131B74 move.w d5,$6(a2) */

            push_long(m, r, 0x00131B7Eu);          /* 0x131B78 jsr $1338.l */
            Ea_001338(m, r);
            /* 0x131B7E andi.w #$3f,d0 ; 0x131B82 subi.w #$50,d0 */
            d0 = set_word(r->d[0], (uint16_t)((r->d[0] & 0x3Fu) - 0x50u));
            wr16(m, a2 + 0x08u, (uint16_t)d0);     /* 0x131B86 move.w d0,$8(a2) */

            push_long(m, r, 0x00131B90u);          /* 0x131B8A jsr $1338.l */
            Ea_001338(m, r);
            /* 0x131B90 andi.w #$f,d0 ; 0x131B94 add.w d6,d0 */
            d0 = set_word(r->d[0], (uint16_t)((r->d[0] & 0x0Fu) + (d6 & 0xFFFFu)));
            wr16(m, a2 + 0x0Cu, (uint16_t)d0);     /* 0x131B96 move.w d0,$c(a2) */

            push_long(m, r, 0x00131BA0u);          /* 0x131B9A jsr $1338.l */
            Ea_001338(m, r);
            /* 0x131BA0 ext.l d0 ; 0x131BA2 lsl.l #$4,d0 ; 0x131BA4 addi.l #$180000,d0 */
            d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];
            d0 = (d0 << 4) + 0x00180000u;
            wr32(m, a2 + 0x10u, d0);               /* 0x131BAA move.l d0,$10(a2) */

            push_long(m, r, 0x00131BB4u);          /* 0x131BAE jsr $1338.l */
            Ea_001338(m, r);
            /* 0x131BB4 ext.l d0 ; 0x131BB6 lsl.l #$2,d0 ; 0x131BB8 addi.l #$fffc0000,d0 */
            d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];
            d0 = (d0 << 2) + 0xFFFC0000u;
            wr32(m, a2 + 0x14u, d0);               /* 0x131BBE move.l d0,$14(a2) */

            break;                                 /* 0x131BC2 bra.w $131bce */
        }
    }

ea_rts:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] = sp + 4u;                             /* 0x131BD6 / 0x131BCC rts */
    return 0;
}
