/* ROM 0x047682: per-frame tick of a small 0x40-byte-aware effect object: when
 * the 0x20C timer expires it re-arms the 0x476AC callback with a random index,
 * otherwise it runs the shared motion/render epilogue at 0x474E8 (integrate
 * 0x1F0 velocity, collision scan 0x307F8, three sprite quads via 0x29AB2, a
 * perspective sprite via 0x29B14 and the depth-table subtract from 0x35050). */
#include "gl_auto.h"

/* ROM 0x0474E8: integrate/render epilogue, returns at its 0x47630 rts.
 * at150e = 1 enters at 0x04750E (the 0x0476AC re-arm arm jumps there). */
static int epilogue(const f3mem_t *m, f3regs_t *r, int at150e)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2;
    uint16_t w;

    if (!at150e && rd8(m, a4 + 0x20Eu) == 0u) {          /* 0x0474E8 tst.b $20e(a4) ; 0x0474EC bne */
        d0 = rd32(m, a4 + 8u);                           /* 0x0474EE movem.l $8(a4),d0-d2 */
        d1 = rd32(m, a4 + 12u);
        d2 = rd32(m, a4 + 16u);
        d0 += 0xFFFFD800u;                               /* 0x0474F4 */
        d1 += 0u;                                        /* 0x0474FA */
        d2 += 0x100u;                                    /* 0x047500 */
        wr32(m, a4 + 0x1F0u, d0);                        /* 0x047506 movem.l d0-d2,$1f0(a4) */
        wr32(m, a4 + 0x1F4u, d1);
        wr32(m, a4 + 0x1F8u, d2);
        /* 0x04750C bra $47538 */
    } else {
        d0 = rd32(m, a4 + 0x1FCu);                       /* 0x04750E movem.l $1fc(a4),d0-d2 */
        d1 = rd32(m, a4 + 0x200u);
        d2 = rd32(m, a4 + 0x204u);
        d0 = (uint32_t)((int32_t)d0 >> 4);               /* 0x047514 asr.l #$4 */
        d1 = (uint32_t)((int32_t)d1 >> 4);
        d2 = (uint32_t)((int32_t)d2 >> 4);
        wr32(m, a4 + 0x1FCu, rd32(m, a4 + 0x1FCu) - d0); /* 0x04751A sub.l d0,$1fc(a4) */
        wr32(m, a4 + 0x200u, rd32(m, a4 + 0x200u) - d1); /* 0x04751E */
        wr32(m, a4 + 0x204u, rd32(m, a4 + 0x204u) - d2); /* 0x047522 */

        d0 = rd32(m, a4 + 0x1FCu);                       /* 0x047526 movem.l $1fc(a4),d0-d2 */
        d1 = rd32(m, a4 + 0x200u);
        d2 = rd32(m, a4 + 0x204u);
        wr32(m, a4 + 0x1F0u, rd32(m, a4 + 0x1F0u) + d0); /* 0x04752C add.l d0,$1f0(a4) */
        wr32(m, a4 + 0x1F4u, rd32(m, a4 + 0x1F4u) + d1); /* 0x047530 */
        wr32(m, a4 + 0x1F8u, rd32(m, a4 + 0x1F8u) + d2); /* 0x047534 */
    }

    r->a[0] = a4 + 0x208u;                               /* 0x047538 lea $208(a4),a0 */
    push_long(m, r, 0x047542u);                          /* 0x04753C jsr $307f8 */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((r->d[1] & 0xFFFFu) != 0u) {                     /* 0x047542 beq $47564 */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                  /* 0x047544 tst.b $6f(a4) ; 0x047548 bne */
            w = (uint16_t)(r->d[1] & 0x3FFFu);           /* 0x04754A move.w d1,d0 ; 0x04754C andi.w #$3fff */
            w = (uint16_t)(rd16(m, a4 + 0x1E2u) - w);    /* 0x047550 sub.w d0,$1e2(a4) */
            wr16(m, a4 + 0x1E2u, w);
            if ((int16_t)w < 0) {                        /* 0x047554 bmi $47632 */
                /* 0x047632 hit path: 0x1F24/0x30884/0x45938/0x46914 etc.
                   0x047632 (no capture reaches it yet, not counted) */
                return -1;
            }
        }
        if ((int16_t)rd16(m, a4 + 0x1E8u) < 0)           /* 0x047558 tst.w $1e8(a4) ; 0x04755C bpl */
            wr16(m, a4 + 0x1E8u, 1u);                    /* 0x04755E move.w #$1,$1e8(a4) */
    }

    r->d[3] = set_word(r->d[3], 0x2Au);                  /* 0x047564 moveq #$2a,d3 */
    if ((int16_t)rd16(m, a4 + 0x1E8u) >= 0) {            /* 0x047566 tst.w $1e8(a4) ; 0x04756A bmi */
        w = (uint16_t)(rd16(m, a4 + 0x1E8u) - 1u);       /* 0x04756C subq.w #$1,$1e8(a4) */
        wr16(m, a4 + 0x1E8u, w);
        if ((int16_t)w >= 0)                             /* 0x047570 bmi */
            r->d[3] = set_word(r->d[3], 2u);             /* 0x047572 moveq #$2,d3 */
    }

    d0 = rd32(m, a4 + 0x1F0u);                           /* 0x047574 movem.l $1f0(a4),d0-d2 */
    d1 = rd32(m, a4 + 0x1F4u);
    d2 = rd32(m, a4 + 0x1F8u);
    r->d[0] = d0 + 0xFFFFEA00u;                          /* 0x04757A */
    r->d[1] = d1 + 0x600u;                               /* 0x047580 */
    r->d[2] = d2 + 0xFFFFE800u;                         /* 0x047586 */
    r->a[0] = 0x00C1400u;                                /* 0x04758C lea $c1400.l,a0 */
    push_long(m, r, 0x047598u);                          /* 0x047592 jsr $29ab2 */
    if (Gl_029AB2(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, a4 + 0x1F0u) + 0xFFFFEC00u;        /* 0x047598..0x04759E */
    r->d[1] = rd32(m, a4 + 0x1F4u) + 0x400u;             /* 0x0475A4 */
    r->d[2] = rd32(m, a4 + 0x1F8u) + 0xFFFFF000u;        /* 0x0475AA */
    push_long(m, r, 0x0475B6u);                          /* 0x0475B0 jsr $29ab2 */
    if (Gl_029AB2(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, a4 + 0x1F0u) + 0xFFFFEE00u;        /* 0x0475B6..0x0475BC */
    r->d[1] = rd32(m, a4 + 0x1F4u) + 0x200u;             /* 0x0475C2 */
    r->d[2] = rd32(m, a4 + 0x1F8u) + 0xFFFFF800u;        /* 0x0475C8 */
    push_long(m, r, 0x0475D4u);                          /* 0x0475CE jsr $29ab2 */
    if (Gl_029AB2(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, a4 + 0x1F0u) + 0x2800u;            /* 0x0475D4 movem.l $1f0(a4),d0-d2 ; 0x0475DA */
    r->d[1] = rd32(m, a4 + 0x1F4u);
    r->d[2] = rd32(m, a4 + 0x1F8u);
    r->a[0] = 0x00C13F2u;                                /* 0x0475E0 lea $c13f2.l,a0 */
    push_long(m, r, 0x0475ECu);                          /* 0x0475E6 jsr $29b14 */
    if (Gl_029B14(m, r) < 0)
        return -1;

    wr8(m, a4 + 0x1EBu, (uint8_t)(r->d[4] & 0xFFu));     /* 0x0475EC move.b d4,$1eb(a4) */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] & 0xFFu)); /* 0x0475F0 andi.w #$ff,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((r->d[4] & 0xFFFFu) << 6)); /* 0x0475F4 lsl.w #$6,d4 */

    r->a[0] = 0x00035050u;                               /* 0x0475F6 lea $35050.l,a0 */
    /* 0x0475FC sub.w $a(a0,d4.w),d0 (brief ext 0x400a:
       D4, long? no -- word index, scale 1, disp 0x0A) */
    w = (uint16_t)rd16(m, 0x00035050u + (uint32_t)(int32_t)(int16_t)(r->d[4] & 0xFFFFu) + 0x0Au);
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) - w)); /* 0x0475FC */
    wr16(m, a4 + 0x1ECu, (uint16_t)r->d[0]);             /* 0x047600 movem.w d0-d1,$1ec(a4) */
    wr16(m, a4 + 0x1EEu, (uint16_t)r->d[1]);

    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x1E2u));   /* 0x047606 move.w $1e2(a4),d2 */
    if ((int16_t)(r->d[2] & 0xFFFFu) < 0) {              /* 0x04760A bmi $47630 (rts) */
        r->a[7] += 4u;
        return 0;
    }
    /* 0x04760C..0x04762A: render with plane 2 and then fall into the rts */
    r->a[0] = a4 + 0x208u;                               /* 0x04760C lea $208(a4),a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x1ECu));   /* 0x047610 movem.w $1ec(a4),d0-d1 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x1EEu));
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);         /* 0x047616 swap d2 */
    r->d[2] = set_word(r->d[2], 2u);                     /* 0x047618 move.w #$2,d2 */
    r->d[3] = set_word(r->d[3], 4u);                     /* 0x04761C move.w #$4,d3 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x1EBu); /* 0x047620 move.b $1eb(a4),d4 */
    r->d[5] = rd32(m, a4 + 0x1F0u);                      /* 0x047624 movem.l $1f0(a4),d5-d7 */
    r->d[6] = rd32(m, a4 + 0x1F4u);
    r->d[7] = rd32(m, a4 + 0x1F8u);
    push_long(m, r, 0x047630u);                          /* 0x04762A jsr $30446 */
    if (Gl_030446(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                       /* 0x047630 rts */
    return 0;
}

int Gl_047682(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w = (uint16_t)(rd16(m, a4 + 0x20Cu) - 1u);  /* 0x047682 subq.w #$1,$20c(a4) */
    wr16(m, a4 + 0x20Cu, w);
    if ((int16_t)w >= 0)                                 /* 0x047686 bpl.w $474e8 */
        return epilogue(m, r, 0);

    /* not-taken arm, 0x04768A..: re-arm the 0x476AC callback with a random index */
    wr32(m, a4 + 0x1E4u, 0x000476ACu);                   /* 0x04768A move.l #$476ac,$1e4(a4) */
    wr16(m, a4 + 0x20Cu, 4u);                            /* 0x047692 move.w #$4,$20c(a4) */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, r->a[5] - 0x7F0Au); /* 0x047698 move.b -$7f0a(a5),d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] & 3u)); /* 0x04769C andi.w #$3,d3 */
    r->a[0] = 0x00044F04u;                               /* 0x0476A0 lea $44f04(pc),a0 */
    r->a[2] = a4 + 0x1F0u;                               /* 0x0476A4 lea $1f0(a4),a2 */
    push_long(m, r, 0x0476ACu);                          /* 0x0476A8 jsr $44baa(pc) */
    if (Gl_044BAA(m, r) < 0)
        return -1;

    /* ROM 0x0476AC: one more tick of the re-armed 0x20C timer, then the 0x4750E
     * epilogue entry (BPL) or the 0x1E0 clear and its rts. */
    w = (uint16_t)(rd16(m, a4 + 0x20Cu) - 1u);           /* 0x0476AC subq.w #$1,$20c(a4) */
    wr16(m, a4 + 0x20Cu, w);
    if ((int16_t)w >= 0)                                 /* 0x0476B0 bpl.w $4750e */
        return epilogue(m, r, 1);
    wr16(m, a4 + 0x1E0u, 0u);                            /* 0x0476B4 clr.w $1e0(a4) */
    r->a[7] += 4u;                                       /* 0x0476B8 rts */
    return 0;
}
