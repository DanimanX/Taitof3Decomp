/* ROM 0x044AF2: per-player "stage interaction" scan over the four player slots
 * (D6 = 0..3): for each slot whose flag bits (A5-0xAE0 & mask[D6] == val[D6])
 * are set and whose long timer A5+0x462+4*D6 is >= 0x2100, run the player's
 * pending action (state byte A5+0x208/0x209 -> command 0x7A, the seq.b flag of
 * the random draw -> 0x78, the charge counter A5+0x48F/0x490 -> 0x2A, the
 * A5-0x326B == 2 sub-scan -> 0x4C/0x22), then age the slot timers. */
#include "bb_auto.h"

/* Line-A 0xA014 (0x0EA2BC -> table[0x14] = 0x0E9B1E, the random step): the
 * handler saves D0/A0 in its own frame and 0x0E9B1E stores the new seed at
 * A6-8, which is that save slot, so the restored D0 is the new seed and D1 the
 * old one. */
static uint16_t ccr_cmp16(uint16_t old_sr, uint16_t dst, uint16_t src)
{
    uint16_t res = (uint16_t)(dst - src);
    uint16_t ccr = old_sr & 0x0010u; /* preserve X */
    if (res & 0x8000u) ccr |= 0x0008u;
    if (res == 0u) ccr |= 0x0004u;
    if (((dst ^ src) & (dst ^ res)) & 0x8000u) ccr |= 0x0002u;
    if (dst < src) ccr |= 0x0001u;
    return ccr;
}

static uint16_t ccr_cmp32(uint16_t old_sr, uint32_t dst, uint32_t src)
{
    uint32_t res = dst - src;
    uint16_t ccr = old_sr & 0x0010u; /* preserve X */
    if (res & 0x80000000u) ccr |= 0x0008u;
    if (res == 0u) ccr |= 0x0004u;
    if (((dst ^ src) & (dst ^ res)) & 0x80000000u) ccr |= 0x0002u;
    if (dst < src) ccr |= 0x0001u;
    return ccr;
}

static void line_a_14(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t ccr)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];
    uint16_t sr_trap = (uint16_t)((r->sr & 0xFF00u) | (ccr & 0x001Fu));

    r->a[7] -= 8u;                             /* the Line-A exception frame */
    wr16(m, r->a[7] + 0u, sr_trap);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, r->a[6]);                  /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->a[0] = ret_pc;                          /* 0x0EA2C4-CA */
    r->d[0] = (sv_d0 & 0xFFFF0000u) | 0x0014u; /* 0x0EA2C8/D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 jsr 0x0E9B1E */
    if (Bb_0E9B1E(m, r) < 0) {
        r->a[6] = rd32(m, frame);
        r->a[7] = sp0;
        return;
    }
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; rte */
    r->sr = sr_trap;
    r->a[7] = sp0;
}

/* 32-bit / 16-bit unsigned divide the way divu.w leaves it: quotient in the
 * low word, remainder in the high word. */
static uint32_t divu_w(uint32_t d, uint16_t s)
{
    return ((d & 0xFFFFu) % s) << 16 | ((d & 0xFFFFu) / s);
}

int Bb_044AF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d6w;

    if (rd8(m, a5 + 0x1F6u) != 0u)             /* 0x044AF2 tst.b $1f6(a5) */
        goto done;                             /* 0x044AF6 bne.w $44d42 */
    if (rd8(m, a5 + 0x1F7u) != 0u)             /* 0x044AFA tst.b $1f7(a5) */
        goto done;                             /* 0x044AFE bne.w $44d42 */

    line_a_14(m, r, 0x00044B06u, (uint16_t)((r->sr & 0x0010u) | 0x0004u)); /* 0x044B02 dc.w $a014 ; 0x044B04 nop */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0x3FFFu));
                                               /* 0x044B06 andi.w #$3fff,d0 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) |
              (((r->d[0] & 0xFFFFu) == 0u) ? 0xFFu : 0x00u); /* 0x044B0A seq.b d3 */
    r->d[7] = 3u;                              /* 0x044B0C moveq #$3,d7 */
    r->d[6] = 0u;                              /* 0x044B0E moveq #$0,d6 */
    for (;;) {
        d6w = (uint16_t)r->d[6];
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0xAE0u);   /* 0x044B10 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |
                  (uint16_t)((r->d[0] & 0xFFFFu) & rd16(m, 0x00044D44u + 4u * (uint32_t)d6w));
                                               /* 0x044B14 and.w $22e(a16,d6.w*4),d0 */
        if ((uint16_t)r->d[0] != rd16(m, 0x00044D46u + 4u * (uint32_t)d6w))
            goto tail;                         /* 0x044B1A cmp.w ; 0x044B20 bne.w $44d2c */
        if ((int32_t)(rd32(m, a5 + 0x462u + 4u * (uint32_t)d6w) - 0x2100u) < 0)
            goto tail;                         /* 0x044B24 cmpi.l #$2100 ; 0x044B2E bmi.w */
        if (rd8(m, a5 - 0x326Bu) != 2u)
            goto lbl_c2e;                      /* 0x044B32 cmpi.b #$2 ; 0x044B38 bne.w $44c2e */
        if (rd8(m, a5 + 0x208u) == 0u)
            goto lbl_b8a;                      /* 0x044B3C tst.b ; 0x044B40 beq.b $44b8a */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x209u);     /* 0x044B42 move.b $209(a5),d0 */
        if ((r->d[0] & 0xFFu) == 0u)
            goto lbl_b8a;                      /* 0x044B46 beq.b $44b8a */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(r->d[0] & 0xFFu);
                                               /* 0x044B48 ext.w d0 */
        wr8(m, a5 + 0x208u, 0u);               /* 0x044B4A clr.b $208(a5) */
        wr8(m, a5 + 0x209u, 0u);               /* 0x044B4E clr.b $209(a5) */
        push_word(m, r, (uint16_t)r->d[0]);                         /* 0x044B52 */
        push_word(m, r, rd16(m, 0x00044D54u + 2u * (uint32_t)d6w)); /* 0x044B54 */
        push_word(m, r, (uint16_t)r->d[0]);                         /* 0x044B5A */
        push_word(m, r, 3u);                                        /* 0x044B5C */
        push_long(m, r, rd32(m, 0x00044D5Cu + 8u * (uint32_t)d6w)); /* 0x044B60 */
        push_long(m, r, rd32(m, 0x00044D60u + 8u * (uint32_t)d6w)); /* 0x044B66 */
        push_long(m, r, 0u);                                        /* 0x044B6C pea.l $0.w */
        push_word(m, r, 0x007Au);                                   /* 0x044B70 */
        push_long(m, r, 0x00044B78u);                               /* 0x044B74 jsr 0x042694 */
        /* 0x042694 (no capture reaches it yet, not counted): the dispatcher
         * stores its result at A6-8, which is the movem frame of the Line-A
         * handler, so the callee's stack window decides D0/D1/A0/A1 there.
         * The harness ignores that window, so no C translation can be proven
         * against a capture: report the call as undecompiled. */
        return -1;
        r->a[7] += 0x16u;                      /* 0x044B78 adda.w #$16,a7 */
        wr32(m, a5 + 0x462u + 4u * (uint32_t)d6w, 0u);              /* 0x044B7C */
        goto tail;                             /* 0x044B86 bra.w $44d2c */

    lbl_b8a:                                   /* 0x044B8A */
        if ((r->d[3] & 0xFFu) == 0u)
            goto lbl_bc6;                      /* 0x044B8C beq.b $44bc6 */
        r->d[3] &= 0xFFFFFF00u;                /* 0x044B8E clr.b d3 */
        push_word(m, r, rd16(m, 0x00044D54u + 2u * (uint32_t)d6w)); /* 0x044B90 */
        push_word(m, r, d6w);                                       /* 0x044B96 */
        push_word(m, r, 2u);                                        /* 0x044B98 */
        push_long(m, r, rd32(m, 0x00044D5Cu + 8u * (uint32_t)d6w)); /* 0x044B9C */
        push_long(m, r, rd32(m, 0x00044D60u + 8u * (uint32_t)d6w)); /* 0x044BA2 */
        push_long(m, r, 0u);                                        /* 0x044BA8 pea.l $0.w */
        push_word(m, r, 0x0078u);                                   /* 0x044BAC */
        push_long(m, r, 0x00044BB4u);                               /* 0x044BB0 jsr 0x042694 */
        /* 0x042694 (no capture reaches it yet, not counted): the dispatcher
         * stores its result at A6-8, which is the movem frame of the Line-A
         * handler, so the callee's stack window decides D0/D1/A0/A1 there.
         * The harness ignores that window, so no C translation can be proven
         * against a capture: report the call as undecompiled. */
        return -1;
        r->a[7] += 0x14u;                      /* 0x044BB4 adda.w #$14,a7 */
        wr32(m, a5 + 0x462u + 4u * (uint32_t)d6w, 0u);              /* 0x044BB8 */
        goto tail;                             /* 0x044BC2 bra.w $44d2c */

    lbl_bc6:                                   /* 0x044BC6 */
        if (rd8(m, a5 + 0x48Fu) == 0u)
            goto lbl_c2e;                      /* 0x044BCA beq.b $44c2e */
        if ((int8_t)rd8(m, a5 + 0x490u) >= 6)
            goto lbl_c2e;                      /* 0x044BCC cmpi.b #$6 ; 0x044BD2 bpl.b */
        uint8_t old490 = rd8(m, a5 + 0x490u);
        uint8_t new490 = (uint8_t)(old490 + 1u);
        uint16_t loop_ccr = 0u;
        wr8(m, a5 + 0x48Fu, (uint8_t)(rd8(m, a5 + 0x48Fu) - 1u));   /* 0x044BD4 */
        wr8(m, a5 + 0x490u, new490);                                 /* 0x044BD8 */
        if (new490 < old490) loop_ccr |= 0x0011u;
        if (old490 == 0x7Fu) loop_ccr |= 0x0002u;
        if (new490 == 0u) loop_ccr |= 0x0004u;
        if (new490 & 0x80u) loop_ccr |= 0x0008u;
        for (;;) {
            line_a_14(m, r, 0x00044BE0u, loop_ccr); /* 0x044BDC dc.w $a014 ; 0x044BDE nop */
            r->d[0] &= 0x0000FFFFu;            /* 0x044BE0 andi.l #$ffff,d0 */
            r->d[0] = divu_w(r->d[0], 6u);     /* 0x044BE6 divu.w #$6,d0 */
            r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);   /* 0x044BEA swap d0 */
            if ((uint8_t)r->d[0] != rd8(m, a5 + 0x491u))
                break;                         /* 0x044BEC cmp.b $491(a5),d0 ; 0x044BF0 beq.b */
            loop_ccr = (uint16_t)((r->sr & 0x0010u) | 0x0004u);
        }
        wr8(m, a5 + 0x491u, (uint8_t)r->d[0]); /* 0x044BF2 move.b d0,$491(a5) */
        push_word(m, r, (uint16_t)r->d[0]);                         /* 0x044BF6 */
        push_word(m, r, rd16(m, 0x00044D54u + 2u * (uint32_t)d6w)); /* 0x044BF8 */
        push_word(m, r, d6w);                                       /* 0x044BFE */
        push_word(m, r, 3u);                                        /* 0x044C00 */
        push_long(m, r, rd32(m, 0x00044D5Cu + 8u * (uint32_t)d6w)); /* 0x044C04 */
        push_long(m, r, rd32(m, 0x00044D60u + 8u * (uint32_t)d6w)); /* 0x044C0A */
        push_long(m, r, 0u);                                        /* 0x044C10 pea.l $0.w */
        push_word(m, r, 0x002Au);                                   /* 0x044C14 */
        push_long(m, r, 0x00044C1Cu);                               /* 0x044C18 jsr 0x042694 */
        /* 0x042694 (no capture reaches it yet, not counted): the dispatcher
         * stores its result at A6-8, which is the movem frame of the Line-A
         * handler, so the callee's stack window decides D0/D1/A0/A1 there.
         * The harness ignores that window, so no C translation can be proven
         * against a capture: report the call as undecompiled. */
        return -1;
        r->a[7] += 0x16u;                      /* 0x044C1C adda.w #$16,a7 */
        wr32(m, a5 + 0x462u + 4u * (uint32_t)d6w, 0u);              /* 0x044C20 */
        goto tail;                             /* 0x044C2A bra.w $44d2c */

    lbl_c2e: {                                 /* 0x044C2E */
        if ((int8_t)rd8(m, a5 + 0x1FEu) >= 0x8)
            goto lbl_ce0;                      /* 0x044C2E cmpi.b #$8 ; 0x044C34 bpl.w */
        r->a[0] = rd32(m, a5 + 0x154u);        /* 0x044C38 movea.l $154(a5),a0 */
        r->a[0] = rd32(m, r->a[0] + 0x0Cu);    /* 0x044C3C movea.l $c(a0),a0 */
        r->d[5] = 4u;                          /* 0x044C40 moveq #$4,d5 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) |
                  rd16(m, a5 + 0x486u + 2u * (uint32_t)d6w);         /* 0x044C42 */
        r->d[4] &= 0x0000FFFFu;                /* 0x044C48 andi.l #$ffff,d4 */
        r->d[4] = divu_w(r->d[4], 5u);         /* 0x044C4E divu.w #$5,d4 */
        r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);   /* 0x044C52 swap d4 */
        for (;;) {
            uint16_t d4w = (uint16_t)r->d[4];

            r->d[1] = (r->d[1] & 0xFFFFFF00u) |
                      rd8(m, r->a[0] + 6u + (uint32_t)(int16_t)d4w); /* 0x044C54 move.b $6(a0,d4.w),d1 */
            if ((r->d[1] & 0xFFu) == 0u)
                goto lbl_ccc;                  /* 0x044C5A beq.b $44ccc */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(r->d[1] & 0xFFu);
                                               /* 0x044C5C ext.w d1 */
            uint32_t mul_res = (r->d[1] & 0xFFFFu) * 0x3Cu;
            uint16_t mul_ccr = (uint16_t)((r->sr & 0x0010u)
                                          | ((mul_res & 0x80000000u) ? 0x0008u : 0u)
                                          | ((mul_res == 0u) ? 0x0004u : 0u));
            uint32_t cmp_rhs;
            uint16_t cmp_ccr;
            r->d[1] = mul_res;                                       /* 0x044C5E mulu.w #$3c,d1 */
            line_a_14(m, r, 0x00044C66u, mul_ccr); /* 0x044C62 dc.w $a014 ; 0x044C64 nop */
            r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) *
                                 (int32_t)(int16_t)(r->d[1] & 0xFFFFu));
                                               /* 0x044C66 muls.w d1,d0 */
            r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);             /* 0x044C68 asr.l #$2,d0 */
            r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);             /* 0x044C6A swap d0 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) |
                      (uint16_t)((r->d[1] & 0xFFFFu) + (r->d[0] & 0xFFFFu)); /* 0x044C6C */
            cmp_rhs = rd32(m, a5 + 0x472u + 4u * (uint32_t)d4w);
            if ((int32_t)(r->d[1] - cmp_rhs) >= 0)
                goto lbl_ccc;                  /* 0x044C6E cmp.l ; 0x044C74 bpl.b */
            cmp_ccr = ccr_cmp32((uint16_t)r->sr, r->d[1], cmp_rhs);
            line_a_14(m, r, 0x00044C7Au, cmp_ccr); /* 0x044C76 dc.w $a014 ; 0x044C78 */
            if ((int16_t)(r->d[0] & 0xFFFFu) < 0)
                goto lbl_ccc;                  /* 0x044C7A tst.w d0 ; 0x044C7C bmi.b */
            push_word(m, r, d4w);                                       /* 0x044C7E */
            push_word(m, r, rd16(m, 0x00044D54u + 2u * (uint32_t)d6w)); /* 0x044C80 */
            push_word(m, r, d6w);                                       /* 0x044C86 */
            push_word(m, r, 3u);                                        /* 0x044C88 */
            push_long(m, r, rd32(m, 0x00044D5Cu + 8u * (uint32_t)d6w)); /* 0x044C8C */
            push_long(m, r, rd32(m, 0x00044D60u + 8u * (uint32_t)d6w)); /* 0x044C92 */
            push_long(m, r, 0u);                                        /* 0x044C98 pea.l $0.w */
            push_word(m, r, 0x004Cu);                                   /* 0x044C9C */
            push_long(m, r, 0x00044CA4u);                               /* 0x044CA0 */
            /* 0x042694 (no capture reaches it yet, not counted): see the 0x7A
             * site above. */
            return -1;
            r->a[7] += 0x16u;                  /* 0x044CA4 adda.w #$16,a7 */
            wr32(m, a5 + 0x472u + 4u * (uint32_t)d4w, 0u);              /* 0x044CA8 */
            r->d[4] = (r->d[4] & 0xFFFF0000u) |
                      (uint16_t)((r->d[4] & 0xFFFFu) + 1u);             /* 0x044CB2 addi.w #$1,d4 */
            r->d[4] &= 0x0000FFFFu;            /* 0x044CB6 andi.l #$ffff,d4 */
            r->d[4] = divu_w(r->d[4], 5u);     /* 0x044CBC divu.w #$5,d4 */
            r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);   /* 0x044CC0 swap d4 */
            wr16(m, a5 + 0x486u + 2u * (uint32_t)d6w, (uint16_t)r->d[4]); /* 0x044CC2 */
            goto tail;                         /* 0x044CC8 bra.w $44d2c */

        lbl_ccc:                               /* 0x044CCC */
            r->d[4] = (r->d[4] & 0xFFFF0000u) |
                      (uint16_t)((r->d[4] & 0xFFFFu) + 1u);             /* 0x044CCC addi.w #$1,d4 */
            r->d[4] &= 0x0000FFFFu;            /* 0x044CD0 andi.l #$ffff,d4 */
            r->d[4] = divu_w(r->d[4], 5u);     /* 0x044CD6 divu.w #$5,d4 */
            r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);   /* 0x044CDA swap d4 */
            r->d[5] = (r->d[5] & 0xFFFF0000u) |
                      (uint16_t)((r->d[5] & 0xFFFFu) - 1u);             /* 0x044CDC dbra d5 */
            if ((r->d[5] & 0xFFFFu) == 0xFFFFu)
                goto lbl_ce0;
        }
    }

    lbl_ce0: {                                 /* 0x044CE0 */
        uint16_t w35a = rd16(m, a5 + 0x35Au);
        if ((int16_t)w35a < 0x10)
            goto lbl_ce8;                      /* 0x044CE0 cmpi.w #$10 ; 0x044CE6 bpl.b */
        goto lbl_d22;
    lbl_ce8:
        line_a_14(m, r, 0x00044CECu, ccr_cmp16((uint16_t)r->sr, w35a, 0x0010u)); /* 0x044CE8 dc.w $a014 ; 0x044CEA */
        r->d[0] &= 0x0000FFFFu;                /* 0x044CEC andi.l #$ffff,d0 */
        if ((int32_t)(r->d[0] - 0x3333u) >= 0)
            goto lbl_d22;                      /* 0x044CF2 cmpi.l #$3333 ; 0x044CF8 bpl.b */
        push_word(m, r, rd16(m, 0x00044D54u + 2u * (uint32_t)d6w));     /* 0x044CFA */
        push_word(m, r, d6w);                                           /* 0x044D00 */
        push_word(m, r, 2u);                                            /* 0x044D02 */
        push_long(m, r, rd32(m, 0x00044D5Cu + 8u * (uint32_t)d6w));     /* 0x044D06 */
        push_long(m, r, rd32(m, 0x00044D60u + 8u * (uint32_t)d6w));     /* 0x044D0C */
        push_long(m, r, 0u);                                            /* 0x044D12 pea.l $0.w */
        push_word(m, r, 0x0022u);                                       /* 0x044D16 */
        push_long(m, r, 0x00044D1Eu);                                   /* 0x044D1A */
        /* 0x042694 (no capture reaches it yet, not counted): the dispatcher
         * stores its result at A6-8, which is the movem frame of the Line-A
         * handler, so the callee's stack window decides D0/D1/A0/A1 there.
         * The harness ignores that window, so no C translation can be proven
         * against a capture: report the call as undecompiled. */
        return -1;
        r->a[7] += 0x14u;                      /* 0x044D1E adda.w #$14,a7 */
    }

    lbl_d22:                                   /* 0x044D22 */
        wr32(m, a5 + 0x462u + 4u * (uint32_t)d6w, 0u);

    tail:                                      /* 0x044D2C */
        r->d[0] = rd32(m, a5 + 0x158u);        /* 0x044D2C move.l $158(a5),d0 */
        wr32(m, a5 + 0x462u + 4u * (uint32_t)d6w,
             rd32(m, a5 + 0x462u + 4u * (uint32_t)d6w) + r->d[0]);      /* 0x044D30 */
        wr32(m, a5 + 0x472u + 4u * (uint32_t)d6w,
             rd32(m, a5 + 0x472u + 4u * (uint32_t)d6w) + 1u);           /* 0x044D36 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) |
                  (uint16_t)((r->d[6] & 0xFFFFu) + 1u);                 /* 0x044D3C addq.l #1,d6 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) |
                  (uint16_t)((r->d[7] & 0xFFFFu) - 1u);                 /* 0x044D3E dbra d7 */
        if ((r->d[7] & 0xFFFFu) != 0xFFFFu)
            continue;
        break;
    }

done:
    r->a[7] += 4u;                             /* 0x044D42 rts */
    return 0;
}
