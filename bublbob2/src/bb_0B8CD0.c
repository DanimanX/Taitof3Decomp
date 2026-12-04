/* ROM 0x0B8CD0: reset the boss object A6 and the boss state words in A5:
 * 0x0D1768 clears the sub-sprite table, A6 gets sprite 0x0C33 / anim 0x6B6B /
 * sub-type 0xC0, 0x01BE54 re-links it, one 0x30/0xA0/0x134 sparkle is spawned
 * (0x0AFC24) and stamped with sprite 0x100 and script 6 or 0xC depending on the
 * ROM bit field at 0x0FFFFE, then 0x0B08B4 runs and the routine yields with
 * $A01F; the resume at 0x0B8DCA drops the 16 pushed argument bytes, spawns the
 * 0x14C sparkle and returns. */
#include "bb_auto.h"

/* ROM 0x0D1768: reset boss sub-sprite table state at A5+0x6F0E..0x6F1A. */
static void h_0D1768(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x6F1Au, 5u);                        /* 0x0D1768 */
    wr8(m, a5 + 0x6F0Eu, 0u);                        /* 0x0D176E */
    wr8(m, a5 + 0x6F0Fu, 0u);                        /* 0x0D1772 */
    wr32(m, a5 + 0x6F10u, 0x00610108u);              /* 0x0D1776 */
    wr8(m, a5 + 0x6F14u, 0u);                        /* 0x0D177E */
    wr8(m, a5 + 0x6F16u, 0u);                        /* 0x0D1782 */
    r->a[7] += 4u;                                   /* 0x0D1786 rts */
}

/* Line-A 0xA01F (handler 0x0ED85C, palette copy job queue), see bb_0004F6.c. */
static int sLineA_a01f(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_a6 = r->a[6], frame;

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);      /* 0x0EA2BC frame */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);
    r->a[7] = frame + 12u;
    return 0;
}

int Bb_0B8CD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    push_long(m, r, 0x000B8CD6u);                    /* 0x0B8CD0 jsr 0x0D1768 */
    h_0D1768(m, r);
    wr8(m, a5 + 0x6F1Au, 0u);                        /* 0x0B8CD6 move.b #$0, $6f1a(a5) */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0B8CDC bset.b #7, $1(a6) */
    wr8(m, a6 + 3u, 0xC0u);                          /* 0x0B8CE2 move.b #$c0, $3(a6) */
    wr8(m, a6 + 0x0Fu, 0u);                          /* 0x0B8CE8 clr.b $f(a6) */
    wr8(m, a5 + 0x1FBu, 1u);                         /* 0x0B8CEC move.b #$1, $1fb(a5) */
    wr16(m, a6 + 0x18u, 0x6B6Bu);                    /* 0x0B8CF2 move.w #$6b6b, $18(a6) */
    wr16(m, a6 + 4u, 0x0C33u);                       /* 0x0B8CF8 move.w #$c33, $4(a6) */
    wr8(m, a6 + 0x0Eu, 0xAAu);                       /* 0x0B8CFE move.b #$aa, $e(a6) */
    wr8(m, a5 + 0x6E3Bu, rd8(m, a6 + 0x0Eu));        /* 0x0B8D04 move.b $e(a6), $6e3b(a5) */
    wr16(m, a6 + 0x10u, 0u);                         /* 0x0B8D0A clr.w $10(a6) */
    wr16(m, a5 + 0x6E36u, 0x0384u);                  /* 0x0B8D0E move.w #$384, $6e36(a5) */
    wr16(m, a6 + 0x12u, rd16(m, a5 + 0x6E36u));      /* 0x0B8D14 move.w $6e36(a5), $12(a6) */
    wr16(m, a6 + 0x60u, 0x0028u);                    /* 0x0B8D1A move.w #$28, $60(a6) */
    wr16(m, a5 + 0x6F0Cu, 0x0028u);                  /* 0x0B8D20 move.w #$28, $6f0c(a5) */
    push_long(m, r, a6);                             /* 0x0B8D26 pea.l (a6) */
    push_word(m, r, 4u);                             /* 0x0B8D28 move.w #$4, -(a7) */
    push_long(m, r, 0x000B8D32u);                    /* 0x0B8D2C jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                   /* 0x0B8D32 adda.w #6, a7 */
    push_word(m, r, 0x0134u);                        /* 0x0B8D36 move.w #$134, -(a7) */
    push_word(m, r, 0x00A0u);                        /* 0x0B8D3A move.w #$a0, -(a7) */
    push_word(m, r, 0x0030u);                        /* 0x0B8D3E move.w #$30, -(a7) */
    push_long(m, r, 0x000B8D48u);                    /* 0x0B8D42 jsr 0x0AFC24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                   /* 0x0B8D48 lea $6(a7), a7 */
    if ((r->sr & 1u) == 0u) {                        /* 0x0B8D4C bcs.b $b8d6e */
        wr16(m, r->a[3] + 0x12u, 0x0100u);           /* 0x0B8D4E move.w #$100, $12(a3) */
        wr16(m, r->a[3] + 0x2Cu, 6u);                /* 0x0B8D54 move.w #$6, $2c(a3) */
        r->d[0] = (rd32(m, 0x000FFFFEu) >> 16) & 3u; /* 0x0B8D5A bfextu $ffffe.l{14:2}, d0 */
        if ((uint16_t)r->d[0] != 1u)                 /* 0x0B8D62 cmpi.w #$1, d0 ; beq */
            wr16(m, r->a[3] + 0x2Cu, 0x000Cu);       /* 0x0B8D68 move.w #$c, $2c(a3) */
    }
    wr16(m, a5 + 0x49Cu, 0u);                        /* 0x0B8D6E clr.w $49c(a5) */
    wr16(m, a5 + 0x49Eu, 0u);                        /* 0x0B8D72 clr.w $49e(a5) */
    wr16(m, a5 + 0x6E32u, 0u);                       /* 0x0B8D76 clr.w $6e32(a5) */
    wr16(m, a5 + 0x6E34u, 0u);                       /* 0x0B8D7A clr.w $6e34(a5) */
    wr8(m, a6 + 0x72u, 0u);                          /* 0x0B8D7E clr.b $72(a6) */
    wr8(m, a5 + 0x6E3Du, 0u);                        /* 0x0B8D82 clr.b $6e3d(a5) */
    wr8(m, a5 + 0x6E3Du, 0u);                        /* 0x0B8D86 clr.b $6e3d(a5) */
    wr8(m, a5 + 0x6E39u, 0u);                        /* 0x0B8D8A clr.b $6e39(a5) */
    wr8(m, a5 + 0x6E3Au, 0x80u);                     /* 0x0B8D8E move.b #$80, $6e3a(a5) */
    wr16(m, a6 + 0x66u, 0xFFFFu);                    /* 0x0B8D94 move.w #$ffff, $66(a6) */
    wr16(m, a5 + 0x6D06u, 0x0258u);                  /* 0x0B8D9A move.w #$258, $6d06(a5) */
    wr8(m, a5 + 0x6D08u, (uint8_t)(rd8(m, a5 + 0x6D08u) | 0x04u)); /* 0x0B8DA0 bset.b #2 */
    push_long(m, r, 0x000B8DACu);                    /* 0x0B8DA6 jsr 0x0B08B4 */
    if (Bb_0B08B4(m, r) < 0)
        return -1;
    push_long(m, r, 0x000B8B50u);                    /* 0x0B8DAC pea.l $b8b50(pc) */
    push_long(m, r, 0x00446A80u);                    /* 0x0B8DB0 pea.l $446a80.l */
    push_word(m, r, 0x0060u);                        /* 0x0B8DB6 move.w #$60, -(a7) */
    push_word(m, r, 4u);                             /* 0x0B8DBA move.w #$4, -(a7) */
    push_word(m, r, 4u);                             /* 0x0B8DBE move.w #$4, -(a7) */
    push_word(m, r, 4u);                             /* 0x0B8DC2 move.w #$4, -(a7) */
    /* 0x0B8DC6 dc.w $a01f: Line-A 0xA01F palette-copy job (resumes at 0x0B8DC8) */
    if (sLineA_a01f(m, r, 0x000B8DC8u) < 0)
        return -1;
    r->a[7] += 0x10u;                                /* 0x0B8DCA adda.w #$10, a7 */
    push_word(m, r, 0x014Cu);                        /* 0x0B8DCE move.w #$14c, -(a7) */
    push_word(m, r, 0u);                             /* 0x0B8DD2 move.w #$0, -(a7) */
    push_word(m, r, 0u);                             /* 0x0B8DD6 move.w #$0, -(a7) */
    push_long(m, r, 0x000B8DE0u);                    /* 0x0B8DDA jsr 0x0AFC24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                   /* 0x0B8DE0 lea $6(a7), a7 */
    if ((r->sr & 1u) == 0u)                          /* 0x0B8DE4 bcs.b $b8dec */
        wr16(m, r->a[3] + 0x2Cu, 0x00A8u);           /* 0x0B8DE6 move.w #$a8, $2c(a3) */

    r->a[7] += 4u;                                   /* 0x0B8DEC rts */
    return 0;
}
