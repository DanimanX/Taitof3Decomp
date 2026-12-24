/* ROM 0x064104: set bit 5 of A5+0x67C2, run transition helper 0x05C3F8(0xFF03) and yield 1 frame; on resume poll 0x05C3F8(0x0003) until negative, then clear tile/scroll RAM via Kk_05C712 and Kk_05FD72, zero A5-0x7EBC/A5-0x7EB4 and yield 8 frames; finally clear bit 5 of A5+0x67C2 and exit task via 0x000CFE (0x000A92). */
#include "kk_auto.h"

/* ROM 0x05C3F8: step screen wipe/fill transition state at A5+0x672A (non-Japan region 0x1FFFFE != 1 path at 0x05C360). */
static int sKk_05C3F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;
    uint32_t a0, a1, a2 = 0u;
    uint32_t d2;
    uint16_t d0w, d1w;

    if (rd16(m, 0x001FFFFEu) == 1u) {                              /* 0x05C3F8..0x05C400 cmpi.w #$1,$1ffffe.l ; bne.w $5c360 */
        /* 0x05C404..0x05C492 (region==1 path; ROM is 3, not reached) */
        return -1; /* not counted: impossible, the region word of this ROM is 3 */
    }

    r->a[7] -= 20u;                                                /* 0x05C360 movem.l d1-d2/a0-a2,-(a7) */
    sp = r->a[7];
    wr32(m, sp + 0u, r->d[1]);
    wr32(m, sp + 4u, r->d[2]);
    wr32(m, sp + 8u, r->a[0]);
    wr32(m, sp + 12u, r->a[1]);
    wr32(m, sp + 16u, r->a[2]);

    a0 = r->a[5] + 0x672Au;
    if ((int16_t)(uint16_t)r->d[0] < 0) {                          /* 0x05C364..0x05C366 tst.w d0 ; bmi.w $5c374 */
        wr16(m, a0, 0u);                                           /* 0x05C378 move.w #$0,(a0) */
        wr32(m, a0 + 4u, 0x0005C67Fu);                             /* 0x05C37C..0x05C380 lea.l $5c67f(pc),a1 ; move.l a1,$4(a0) */
    }

    if ((int32_t)rd32(m, a0) < 0) {                                /* 0x05C38C..0x05C38E tst.l (a0) ; bmi.b $5c36e */
        goto done;
    }

    if (rd16(m, a0) == 4u) {                                       /* 0x05C390..0x05C396 move.w (a0),d0 ; cmpi.w #$4,d0 ; bne.w $5c3d0 */
        d2 = 0u;                                                   /* 0x05C39A moveq #$0,d2 */
        d0w = 5u;                                                  /* 0x05C39C move.w #$5,d0 */
        do {
            a1 = 0x0061C442u - (uint32_t)(int32_t)(int16_t)d2;     /* 0x05C3A0..0x05C3A6 movea.l #$61c442,a1 ; suba.w d2,a1 */
            d1w = 0x0027u;                                         /* 0x05C3A8 move.w #$27,d1 */
            do {
                a2 = rd32(m, a0 + 4u);                             /* 0x05C3AC movea.l $4(a0),a2 */
                wr8(m, a1, rd8(m, a2));                            /* 0x05C3B0 move.b (a2),(a1) */
                a1 -= 2u;                                          /* 0x05C3B2 subq.w #$2,a1 */
                d1w = (uint16_t)(d1w - 1u);                        /* 0x05C3B4 dbra d1,$5c3ac */
            } while (d1w != 0xFFFFu);
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0x0080u)); /* 0x05C3B8 addi.w #$80,d2 */
            d0w = (uint16_t)(d0w - 1u);                            /* 0x05C3BC dbra d0,$5c3a0 */
        } while (d0w != 0xFFFFu);

        wr16(m, a0, 0u);                                           /* 0x05C3C0 move.w #$0,(a0) */
        a2 += 1u;                                                  /* 0x05C3C4 addq.w #$1,a2 */
        if (rd8(m, a2) == 0u) {                                    /* 0x05C3C6..0x05C3C8 tst.b (a2) ; beq.w $5c3da */
            wr32(m, a0, 0xFFFFFFFFu);                              /* 0x05C3DA move.l #$ffffffff,(a0) */
            r->d[0] = set_word(r->d[0], 0xFFFFu);                  /* 0x05C3E0 move.w #$ffff,d0 */
            goto done;
        }
        wr32(m, a0 + 4u, a2);                                      /* 0x05C3CC move.l a2,$4(a0) */
    }

    wr16(m, a0, (uint16_t)(rd16(m, a0) + 1u));                     /* 0x05C3D0 addq.w #$1,(a0) */
    r->d[0] = set_word(r->d[0], 0u);                               /* 0x05C3D2 move.w #$0,d0 */

done:
    r->d[1] = rd32(m, sp + 0u);                                    /* 0x05C36E movem.l (a7)+,d1-d2/a0-a2 */
    r->d[2] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[1] = rd32(m, sp + 12u);
    r->a[2] = rd32(m, sp + 16u);
    r->a[7] = sp + 20u + 4u;                                       /* 0x05C372 rts */
    return 0;
}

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
    if (sKk_05C3F8(m, r) < 0) {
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
    if (sKk_05C3F8(m, r) < 0) {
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
