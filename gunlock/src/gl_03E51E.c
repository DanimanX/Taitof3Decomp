/* ROM 0x03E51E: one frame of a falling/rotating object state: apply gravity
 * (-$2954(A5) per frame), count down A4+0x88, then either the sub-state chain
 * 0x3E536/0x3E548 or the shared velocity/motion tail (0x3E572 -> 0x3F344). */
#include "gl_auto.h"

/* ROM 0x009E5E: D0.w &= 0xFF, D0 = sign-extended word from the 0x4000-based
 * cosine table at ROM 0x9F76 (A0 = 0x9F76). Leaf, plain rts. */
static void sub_09E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;                              /* 0x009E5E lea.l $116(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
              | (uint16_t)(rd16(m, 0x00009F76u + (r->d[0] & 0xFFu) * 2u)); /* 0x009E66 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                      /* 0x009E6C rts */
}

/* ROM 0x030880: clear the object's collision layers -- for each set bit of
 * the byte at A4+0x3C write 0xFF into the A5+0x464A table (stride 0x1C0), same
 * for A4+0x3E with A5+0x544A, then clr.l A4+0x3C. A0 = A4+0x3C at the end. */
static void sub_030880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = a4 + 0x3Cu;
    uint8_t d0;
    uint16_t d1;

    r->a[0] = a0;                                       /* 0x030880 lea.l $3c(a4),a0 */
    r->d[2] = 8u;                                       /* 0x030884 moveq #$8,d2 */
    d0 = rd8(m, a0);                                    /* 0x030886 move.b (a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (d0 != 0u) {                                     /* 0x030888 beq.b $30892 */
        uint32_t a1 = 0x408000u + 0x464Au;              /* 0x03088A lea.l $464a(a5),a1 */
        r->a[1] = a1;
        r->d[1] = set_word(r->d[1], 0u);                /* 0x0308A4 moveq #$0,d1 */
        for (d1 = 0;; d1++) {
            if (((d0 >> (d1 & 7u)) & 1u) != 0u)         /* 0x0308A6 btst.l d1,d0 */
                wr8(m, a1, 0xFFu);                      /* 0x0308AA st.b (a1) */
            a1 += 0x1C0u;                               /* 0x0308AC lea.l $1c0(a1),a1 */
            r->a[1] = a1;
            r->d[1] = set_word(r->d[1], (uint16_t)(d1 + 1u));
            if ((uint16_t)(d1 + 1u) >= 8u)              /* 0x0308B2 cmp.w d2,d1 ; bcs */
                break;
        }
    }
    d0 = rd8(m, a0 + 2u);                               /* 0x030892 move.b $2(a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (d0 != 0u) {                                     /* 0x030896 beq.b $308a0 */
        uint32_t a1 = 0x408000u + 0x544Au;              /* 0x030898 lea.l $544a(a5),a1 */
        r->a[1] = a1;
        r->d[1] = set_word(r->d[1], 0u);
        for (d1 = 0;; d1++) {
            if (((d0 >> (d1 & 7u)) & 1u) != 0u)         /* 0x0308A6 btst.l d1,d0 */
                wr8(m, a1, 0xFFu);
            a1 += 0x1C0u;
            r->a[1] = a1;
            r->d[1] = set_word(r->d[1], (uint16_t)(d1 + 1u));
            if ((uint16_t)(d1 + 1u) >= 8u)
                break;
        }
    }
    wr32(m, a0, 0u);                                    /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                      /* 0x0308A2 rts */
}

int Gl_03E51E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t prev, w;

    /* 0x03E51E move.l -$2954(a5),d0 ; neg.l d0 ; add.l d0,$c(a4) */
    r->d[0] = 0u - rd32(m, a5 - 0x2954u);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);

    /* 0x03E528 subq.w #$1,$88(a4) ; bhi.b $3e572 */
    prev = rd16(m, a4 + 0x88u);
    wr16(m, a4 + 0x88u, (uint16_t)(prev - 1u));
    if (prev >= 2u) {
        goto motion_tail;                               /* 0x03E572 */
    }

    /* 0x03E52E move.l #$3e536,$4(a4) */
    wr32(m, a4 + 4u, 0x0003E536u);

    /* 0x03E536 tst.w $26(a4) ; bmi.b $3e548 */
    w = rd16(m, a4 + 0x26u);
    if ((w & 0x8000u) == 0u) {
        wr32(m, a4 + 4u, 0x0003E548u);                  /* 0x03E53C move.l #$3e548,$4(a4) */
        wr8(m, a4 + 0xF2u, 0xFFu);                      /* 0x03E544 st.b $f2(a4) */
    }

    /* 0x03E548 cmpi.w #$20,$26(a4) ; bmi.b $3e572 */
    if ((int16_t)w < 0x20) {
        goto motion_tail;
    }

    /* 0x03E550 move.l $1c(a4),d0 ; move.l d0,$64(a4) ; move.l #$3e590,$4(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x64u, r->d[0]);
    wr32(m, a4 + 4u, 0x0003E590u);

    /* 0x03E590 cmpi.l #$7f00,$10(a4) ; bhi.b $3e5b0 */
    if (rd32(m, a4 + 0x10u) > 0x7F00u) {
        /* 0x03E5B0 .. 0x03E5C8 tst.b $d0(a4) ; ... ; jsr $9e5e.l */
        if (rd8(m, a4 + 0xD0u) != 0u) {
            wr8(m, a4 + 0xD1u, 0xFFu);                  /* 0x03E5B6 st.b $d1(a4) */
        }
        /* 0x03E5BA moveq #$0,d0 ; move.b $6e(a4),d0 ; addq.b #$1,d0 ; move.b d0,$6e(a4) */
        r->d[0] = 0u;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Eu);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 1u);
        wr8(m, a4 + 0x6Eu, (uint8_t)r->d[0]);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];
        push_long(m, r, 0x0003E5CEu);
        sub_09E5E(m, r);                                /* 0x03E5C8 jsr $9e5e.l */
        /* 0x03E5CE asl.l #$1,d0 ; addi.l #$8000,d0 */
        r->d[0] = (r->d[0] << 1) + 0x8000u;
        /* 0x03E5D6 move.l $10(a4),d2 ; move.l d0,$10(a4) ; sub.l d2,d0 */
        r->d[2] = rd32(m, a4 + 0x10u);
        wr32(m, a4 + 0x10u, r->d[0]);
        r->d[0] -= r->d[2];
        wr32(m, a4 + 0x20u, r->d[0]);                   /* 0x03E5E0 move.l d0,$20(a4) */
        /* 0x03E5E4 move.l $64(a4),d2 ; move.b d1,d0 ; jsr $9e5e.l */
        r->d[2] = rd32(m, a4 + 0x64u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1];
        push_long(m, r, 0x0003E5F0u);
        sub_09E5E(m, r);
        /* 0x03E5F0 asr.l #$8,d0 ; muls.w d2,d0 ; asr.l #$6,d0 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
        r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0]
                             * (int32_t)(int16_t)(uint16_t)r->d[2]);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
        wr32(m, a4 + 0x1Cu, r->d[0]);                   /* 0x03E5F6 move.l d0,$1c(a4) */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]); /* 0x03E5FA add.l d0,$c(a4) */
        r->d[0] = rd32(m, a4 + 0x18u);                  /* 0x03E5FE move.l $18(a4),d0 */
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x03E602 add.l d0,$8(a4) */
        Gl_03F436(m, r);                                /* 0x03E606 jmp $3f436(pc) */
        return 0;
    }

    /* 0x03E59A sf.b $d2(a4) ; subi.w #$40,$46(a4) ; move.l #$3e68a,$4(a4) */
    wr8(m, a4 + 0xD2u, 0u);
    wr16(m, a4 + 0x46u, (uint16_t)(rd16(m, a4 + 0x46u) - 0x40u));
    wr32(m, a4 + 4u, 0x0003E68Au);
    Gl_03E68A(m, r);                                    /* 0x03E5AC jmp $3e68a(pc) */
    return 0;

motion_tail:
    /* 0x03E572 tst.b $d0(a4) ; beq.b $3e57c ; st.b $d1(a4) */
    if (rd8(m, a4 + 0xD0u) != 0u) {
        wr8(m, a4 + 0xD1u, 0xFFu);
    }
    /* 0x03E57C move.l $18(a4),d0 ; add.l d0,$8(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
    /* 0x03E584 move.l $1c(a4),d0 ; add.l d0,$c(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
    if (Gl_03F344(m, r) < 0) {                          /* 0x03E58C jmp $3f344(pc) */
        /* Gl_03F344 stops at 0x03F3EA (the Z flag of 0x025B6A is not returned)
         * or at the 0x03F6C6 screen-exit tail (0x030880 not translated there). */
        if (rd8(m, a4 + 0xD2u) != 0u) {
            /* 0x03F3EA bne.b $3f40c -- Z is the callee's last tst.w 2(a2,d2/d0.w) */
            if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)(uint16_t)r->d[2]) == 0u
                || rd16(m, r->a[2] + 2u + (int32_t)(int16_t)(uint16_t)r->d[0]) == 0u) {
                /* 0x03F3EC sf.b $d2(a4) ; 0x03F3F0 move.b $44(a4),d4 ; move.w #$5,d2 */
                wr8(m, a4 + 0xD2u, 0u);
                r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);
                r->d[2] = set_word(r->d[2], 5u);
                push_long(m, r, 0x0003F3FEu);
                Gl_03058A(m, r);                        /* 0x03F3F8 jsr $3058a.l */
                r->d[2] = rd32(m, a4 + 0x3Cu);          /* 0x03F3FE move.l $3c(a4),d2 */
                r->d[2] &= 0xFF00FF00u;                 /* 0x03F402 andi.l #$ff00ff00,d2 */
                wr8(m, a4 + 0xD0u,
                    (uint16_t)r->d[2] != 0u ? 0xFFu : 0x00u); /* 0x03F408 sne.b $d0(a4) */
            }
            /* 0x03F40C tst.b $d4(a4) ; bne.b $3f414 ; 0x03F412 rts */
            if (rd8(m, a4 + 0xD4u) == 0u) {
                r->a[7] += 4u;
                return 0;
            }
            /* 0x03F414 move.w $24(a4),d0 ; move.w $26(a4),d1 ; addi.w #$b0,d1 */
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x24u));
            r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x26u));
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0xB0u));
            if ((uint16_t)r->d[1] > 0x0160u) {           /* 0x03F420 cmpi.w #$160,d1 ; bhi */
                goto screen_exit;
            }
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0xA0u));
            if ((uint16_t)r->d[0] > 0x0140u) {           /* 0x03F42C cmpi.w #$140,d0 ; bhi */
                goto screen_exit;
            }
            r->a[7] += 4u;                              /* 0x03F434 rts */
            return 0;
        }
        if (r->d[0] == 0x00000100u) {
            return -1;                                  /* 0x03F6D0 (0x0308B8/0x3AF72 not translated) */
        }
    screen_exit:
        /* 0x03F6C6 jsr $30880 ; clr.w (a4) ; rts */
        push_long(m, r, 0x0003F6CCu);
        sub_030880(m, r);
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }
    return 0;
}
