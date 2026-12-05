/* ROM 0x0AC730: tail entry of the "animation ended, look for a player" state:
 * call 0x0AF716 (palette flash tick, two Line-A 0xA01F queue jobs) and then
 * fall into the body of 0x0AC752 (object A4): step its animation through
 * 0x0431AE, or when the end bit 7 of A4+2 is set, scan players 1/2 for one
 * within dx < 3 / dy < 2 and record it in the 5:2 field of A4+0x25. */
#include "bb_auto.h"

/* Line-A 0xA01F (handler 0x0ED85C, palette copy job queue), see bb_0B0A10.c. */
static int sLineA_a01f(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_a6 = r->a[6], frame;

    r->a[7] -= 8u;                             /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 jsr */
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

/* ROM 0x0AF716: while A5-0x7FFE is a multiple of 4 (resp. 16) advance the
 * 0x6CE1 (0x6CE0) phase byte, clamp it, and queue the matching palette copy
 * from the pointer tables at 0x0AF7A0 (9 entries) / 0x0AF7C4 (3 entries). */
static int s_0AF716(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint16_t d0;
    uint8_t b;

    d0 = rd16(m, a5 - 0x7FFEu);                /* 0x0AF716 move.w -$7ffe(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d0 &= 0x0003u;                             /* 0x0AF71A andi.w #$3,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == 0u) {                            /* 0x0AF71E bne.b $af75a */
        b = (uint8_t)(rd8(m, a5 + 0x6CE1u) + 1u); /* 0x0AF720 addq.b #1,$6ce1(a5) */
        wr8(m, a5 + 0x6CE1u, b);
        if ((int8_t)b > 8) {                   /* 0x0AF724 cmpi.b #$8 ; 0x0AF72A ble */
            wr8(m, a5 + 0x6CE1u, 0u);          /* 0x0AF72C clr.b $6ce1(a5) */
            b = 0u;
        }
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b; /* 0x0AF730 move.b $6ce1(a5),d0 */
        r->a[1] = rd32(m, 0x0AF7A0u + (uint32_t)(uint16_t)r->d[0] * 4u); /* 0x0AF734 */
        push_long(m, r, r->a[1]);              /* 0x0AF73A pea.l (a1) */
        push_long(m, r, 0x00446E44u);          /* 0x0AF73C move.l #$446e44,-(a7) */
        push_word(m, r, 9u);                   /* 0x0AF742 move.w #$9,-(a7) */
        push_word(m, r, 4u);                   /* 0x0AF746 */
        push_word(m, r, 4u);                   /* 0x0AF74A */
        push_word(m, r, 4u);                   /* 0x0AF74E */
        if (sLineA_a01f(m, r, 0x000AF754u) < 0) /* 0x0AF752 dc.w $a01f */
            return -1;
        r->a[7] += 0x10u;                      /* 0x0AF756 lea.l $10(a7),a7 */
    }
    d0 = rd16(m, a5 - 0x7FFEu);                /* 0x0AF75A move.w -$7ffe(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d0 &= 0x000Fu;                             /* 0x0AF75E andi.w #$f,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == 0u) {                            /* 0x0AF762 bne.b $af79e */
        b = (uint8_t)(rd8(m, a5 + 0x6CE0u) + 1u); /* 0x0AF764 addq.b #1,$6ce0(a5) */
        wr8(m, a5 + 0x6CE0u, b);
        if ((int8_t)b > 2) {                   /* 0x0AF768 cmpi.b #$2 ; 0x0AF76E ble */
            wr8(m, a5 + 0x6CE0u, 0u);          /* 0x0AF770 clr.b $6ce0(a5) */
            b = 0u;
        }
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b; /* 0x0AF774 move.b $6ce0(a5),d0 */
        r->a[1] = rd32(m, 0x0AF7C4u + (uint32_t)(uint16_t)r->d[0] * 4u); /* 0x0AF778 */
        push_long(m, r, r->a[1]);              /* 0x0AF77E pea.l (a1) */
        push_long(m, r, 0x00446E38u);          /* 0x0AF780 move.l #$446e38,-(a7) */
        push_word(m, r, 3u);                   /* 0x0AF786 move.w #$3,-(a7) */
        push_word(m, r, 4u);                   /* 0x0AF78A */
        push_word(m, r, 4u);                   /* 0x0AF78E */
        push_word(m, r, 4u);                   /* 0x0AF792 */
        if (sLineA_a01f(m, r, 0x000AF798u) < 0) /* 0x0AF796 dc.w $a01f */
            return -1;
        r->a[7] += 0x10u;                      /* 0x0AF79A lea.l $10(a7),a7 */
    }
    r->a[7] = sp + 4u;                         /* 0x0AF79E rts */
    return 0;
}

int Bb_0AC730(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5], a4 = r->a[4];
    uint32_t a1;
    uint16_t d0, d1;
    uint8_t b;

    push_long(m, r, 0x000AC734u);              /* 0x0AC730 bsr.w $af716 */
    if (s_0AF716(m, r) < 0)
        return -1;
    /* 0x0AC734 bra.b $ac752: tail entry of 0x0AC752 */
    if (rd8(m, a5 + 0x6CE4u) != 0u)            /* 0x0AC752 tst.b $6ce4(a5) */
        goto done;                             /* 0x0AC756 bne.w $ac7be */
    if ((rd8(m, a4 + 2u) & 0x80u) == 0u) {     /* 0x0AC75A btst.b #$7,$2(a4) */
        push_long(m, r, a4);                   /* 0x0AC762 pea.l (a4) */
        push_long(m, r, 0x000AC76Au);          /* 0x0AC764 jsr $431ae.l */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                         /* 0x0AC76A lea.l $4(a7),a7 */
        b = rd8(m, a4 + 0x25u);                /* 0x0AC76E bclr.b #$0,$25(a4) */
        wr8(m, a4 + 0x25u, (uint8_t)(b & ~0x01u));
        goto done;                             /* 0x0AC774 bra.b $ac7be */
    }
    /* 0x0AC776: scan players 1 and 2 (table 0x0AC7C0) for a nearby one. No
     * capture reaches this arm yet (the captured A4 has bit 7 clear). */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0001u; /* 0x0AC776 move.w #$1,d0 */
    for (;;) {
        uint16_t w;

        wr8(m, a5 + 0x6CE7u, (uint8_t)r->d[0]); /* 0x0AC77A move.b d0,$6ce7(a5) */
        w = rd16(m, a4 + 6u);
        if (rd8(m, (a5 - 0x3280u) + (r->d[0] & 0xFFFFu)) == 2u) { /* 0x0AC77E cmpi.b #$2 */
            a1 = rd32(m, 0x0AC7C0u + (uint32_t)(uint16_t)r->d[0] * 4u); /* 0x0AC788 */
            d1 = rd16(m, a1 + 6u);
            d1 = (uint16_t)(w - d1);           /* 0x0AC792 sub.w $6(a1),d1 */
            if (w < rd16(m, a1 + 6u))          /* 0x0AC796 bcc ; 0x0AC798 neg.w d1 */
                d1 = (uint16_t)-d1;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            if (d1 < 3u) {                     /* 0x0AC79A cmpi.w #$3 ; 0x0AC79E bcc */
                uint16_t y = rd16(m, a4 + 0x0Au);

                d1 = (uint16_t)(y - rd16(m, a1 + 0x0Au)); /* 0x0AC7A0-0x0AC7A4 */
                if (y < rd16(m, a1 + 0x0Au))   /* 0x0AC7A8 bcc ; 0x0AC7AA neg.w d1 */
                    d1 = (uint16_t)-d1;
                r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
                if (d1 < 2u) {                 /* 0x0AC7AC cmpi.w #$2 ; 0x0AC7B0 bcc */
                    b = rd8(m, a4 + 0x25u);    /* 0x0AC7B2 bfins d0,$25(a4){5:2} */
                    wr8(m, a4 + 0x25u, (uint8_t)((b & ~0x06u) | (uint8_t)((r->d[0] & 3u) << 1)));
                    /* 0x0AC7B8 bra.b $ac830: continues in another routine, not captured. */
                    return -1;
                }
            }
        }
        d0 = (uint16_t)(r->d[0] - 1u);         /* 0x0AC7BA dbra d0,$ac77a */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 == 0xFFFFu)
            break;
    }

done:
    r->a[7] = sp;                              /* 0x0AC7BE rts (capture exits here) */
    return 0;
}
