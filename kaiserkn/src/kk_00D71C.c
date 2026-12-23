/* ROM 0x00D71C: fighter special/throw launch task segment; initializes velocity/state, writes sprite entry, spawns effects 0x4F..0x51, runs to 0x00D87E (yields at 0x00D726 if A5+0x3C25 != 0). */
#include "kk_auto.h"

int Kk_00D71C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint32_t a0;
    uint16_t d0w, d6w, d7w;
    int32_t idx;

    if (r->pc == 0x00D72Au) {
        r->a[7] += 2u;                                             /* 0x00D72A addq.l #$2,a7 */
        goto L_00D72C;
    }

    if (rd8(m, a5 + 0x3C25u) != 0u) {                              /* 0x00D71C..0x00D720 tst.b $3c25(a5) ; beq.b $d72c */
        push_word(m, r, 1u);                                       /* 0x00D722 move.w #$1,-(a7) */
        push_long(m, r, 0x0000D72Au);                              /* 0x00D726 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }

L_00D72C:
    d0w = rd16(m, a2 + 0x60u);                                     /* 0x00D72C move.w $60(a2),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((d0w & 0x8000u) != 0u) {                                   /* 0x00D730 bpl.b $d756 */
        wr8(m, a5 + 0x139Au, 0xFFu);                               /* 0x00D732 st.b $139a(a5) */
        wr16(m, a5 + 0x13A8u, 0x0200u);                            /* 0x00D736 move.w #$200,$13a8(a5) */
        if ((rd8(m, a2 + 3u) & 0x40u) == 0u) {                     /* 0x00D73C..0x00D742 btst.b #$6,$3(a2) ; bne.b $d75c */
            wr16(m, a2 + 0x64u, 0x001Eu);                          /* 0x00D744 move.w #$1e,$64(a2) */
            wr16(m, rd32(m, a2 + 0x6Cu) + 0x64u, 0x001Eu);         /* 0x00D74A move.w #$1e,([$6c,a2],$64) ; 0x00D754 bra.b $d75c */
        }
    } else {
        wr16(m, a5 + 0x13A8u, 0x0028u);                            /* 0x00D756 move.w #$28,$13a8(a5) */
    }

    push_long(m, r, 0x0000D760u);                                  /* 0x00D75C jsr $7c74.w (rts) */
    r->a[7] += 4u;                                                 /* 0x007C74 rts */

    if (rd16(m, a2 + 0x64u) != 0u) {                               /* 0x00D760..0x00D764 tst.w $64(a2) ; beq.b $d76a */
        push_long(m, r, 0x0000D76Au);                              /* 0x00D766 jsr $e66c(pc) */
        if (Kk_00E66C(m, r) != 0) return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x00D76A movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00C5u);                          /* 0x00D76E move.w #$c5,d0 */
    push_long(m, r, 0x0000D778u);                                  /* 0x00D772 jsr $7c16.l */
    if (Kk_007C16(m, r) != 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x00D778 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x0000D780u);                                  /* 0x00D77C jsr $e754(pc) */
    if (Kk_00E754(m, r) != 0) return -1;

    wr32(m, a2 + 0x38u, 0u);                                       /* 0x00D780 clr.l $38(a2) */
    wr32(m, a2 + 0x34u, 0x00020000u);                              /* 0x00D784 move.l #$20000,$34(a2) */
    wr32(m, a2 + 0x3Cu, 0x00050000u);                              /* 0x00D78C move.l #$50000,$3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                              /* 0x00D794 move.l #$ffffc000,$40(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x00D79C move.w $20(a2),$1e(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                       /* 0x00D7A2 clr.w $a8(a2) */
    wr32(m, a2 + 0x7Cu, 0u);                                       /* 0x00D7A6 clr.l $7c(a2) */
    wr32(m, a2 + 0x80u, 0u);                                       /* 0x00D7AA clr.l $80(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x00D7AE clr.w $62(a2) */
    if ((int32_t)rd32(m, a2 + 8u) < 0x00010000) {                  /* 0x00D7B2..0x00D7BA cmpi.l #$10000,$8(a2) ; bge.b $d7c4 */
        wr32(m, a2 + 8u, 0x00010000u);                             /* 0x00D7BC move.l #$10000,$8(a2) */
    }
    if ((rd8(m, a2 + 0x84u) & 1u) == 0u) {                         /* 0x00D7C4..0x00D7CA btst.b #$0,$84(a2) ; bne.b $d7da */
        wr32(m, a2 + 0x34u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x34u))); /* 0x00D7CC neg.l $34(a2) */
    }

    if ((rd8(m, a2 + 3u) & 8u) == 0u && rd16(m, a2 + 0x62u) == 6u) { /* 0x00D7DA..0x00D7E8 */
        /* 0x00D7EA..0x00D7F0 (not counted: impossible, $62(a2) was cleared above) */
        return -1;
    }

    a0 = rd32(m, a2 + 0xAAu);                                      /* 0x00D7F4 movea.l $aa(a2),a0 */
    d0w = rd16(m, a2 + 0x56u);                                     /* 0x00D7F8 move.w $56(a2),d0 */
    idx = (int32_t)(int16_t)d0w * 8;
    d6w = rd16(m, 0x0000D6B6u + (uint32_t)idx);                    /* 0x00D7FC move.w (0xD6B6,d0.w*8),d6 */
    d7w = rd16(m, 0x0000D6B8u + (uint32_t)idx);                    /* 0x00D802 move.w (0xD6B8,d0.w*8),d7 */
    if ((int16_t)rd16(m, a2 + 0x62u) >= 4) {                       /* 0x00D808..0x00D80E cmpi.w #$4,$62(a2) ; blt.b $d81c */
        /* 0x00D810..0x00D816 (not run in this copy, not counted here: validated in another file) */
        d6w = rd16(m, 0x0000D6BAu + (uint32_t)idx);
        d7w = rd16(m, 0x0000D6BCu + (uint32_t)idx);
    }
    if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                         /* 0x00D81C..0x00D822 btst.b #$0,$c(a2) ; bne.b $d826 */
        d6w = (uint16_t)(-(int16_t)d6w);                           /* 0x00D824 neg.w d6 */
    }
    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = set_word(r->d[7], d7w);

    d0w = rd16(m, a2 + 0x62u);                                     /* 0x00D826 move.w $62(a2),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((d0w & 1u) == 0u) {                                        /* 0x00D82A..0x00D82E btst.b #$0,d0 ; bne.b $d850 */
        d0w = (uint16_t)(((int16_t)d0w >> 1) & 3);                 /* 0x00D830..0x00D832 asr.w #1,d0 ; andi.w #3,d0 */
        d0w = (uint16_t)(d0w + 0x12E5u);                           /* 0x00D836 addi.w #$12e5,d0 */
        wr16(m, a0, d0w); a0 += 2u;                                /* 0x00D83A move.w d0,(a0)+ */
        wr16(m, a0, d6w); a0 += 2u;                                /* 0x00D83C move.w d6,(a0)+ */
        wr16(m, a0, d7w); a0 += 2u;                                /* 0x00D83E move.w d7,(a0)+ */
        wr16(m, a0, rd16(m, a2 + 0x10u)); a0 += 2u;                /* 0x00D840 move.w $10(a2),(a0)+ */
        d0w = (uint16_t)((0x0006u | rd16(m, a2 + 0x0Cu)) ^ 0x0100u); /* 0x00D844..0x00D84A moveq #$6,d0 ; or.w $c(a2),d0 ; eori.w #$100,d0 */
        r->d[0] = d0w;
        wr16(m, a0, d0w);                                          /* 0x00D84E move.w d0,(a0) */
    }
    r->a[0] = a0;

    d0w = (uint16_t)(rd16(m, a2 + 0x62u) & 0x000Fu);               /* 0x00D850..0x00D854 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* 0x00D858 bne.b $d87e */
        push_long(m, r, a2);                                       /* 0x00D85A move.l a2,-(a7) */
        push_word(m, r, 0x004Fu);                                  /* 0x00D85C move.w #$4f,-(a7) */
        push_long(m, r, 0x0000D864u);                              /* 0x00D860 jsr $cc4.w */
        if (Kk_000CC4(m, r) != 0) return -1;
        r->a[7] += 6u;                                             /* 0x00D864 addq.l #$6,a7 */

        push_long(m, r, a2);                                       /* 0x00D866 move.l a2,-(a7) */
        push_word(m, r, 0x0050u);                                  /* 0x00D868 move.w #$50,-(a7) */
        push_long(m, r, 0x0000D870u);                              /* 0x00D86C jsr $cc4.w */
        if (Kk_000CC4(m, r) != 0) return -1;
        r->a[7] += 6u;                                             /* 0x00D870 addq.l #$6,a7 */

        push_long(m, r, a2);                                       /* 0x00D872 move.l a2,-(a7) */
        push_word(m, r, 0x0051u);                                  /* 0x00D874 move.w #$51,-(a7) */
        push_long(m, r, 0x0000D87Cu);                              /* 0x00D878 jsr $cc4.w */
        if (Kk_000CC4(m, r) != 0) return -1;
        r->a[7] += 6u;                                             /* 0x00D87C addq.l #$6,a7 */
    }

    push_long(m, r, 0x00D882u);                                    /* 0x00D87E jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at 0x00D882 */
    return Kk_00D7BC(m, r);                                        /* the script is finished: it goes on at 0x00D882 */
}
