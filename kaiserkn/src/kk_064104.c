/* ROM 0x064104: set bit 5 of A5+0x67C2, run transition helper 0x05C3F8(0xFF03) and yield 1 frame; on resume poll 0x05C3F8(0x0003) until negative, then clear tile/scroll RAM via Kk_05C712 and Kk_05FD72, zero A5-0x7EBC/A5-0x7EB4 and yield 8 frames; finally clear bit 5 of A5+0x67C2 and exit task via 0x000CFE (0x000A92). */
#include "kk_auto.h"

int Kk_064104(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x064114u: goto L_064114;
    case 0x00064104u:
        goto L_064104;
    case 0x0006411Cu:
        goto L_06411C;
    case 0x00064150u:
        goto L_064150;
    default:
        return -1;
    }

L_064104:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x20u)); /* 0x064104 bset.b #$5,$67c2(a5) */
    r->d[0] = set_word(r->d[0], 0xFF03u);                          /* 0x06410A move.w #$ff03,d0 */
    push_long(m, r, 0x00064114u);                                  /* 0x06410E jsr $5c3f8.l */
    if ((r->pc = 0x05C3F8u, Kk_05C3F8(m, r)) < 0) {
        return -1;
    }
L_064114:
    push_word(m, r, 1u);                                           /* 0x064114 move.w #$1,-(a7) */
    push_long(m, r, 0x0006411Cu);                                  /* 0x064118 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_06411C:
    r->a[7] += 2u;                                                 /* 0x06411C addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], 3u);                               /* 0x06411E move.w #$3,d0 */
    push_long(m, r, 0x00064128u);                                  /* 0x064122 jsr $5c3f8.l */
    if ((r->pc = 0x05C3F8u, Kk_05C3F8(m, r)) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x064128..0x06412A tst.w d0 ; bpl.b $64114 */
        push_word(m, r, 1u);                                       /* 0x064114 move.w #$1,-(a7) */
        push_long(m, r, 0x0006411Cu);                              /* 0x064118 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }
    push_long(m, r, 0x00064132u);                                  /* 0x06412C jsr $5c712.l */
    if (Kk_05C712(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00064138u);                                  /* 0x064132 jsr $5fd72.l */
    if (Kk_05FD72(m, r) < 0) {
        return -1;
    }
    wr32(m, a5 - 0x7EBCu, 0u);                                     /* 0x064138 move.l #$0,-$7ebc(a5) */
    wr32(m, a5 - 0x7EB4u, 0u);                                     /* 0x064140 move.l #$0,-$7eb4(a5) */
    push_word(m, r, 8u);                                           /* 0x064148 move.w #$8,-(a7) */
    push_long(m, r, 0x00064150u);                                  /* 0x06414C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_064150:
    r->a[7] += 2u;                                                 /* 0x064150 addq.l #$2,a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x20u));/* 0x064152 bclr.b #$5,$67c2(a5) */
    push_long(m, r, 0x0006415Cu);                                  /* 0x064158 jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                                /* 0x000CFE movea.l $40e162.l,a6 */
    wr16(m, r->a[6] - 2u, 0u);                                     /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x000A92u;                                             /* 0x000D08 bra.w $a92 */
    return 0;
}
