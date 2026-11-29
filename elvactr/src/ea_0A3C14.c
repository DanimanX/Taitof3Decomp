/* ROM 0x0A3C14: flip the field-parity word A5-0x7EC2, derive the column
 * offset D1 (0x30 when the new parity is zero, else 0) into A5-0x7EC0, then
 * rotate 32 blocks of 256 words in gfx RAM 0x624000-0x62BFFF: each block is
 * copied from column offset D0 (the old A5-0x7EC0) to 0x624000+n and back to
 * column offset D1, stepping a0 by 0x200 per block and 0x800 more after each
 * group of four blocks (0x1000 per group, 8 groups: 0x624000-0x62BFFF).
 * The parity then picks the 0x626000/0x6261FE
 * scroll header pair, and the routine re-inits the sprite list (0x004E38) and
 * the ten-word scroll window at 0x4000D8 (0x0011D2).  Every register it
 * touches is saved by the leading movem and restored by the trailing one. */
#include "ea_auto.h"

/* 0x0011D2: seed the ten-word window at 0x4000D8 from the field parity
 * A5-0x7EC2 (two 20-byte presets), saving/restoring A0.
 *
 *   0011D6  lea.l $4000d8.l,a0
 *   0011DC  tst.w -$7ec2(a5) ; bne.w $1210
 *   0011E4  move.w #$f600,(a0)+ ... move.w #$18,(a0)+   (10 words)
 *   001210  move.w #$a600,(a0)+ ... move.w #$100,(a0)+  (10 words)
 *   001238  movem.l (a7)+,a0 ; rts
 */
static void s_0011D2(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t zero_w[10] = {
        0xF600u, 0xFF80u, 0xF700u, 0xF400u, 0xF800u,
        0xF400u, 0xF900u, 0xFF80u, 0x0029u, 0x0018u
    };
    static const uint16_t nonzero_w[10] = {
        0xA600u, 0x8B80u, 0xA700u, 0x8000u, 0xA800u,
        0x8000u, 0xA900u, 0x8B80u, 0x009Eu, 0x0100u
    };
    const uint16_t *t = (rd16(m, r->a[5] - 0x7EC2u) == 0u) ? zero_w : nonzero_w;
    int i;

    for (i = 0; i < 10; i++)
        wr16(m, 0x4000D8u + 2u * (uint32_t)i, t[i]);   /* 0x0011E4 / 0x001210 */
    r->a[7] += 4u;                                     /* 0x00123C rts */
}

int Ea_0A3C14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;
    uint32_t a0, a1;
    uint16_t d2, d3, d4, d5, w;

    /* 0x0A3C14 movem.l d0-d5/a0-a1,-(a7) */
    r->a[7] = sp - 32u;
    wr32(m, sp - 32u, r->d[0]);
    wr32(m, sp - 28u, r->d[1]);
    wr32(m, sp - 24u, r->d[2]);
    wr32(m, sp - 20u, r->d[3]);
    wr32(m, sp - 16u, r->d[4]);
    wr32(m, sp - 12u, r->d[5]);
    wr32(m, sp - 8u, r->a[0]);
    wr32(m, sp - 4u, r->a[1]);

    d0 = set_word(r->d[0], rd16(m, a5 - 0x7EC0u));     /* 0x0A3C18 move.w -$7ec0(a5),d0 */
    w = (uint16_t)~rd16(m, a5 - 0x7EC2u);              /* 0x0A3C1C not.w -$7ec2(a5) */
    wr16(m, a5 - 0x7EC2u, w);
    /* 0x0A3C20 bra.b $a3c2a */

    /* 0x0A3C2A tst.w -$7ec2(a5) ; seq.b d1 ; ext.w d1 ; andi.w #$30,d1 */
    d1 = set_word(r->d[1], (w == 0u) ? 0x0030u : 0x0000u);
    wr16(m, a5 - 0x7EC0u, (uint16_t)d1);               /* 0x0A3C36 move.w d1,-$7ec0(a5) */

    a0 = 0x624000u;                                    /* 0x0A3C3A lea.l $624000.l,a0 */
    d2 = 7u;                                           /* 0x0A3C40 move.w #$7,d2 */
    for (;;) {                                         /* 0x0A3C44 move.w #$3,d3 (per row group) */
        d3 = 3u;
        for (;;) {                                     /* 0x0A3C48 lea.l $624000.l,a1 */
            a1 = 0x624000u;
            d5 = (uint16_t)d0;                         /* 0x0A3C4E move.w d0,d5 */
            for (d4 = 0xFFu;;) {                       /* 0x0A3C50 move.w #$ff,d4 */
                w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d5); /* 0x0A3C54 */
                wr16(m, a1, w);
                a1 += 2u;
                d5 = (uint16_t)((uint16_t)(d5 + 2u) & 0x1FEu);    /* 0x0A3C58 addq ; 0x0A3C5A andi */
                d4 = (uint16_t)(d4 - 1u);              /* 0x0A3C5E dbra d4 */
                if (d4 == 0xFFFFu) break;
            }
            a1 = 0x624000u;                            /* 0x0A3C62 lea.l $624000.l,a1 */
            d5 = (uint16_t)d1;                         /* 0x0A3C68 move.w d1,d5 */
            for (d4 = 0xFFu;;) {                       /* 0x0A3C6A move.w #$ff,d4 */
                w = rd16(m, a1);                       /* 0x0A3C6E move.w (a1)+,(a0,d5.w) */
                wr16(m, a0 + (uint32_t)(int32_t)(int16_t)d5, w);
                a1 += 2u;
                d5 = (uint16_t)((uint16_t)(d5 + 2u) & 0x1FEu);    /* 0x0A3C72 ; 0x0A3C74 */
                d4 = (uint16_t)(d4 - 1u);              /* 0x0A3C78 dbra d4 */
                if (d4 == 0xFFFFu) break;
            }
            a0 += 0x200u;                              /* 0x0A3C7C lea.l $200(a0),a0 */
            d3 = (uint16_t)(d3 - 1u);                  /* 0x0A3C80 dbra d3 */
            if (d3 == 0xFFFFu) break;
        }
        a0 += 0x800u;                                  /* 0x0A3C84 lea.l $800(a0),a0 */
        d2 = (uint16_t)(d2 - 1u);                      /* 0x0A3C88 dbra d2 */
        if (d2 == 0xFFFFu) break;
    }

    /* 0x0A3C8C tst.w -$7ec2(a5) ; bne.w $a3ca8 */
    if (rd16(m, a5 - 0x7EC2u) != 0u) {
        wr16(m, 0x6261FEu, 0x0800u);                   /* 0x0A3CA8 */
        wr16(m, 0x6261D0u, 0x0000u);                   /* 0x0A3CB0 */
    } else {
        wr16(m, 0x626000u, 0x0800u);                   /* 0x0A3C94 */
        wr16(m, 0x62602Eu, 0x0000u);                   /* 0x0A3C9C */
    }

    push_long(m, r, 0x0A3CBEu);                        /* 0x0A3CB8 jsr $4e38.l */
    (void)Ea_004E38(m, r);
    push_long(m, r, 0x0A3CC4u);                        /* 0x0A3CBE jsr $11d2.l */
    s_0011D2(m, r);

    /* 0x0A3CC4 movem.l (a7)+,d0-d5/a0-a1 ; 0x0A3CC8 rts */
    r->d[0] = rd32(m, sp - 32u);
    r->d[1] = rd32(m, sp - 28u);
    r->d[2] = rd32(m, sp - 24u);
    r->d[3] = rd32(m, sp - 20u);
    r->d[4] = rd32(m, sp - 16u);
    r->d[5] = rd32(m, sp - 12u);
    r->a[0] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;
    return 0;
}
