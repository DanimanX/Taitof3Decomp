/* ROM 0x095686: drafted by Strata (scripts/strata_game.py), bit-exact on its capture. */
/* ROM 0x0956AE: Launch a moving effect and advance its airborne and ground phases. */
#include "gl_auto.h"

/* DATA 0x095686-0x0956AD: words indexed by the loads at 0x0956F2 and 0x0956FA. */
/* ROM 0x009E4E: sign extend the selected trigonometric table entry. */
static int sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E4E..0x009E5C */
    r->a[0] = 0x9EF6u;
    r->d[0] = (int16_t)rd16(m, r->a[0] + 2u * (r->d[0] & 255u));
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x009E5E: sign extend the selected trigonometric table entry. */
static int sub_009E5E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E5E..0x009E6C */
    r->a[0] = 0x9F76u;
    r->d[0] = (int16_t)rd16(m, r->a[0] + 2u * (r->d[0] & 255u));
    r->a[7] += 4u;
    return 0;
}

/* Sound dispatch from gl_013C96.c, not reached by the launch captures. */
/* 0x0B55EA: send a length-prefixed packet to the sound ring. */
static void send_packet(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, ret);
    uint32_t p = r->a[5] + 0x7122u;                        /* 0x0B55EA */
    unsigned n = rd8(m, p);                                /* 0x0B55EE, 0x0B55F0 */
    for (unsigned i = 0; i < n; ++i) {                     /* 0x0B55F6, 0x0B55F8, 0x0B5604 */
        wr8(m, r->a[1] + (int16_t)r->d[1], rd8(m, p++));   /* 0x0B55F2, 0x0B55FA */
        r->d[1] = set_word(r->d[1], (r->d[1] + 1u) & 0x3FFu); /* 0x0B55FE, 0x0B5600 */
    }
    r->a[7] += 4u;                                         /* 0x0B5608 */
}

/* 0x0B574E: replace the effect on the selected channel. D0/A2 are
 * scratch until the enclosing dispatcher's MOVEM restores them. */
static void queue_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a = r->a[0], p = r->a[5] + 0x7122u;
    uint8_t bank = rd8(m, a), channel = rd8(m, a + 2u);
    uint16_t index = (bank - 1u) << 3;                     /* 0x0B574E, 0x0B5750, 0x0B5752, 0x0B5756 */
    index = (index & 0xFF00u) | (uint8_t)(index + channel); /* 0x0B5758 */
    uint32_t slot = r->a[5] + 0x7075u + (int16_t)index;
    push_long(m, r, slot);                                 /* 0x0B575C */
    uint8_t old = rd8(m, slot);                            /* 0x0B5762 */
    if (old) {                                             /* 0x0B5768 */
        wr16(m, p, 0x058Fu);                               /* 0x0B576A, 0x0B576E */
        wr8(m, p + 2u, bank);                              /* 0x0B5772 */
        wr8(m, p + 3u, channel);                           /* 0x0B5774 */
        wr8(m, p + 4u, old);                               /* 0x0B5778 */
        send_packet(m, r, 0x0B577Eu);                      /* 0x0B577A */
    }
    wr16(m, p, 0x068Du);                                   /* 0x0B577E, 0x0B5782 */
    wr8(m, p + 2u, bank);                                  /* 0x0B5786 */
    wr8(m, p + 3u, channel);                               /* 0x0B5788 */
    wr8(m, p + 4u, rd8(m, a + 3u));                        /* 0x0B578C */
    wr8(m, p + 5u, rd8(m, a + 4u));                        /* 0x0B5790 */
    send_packet(m, r, 0x0B5798u);                          /* 0x0B5794 */
    wr16(m, p, 0x068Eu);                                   /* 0x0B5798, 0x0B579C */
    wr8(m, p + 2u, bank);                                  /* 0x0B57A0 */
    wr8(m, p + 3u, channel);                               /* 0x0B57A2 */
    wr8(m, p + 4u, rd8(m, a + 5u));                        /* 0x0B57A6 */
    wr8(m, p + 5u, rd8(m, a + 1u));                        /* 0x0B57AA */
    send_packet(m, r, 0x0B57B2u);                          /* 0x0B57AE */
    slot = rd32(m, r->a[7]);                               /* 0x0B57B2 */
    wr8(m, slot, rd8(m, a + 5u));                          /* 0x0B57B4 */
    r->a[7] += 8u;                                         /* 0x0B57B8 */
}

/* 0x0B5698: bit 7 selects a second packet. Only the slot index and
 * the second packet mask it off, the slot itself holds the full byte. */
static void queue_track(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a = r->a[0], p = r->a[5] + 0x7122u;
    uint8_t id = rd8(m, a);                               /* 0x0B5698, 0x0B569A */
    int dual = id & 0x80u;                               /* 0x0B569C */
    wr8(m, r->a[5] + 0x70A2u + (id & 0x7Fu), id);        /* 0x0B569E, 0x0B56A2, 0x0B56C8..0x0B56D4 */
    wr16(m, p, 0x0381u);                                 /* 0x0B56A6, 0x0B56AA, 0x0B56D6, 0x0B56DA */
    wr8(m, p + 2u, id);                                  /* 0x0B56AE, 0x0B56DE */
    send_packet(m, r, dual ? 0x0B56E4u : 0x0B56B4u);     /* 0x0B56B0, 0x0B56E0 */
    wr16(m, p, 0x0486u);                                 /* 0x0B56B4..0x0B56C2, 0x0B56E4..0x0B56F2 */
    wr8(m, p + 2u, id);
    wr8(m, p + 3u, rd8(m, a + 1u));
    send_packet(m, r, dual ? 0x0B56F6u : 0x0B56C6u);
    if (dual) {                                          /* 0x0B56F6..0x0B5704 */
        wr16(m, p, 0x0486u);
        wr8(m, p + 2u, id & 0x7Fu);
        wr8(m, p + 3u, rd8(m, a + 1u));
        send_packet(m, r, 0x0B5708u);
    }
    r->a[7] += 4u;                                       /* 0x0B56C6, 0x0B5708 */
}

/* 0x0B562A: the stage uses command type 0 (music) and 2 (effects). */
static int play_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((!(rd8(m, a5 - 0x5D1Cu) & 0x80u) &&                /* 0x0B562A, 0x0B562E */
         (!rd8(m, a5 - 0x5D50u) || !rd8(m, a5 - 0x5CF7u))) || /* 0x0B5630..0x0B563A */
        (rd8(m, a5 - 0x7F5Cu) & 0x80u)) {                  /* 0x0B563E, 0x0B5642 */
        r->a[7] += 4u;                                     /* 0x0B563C */
        return 0;
    }
    for (int i = 2; i >= 0; --i) push_long(m, r, r->a[i]); /* 0x0B5644 */
    for (int i = 2; i >= 0; --i) push_long(m, r, r->d[i]);
    uint16_t id = rd16(m, r->a[7] + 0x1Cu);                /* 0x0B564E */
    if (!rd8(m, a5 + 0x70A0u) && !(id & 0x8000u) &&        /* 0x0B5648, 0x0B564C, 0x0B5652 */
        id <= rd16(m, 0x0B5EB4u)) {                        /* 0x0B5654, 0x0B565A, 0x0B565C */
        r->a[1] = 0xC00000u;                               /* 0x0B565E */
        r->d[1] = set_word(r->d[1], rd16(m, 0xC00480u) >> 1); /* 0x0B5664, 0x0B5668 */
        r->a[0] = rd32(m, rd32(m, a5 + 0x709Cu) + 4u * id); /* 0x0B566A, 0x0B566E */
        uint8_t type = rd8(m, r->a[0]++);                  /* 0x0B5672, 0x0B5674 */
        r->d[0] = rd16(m, 0x0B568Eu + 2u * type);          /* 0x0B5676, 0x0B567A, 0x0B567C */
        push_long(m, r, 0x0B5682u);                        /* 0x0B567E */
        if (r->d[0] == 0xAu) {
            queue_track(m, r);
        } else if (r->d[0] == 0xC0u) {
            queue_effect(m, r);
        } else {
            return -1;
        }
        wr16(m, 0xC00480u, r->d[1] * 2u);                  /* 0x0B5682, 0x0B5684 */
    }
    for (unsigned i = 0; i < 3; ++i) {                     /* 0x0B5688 */
        r->d[i] = rd32(m, r->a[7] + i * 4u);
        r->a[i] = rd32(m, r->a[7] + 12u + i * 4u);
    }
    r->a[7] += 28u;                                        /* 0x0B568C */
    return 0;
}


static int launch_effect(const f3mem_t *m, f3regs_t *r)
{
    /* Resume at a saved task PC or object update callback. */
    if (r->pc == 0x09574Eu) goto L09574E;
    if (r->pc == 0x0957A6u) goto L0957A6;
    if (r->pc == 0x09582Au) goto L09582A;
    if (r->pc == 0x095886u) goto L095886;
    if (r->pc == 0x09591Au) goto L09591A;
    if (r->pc == 0x095996u) goto L095996;

    /* 0x0956AE tst.w -$5ce4(a5) */
    /* 0x0956B2 bne.w $95794 */
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) != 0) goto L095794;
    /* 0x0956B6 move.b -$34ef(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x34EFu));
    /* 0x0956BA andi.b #$3, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 0x3u);
    /* 0x0956BE beq.w $95794 */
    if ((uint8_t)r->d[0] == 0) goto L095794;
    /* 0x0956C2 move.w #$c, $46(a4) */
    wr16(m, r->a[4] + 0x46u, 0xCu);
    /* 0x0956C8 move.w #$3b, $36(a4) */
    wr16(m, r->a[4] + 0x36u, 0x3Bu);
    /* 0x0956CE move.b $41(a4), $38(a4) */
    wr8(m, r->a[4] + 0x38u, rd8(m, r->a[4] + 0x41u));
    /* 0x0956D4 clr.b $39(a4) */
    wr8(m, r->a[4] + 0x39u, 0u);
    /* 0x0956D8 move.l #$800, d0 */
    r->d[0] = 0x800u;
    /* 0x0956DE move.l d0, $28(a4) */
    wr32(m, r->a[4] + 0x28u, r->d[0]);
    /* 0x0956E2 move.l d0, $2c(a4) */
    wr32(m, r->a[4] + 0x2Cu, r->d[0]);
    /* 0x0956E6 move.w -$5cf0(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x5CF0u));
    /* 0x0956EA move.w $ff62(a16, d0.w * 2), $74(a4) */
    wr16(m, r->a[4] + 0x74u, rd16(m, 0x9564Eu + (int16_t)r->d[0] * 2));
    /* 0x0956F2 move.w $ff7a(a16, d0.w * 2), $7e(a4) */
    wr16(m, r->a[4] + 0x7Eu, rd16(m, 0x9566Eu + (int16_t)r->d[0] * 2));
    /* 0x0956FA move.w $9568e(pc, d0.w), $82(a4) */
    wr16(m, r->a[4] + 0x82u, rd16(m, 0x9568Eu + (int16_t)r->d[0] * 2));
    /* 0x095700 move.w #$1a4, $86(a4) */
    wr16(m, r->a[4] + 0x86u, 0x1A4u);
    /* 0x095706 move.b $38(a4), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));
    /* 0x09570A move.w #$200, d2 */
    r->d[2] = set_word(r->d[2], 0x200u);
    /* 0x09570E move.w #$e, d3 */
    r->d[3] = set_word(r->d[3], 0xEu);
    /* 0x095712 move.b d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[1]);
    /* 0x095714 jsr $9e5e.l */
    push_long(m, r, 0x09571Au);
    if (sub_009E5E(m, r) < 0) return -1;
    /* 0x09571A muls.w d2, d0 */
    r->d[0] = (int16_t)r->d[0] * (int16_t)r->d[2];
    /* 0x09571C asr.l d3, d0 */
    r->d[0] = (int32_t)r->d[0] >> (r->d[3] & 63u);
    /* 0x09571E move.l d0, $18(a4) */
    wr32(m, r->a[4] + 0x18u, r->d[0]);
    /* 0x095722 move.b d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[1]);
    /* 0x095724 jsr $9e4e.l */
    push_long(m, r, 0x09572Au);
    if (sub_009E4E(m, r) < 0) return -1;
    /* 0x09572A muls.w d2, d0 */
    r->d[0] = (int16_t)r->d[0] * (int16_t)r->d[2];
    /* 0x09572C asr.l d3, d0 */
    r->d[0] = (int32_t)r->d[0] >> (r->d[3] & 63u);
    /* 0x09572E move.l d0, $1c(a4) */
    wr32(m, r->a[4] + 0x1Cu, r->d[0]);
    /* 0x095732 move.l #$fffffe00, $20(a4) */
    wr32(m, r->a[4] + 0x20u, 0xFFFFFE00u);
    /* 0x09573A clr.w $78(a4) */
    wr16(m, r->a[4] + 0x78u, 0u);
    /* 0x09573E clr.w $7a(a4) */
    wr16(m, r->a[4] + 0x7Au, 0u);
    /* 0x095742 jsr $95f12(pc) */
    push_long(m, r, 0x095746u);
    if (Gl_095F12(m, r) < 0) return -1;
    /* 0x095746 move.l #$9574e, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x9574Eu);
L09574E:
    /* 0x09574E tst.w -$5ce4(a5) */
    /* 0x095752 bne.b $95794 */
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) != 0) goto L095794;
    /* 0x095754 tst.l $10(a4) */
    /* 0x095758 beq.b $95798 */
    if ((uint32_t)rd32(m, r->a[4] + 0x10u) == 0) goto L095798;
    /* 0x09575A move.l $18(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x18u);
    /* 0x09575E move.l $1c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x1Cu);
    /* 0x095762 asr.l #$5, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x5u;
    /* 0x095764 asr.l #$5, d1 */
    r->d[1] = (int32_t)r->d[1] >> 0x5u;
    /* 0x095766 sub.l d0, $18(a4) */
    wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) - r->d[0]);
    /* 0x09576A sub.l d1, $1c(a4) */
    wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) - r->d[1]);
    /* 0x09576E movem.l $18(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x18u + 8u);
    /* 0x095774 add.l d0, $8(a4) */
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + r->d[0]);
    /* 0x095778 add.l d1, $c(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x09577C add.l d2, $10(a4) */
    wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) + r->d[2]);
    /* 0x095780 bpl.b $95786 */
    if ((int32_t)rd32(m, r->a[4] + 0x10u) >= 0) goto L095786;
    /* 0x095782 clr.l $10(a4) */
    wr32(m, r->a[4] + 0x10u, 0u);
L095786:
    /* 0x095786 lea.l $95a92(pc), a0 */
    r->a[0] = 0x95A92u;
    /* 0x09578A nop */
    /* 0x09578C jsr $2941e.l */
    push_long(m, r, 0x095792u);
    if (Gl_02941E(m, r) < 0) return -1;
    /* 0x095792 rts */
    r->a[7] += 4u;
    return 0;
L095794:
    /* 0x095794 clr.w (a4) */
    wr16(m, r->a[4], 0u);
    /* 0x095796 rts */
    r->a[7] += 4u;
    return 0;
L095798:
    /* 0x095798 move.w $82(a4), $76(a4) */
    wr16(m, r->a[4] + 0x76u, rd16(m, r->a[4] + 0x82u));
    /* 0x09579E move.l #$957a6, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x957A6u);
L0957A6:
    /* 0x0957A6 tst.w -$5ce4(a5) */
    /* 0x0957AA bne.b $95794 */
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) != 0) goto L095794;
    /* 0x0957AC tst.w $76(a4) */
    /* 0x0957B0 beq.b $957e4 */
    if ((uint16_t)rd16(m, r->a[4] + 0x76u) == 0) goto L0957E4;
    /* 0x0957B2 jsr $25632.l */
    push_long(m, r, 0x0957B8u);
    if (Gl_025632(m, r) < 0) return -1;
    /* 0x0957B8 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x0957BA beq.b $957ce */
    if ((uint16_t)r->d[0] == 0) goto L0957CE;
    /* 0x0957BC andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x0957C0 sub.w d0, $36(a4) */
    wr16(m, r->a[4] + 0x36u, rd16(m, r->a[4] + 0x36u) - r->d[0]);
    /* 0x0957C4 bpl.b $957ce */
    if ((int16_t)rd16(m, r->a[4] + 0x36u) >= 0) goto L0957CE;
    /* 0x0957C6 addq.w #$6, -$4732(a5) */
    wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + 0x6u);
    /* 0x0957CA bra.w $95974 */
    goto L095974;
L0957CE:
    /* 0x0957CE subq.w #$1, $76(a4) */
    wr16(m, r->a[4] + 0x76u, rd16(m, r->a[4] + 0x76u) - 0x1u);
    /* 0x0957D2 subq.w #$1, $86(a4) */
    wr16(m, r->a[4] + 0x86u, rd16(m, r->a[4] + 0x86u) - 0x1u);
    /* 0x0957D6 lea.l $95b22(pc), a0 */
    r->a[0] = 0x95B22u;
    /* 0x0957DA nop */
    /* 0x0957DC jsr $2947a.l */
    push_long(m, r, 0x0957E2u);
    if (Gl_02947A(m, r) < 0) return -1;
    /* 0x0957E2 rts */
    r->a[7] += 4u;
    return 0;
L0957E4:
    /* 0x0957E4 clr.w $44(a4) */
    wr16(m, r->a[4] + 0x44u, 0u);
    /* 0x0957E8 clr.w $7c(a4) */
    wr16(m, r->a[4] + 0x7Cu, 0u);
    /* 0x0957EC clr.w $84(a4) */
    wr16(m, r->a[4] + 0x84u, 0u);
    /* 0x0957F0 move.w #$1, $80(a4) */
    wr16(m, r->a[4] + 0x80u, 0x1u);
    /* 0x0957F6 move.l $8(a4), $60(a4) */
    wr32(m, r->a[4] + 0x60u, rd32(m, r->a[4] + 0x8u));
    /* 0x0957FC move.l $c(a4), $64(a4) */
    wr32(m, r->a[4] + 0x64u, rd32(m, r->a[4] + 0xCu));
    /* 0x095802 jsr $959f0(pc) */
    push_long(m, r, 0x095806u);
    if (Gl_0959F0(m, r) < 0) return -1;
    /* 0x095806 moveq #$0, d2 */
    r->d[2] = 0x0u;
    /* 0x095808 move.b $38(a4), d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));
    /* 0x09580C lsr.b #$3, d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[2] >> 0x3u);
    /* 0x09580E move.l $602(a16, d2.w * 8), d0 */
    r->d[0] = rd32(m, 0x95E12u + (int16_t)r->d[2] * 8);
    /* 0x095814 move.l $600(a16, d2.w * 8), d1 */
    r->d[1] = rd32(m, 0x95E16u + (int16_t)r->d[2] * 8);
    /* 0x09581A add.l d0, $8(a4) */
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x8u) + r->d[0]);
    /* 0x09581E add.l d1, $c(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x095822 move.l #$9582a, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x9582Au);
L09582A:
    /* 0x09582A tst.w -$5ce4(a5) */
    /* 0x09582E bne.w $95794 */
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) != 0) goto L095794;
    /* 0x095832 tst.w $80(a4) */
    /* 0x095836 beq.w $95794 */
    if ((uint16_t)rd16(m, r->a[4] + 0x80u) == 0) goto L095794;
    /* 0x09583A cmpi.w #$ff, $44(a4) */
    /* 0x095840 beq.b $9587e */
    if ((uint16_t)rd16(m, r->a[4] + 0x44u) == (uint16_t)0xFFu) goto L09587E;
    /* 0x095842 move.w $7e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x7Eu));
    /* 0x095846 add.w d0, $44(a4) */
    wr16(m, r->a[4] + 0x44u, rd16(m, r->a[4] + 0x44u) + r->d[0]);
    /* 0x09584A cmpi.w #$100, $44(a4) */
    /* 0x095850 blt.b $95858 */
    if ((int16_t)rd16(m, r->a[4] + 0x44u) < (int16_t)0x100u) goto L095858;
    /* 0x095852 move.w #$ff, $44(a4) */
    wr16(m, r->a[4] + 0x44u, 0xFFu);
L095858:
    /* 0x095858 jsr $95d4a(pc) */
    push_long(m, r, 0x09585Cu);
    if (Gl_095D4A(m, r) < 0) return -1;
    /* 0x09585C jsr $95a74(pc) */
    push_long(m, r, 0x095860u);
    if (Gl_095A74(m, r) < 0) return -1;
    /* 0x095860 subq.w #$1, $86(a4) */
    wr16(m, r->a[4] + 0x86u, rd16(m, r->a[4] + 0x86u) - 0x1u);
    /* 0x095864 lea.l $95b92(pc), a0 */
    r->a[0] = 0x95B92u;
    /* 0x095868 nop */
    /* 0x09586A jsr $2947a.l */
    push_long(m, r, 0x095870u);
    if (Gl_02947A(m, r) < 0) return -1;
    /* 0x095870 lea.l $95c00(pc), a0 */
    r->a[0] = 0x95C00u;
    /* 0x095874 nop */
    /* 0x095876 jsr $2947a.l */
    push_long(m, r, 0x09587Cu);
    if (Gl_02947A(m, r) < 0) return -1;
    /* 0x09587C rts */
    r->a[7] += 4u;
    return 0;
L09587E:
    /* 0x09587E move.l #$95886, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x95886u);
L095886:
    /* 0x095886 tst.w -$5ce4(a5) */
    /* 0x09588A bne.w $95794 */
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) != 0) goto L095794;
    /* 0x09588E tst.w $80(a4) */
    /* 0x095892 beq.w $95794 */
    if ((uint16_t)rd16(m, r->a[4] + 0x80u) == 0) goto L095794;
    /* 0x095896 move.b -$34ef(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x34EFu));
    /* 0x09589A andi.b #$3, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 0x3u);
    /* 0x09589E beq.b $958c2 */
    if ((uint8_t)r->d[0] == 0) goto L0958C2;
    /* 0x0958A0 tst.w $86(a4) */
    /* 0x0958A4 bmi.b $958c2 */
    if ((int16_t)rd16(m, r->a[4] + 0x86u) < 0) goto L0958C2;
    /* 0x0958A6 move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x0958AA move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x0958AE move.l $60(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x60u);
    /* 0x0958B2 move.l $64(a4), d3 */
    r->d[3] = rd32(m, r->a[4] + 0x64u);
    /* 0x0958B6 jsr $b7b6.l */
    push_long(m, r, 0x0958BCu);
    if (Gl_00B7B6(m, r) < 0) return -1;
    /* 0x0958BC cmpi.w #$48, d1 */
    /* 0x0958C0 bge.b $958e2 */
    if ((int16_t)r->d[1] >= (int16_t)0x48u) goto L0958E2;
L0958C2:
    /* 0x0958C2 jsr $95d4a(pc) */
    push_long(m, r, 0x0958C6u);
    if (Gl_095D4A(m, r) < 0) return -1;
    /* 0x0958C6 jsr $95a74(pc) */
    push_long(m, r, 0x0958CAu);
    if (Gl_095A74(m, r) < 0) return -1;
    /* 0x0958CA tst.w $86(a4) */
    /* 0x0958CE bmi.b $958d4 */
    if ((int16_t)rd16(m, r->a[4] + 0x86u) < 0) goto L0958D4;
    /* 0x0958D0 subq.w #$1, $86(a4) */
    wr16(m, r->a[4] + 0x86u, rd16(m, r->a[4] + 0x86u) - 0x1u);
L0958D4:
    /* 0x0958D4 lea.l $95c00(pc), a0 */
    r->a[0] = 0x95C00u;
    /* 0x0958D8 nop */
    /* 0x0958DA jsr $2947a.l */
    push_long(m, r, 0x0958E0u);
    if (Gl_02947A(m, r) < 0) return -1;
    /* 0x0958E0 rts */
    r->a[7] += 4u;
    return 0;
L0958E2:
    /* 0x0958E2 move.w #$100, $44(a4) */
    wr16(m, r->a[4] + 0x44u, 0x100u);
    /* 0x0958E8 move.w #$1, $7c(a4) */
    wr16(m, r->a[4] + 0x7Cu, 0x1u);
    /* 0x0958EE move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x0958F2 move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x0958F6 moveq #$0, d2 */
    r->d[2] = 0x0u;
    /* 0x0958F8 move.b $38(a4), d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));
    /* 0x0958FC lsr.b #$3, d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[2] >> 0x3u);
    /* 0x0958FE add.l $512(a16, d2.w * 8), d0 */
    r->d[0] = r->d[0] + rd32(m, 0x95E12u + (int16_t)r->d[2] * 8);
    /* 0x095904 add.l $510(a16, d2.w * 8), d1 */
    r->d[1] = r->d[1] + rd32(m, 0x95E16u + (int16_t)r->d[2] * 8);
    /* 0x09590A move.l d0, $60(a4) */
    wr32(m, r->a[4] + 0x60u, r->d[0]);
    /* 0x09590E move.l d1, $64(a4) */
    wr32(m, r->a[4] + 0x64u, r->d[1]);
    /* 0x095912 move.l #$9591a, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x9591Au);
L09591A:
    /* 0x09591A tst.w -$5ce4(a5) */
    /* 0x09591E bne.w $95794 */
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) != 0) goto L095794;
    /* 0x095922 tst.w $80(a4) */
    /* 0x095926 beq.w $95794 */
    if ((uint16_t)rd16(m, r->a[4] + 0x80u) == 0) goto L095794;
    /* 0x09592A tst.w $7c(a4) */
    /* 0x09592E beq.b $95964 */
    if ((uint16_t)rd16(m, r->a[4] + 0x7Cu) == 0) goto L095964;
    /* 0x095930 move.w $7e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x7Eu));
    /* 0x095934 sub.w d0, $44(a4) */
    wr16(m, r->a[4] + 0x44u, rd16(m, r->a[4] + 0x44u) - r->d[0]);
    /* 0x095938 bpl.b $9593e */
    if ((int16_t)rd16(m, r->a[4] + 0x44u) >= 0) goto L09593E;
    /* 0x09593A clr.w $44(a4) */
    wr16(m, r->a[4] + 0x44u, 0u);
L09593E:
    /* 0x09593E jsr $95d4a(pc) */
    push_long(m, r, 0x095942u);
    if (Gl_095D4A(m, r) < 0) return -1;
    /* 0x095942 jsr $95a74(pc) */
    push_long(m, r, 0x095946u);
    if (Gl_095A74(m, r) < 0) return -1;
    /* 0x095946 subq.w #$1, $86(a4) */
    wr16(m, r->a[4] + 0x86u, rd16(m, r->a[4] + 0x86u) - 0x1u);
    /* 0x09594A lea.l $95b92(pc), a0 */
    r->a[0] = 0x95B92u;
    /* 0x09594E nop */
    /* 0x095950 jsr $2947a.l */
    push_long(m, r, 0x095956u);
    if (Gl_02947A(m, r) < 0) return -1;
    /* 0x095956 lea.l $95c00(pc), a0 */
    r->a[0] = 0x95C00u;
    /* 0x09595A nop */
    /* 0x09595C jsr $2947a.l */
    push_long(m, r, 0x095962u);
    if (Gl_02947A(m, r) < 0) return -1;
    /* 0x095962 rts */
    r->a[7] += 4u;
    return 0;
L095964:
    /* 0x095964 move.l $60(a4), $8(a4) */
    wr32(m, r->a[4] + 0x8u, rd32(m, r->a[4] + 0x60u));
    /* 0x09596A move.l $64(a4), $c(a4) */
    wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0x64u));
    /* 0x095970 bra.w $95798 */
    goto L095798;
L095974:
    /* 0x095974 move.w #$5a, -(a7) */
    push_word(m, r, 0x5Au);
    /* 0x095978 jsr $b562a.l */
    push_long(m, r, 0x09597Eu);
    if (play_sound(m, r) < 0) return -1;
    /* 0x09597E addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
    /* 0x095980 move.w #$1, $78(a4) */
    wr16(m, r->a[4] + 0x78u, 0x1u);
    /* 0x095986 clr.w $7a(a4) */
    wr16(m, r->a[4] + 0x7Au, 0u);
    /* 0x09598A clr.w $44(a4) */
    wr16(m, r->a[4] + 0x44u, 0u);
    /* 0x09598E move.l #$95996, $4(a4) */
    wr32(m, r->a[4] + 0x4u, 0x95996u);
L095996:
    /* 0x095996 tst.w -$5ce4(a5) */
    /* 0x09599A bne.w $95794 */
    if ((uint16_t)rd16(m, r->a[5] - 0x5CE4u) != 0) goto L095794;
    /* 0x09599E cmpi.w #$15, $7a(a4) */
    /* 0x0959A4 bge.w $95794 */
    if ((int16_t)rd16(m, r->a[4] + 0x7Au) >= (int16_t)0x15u) goto L095794;
    /* 0x0959A8 cmpi.w #$f, $7a(a4) */
    /* 0x0959AE bne.b $959bc */
    if ((uint16_t)rd16(m, r->a[4] + 0x7Au) != (uint16_t)0xFu) goto L0959BC;
    /* 0x0959B0 move.w #$5a, -(a7) */
    push_word(m, r, 0x5Au);
    /* 0x0959B4 jsr $b57d2.l */
    push_long(m, r, 0x0959BAu);
    if (Gl_0B57D2(m, r) < 0) return -1;
    /* 0x0959BA addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
L0959BC:
    /* 0x0959BC btst.b #$0, $7b(a4) */
    /* 0x0959C2 bne.b $959e4 */
    if ((uint32_t)(rd8(m, r->a[4] + 0x7Bu) & 0x1u) != 0) goto L0959E4;
    /* 0x0959C4 lea.l $c374a.l, a0 */
    r->a[0] = 0xC374Au;
    /* 0x0959CA move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);
    /* 0x0959CE move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x0959D2 move.w #$a, d3 */
    r->d[3] = set_word(r->d[3], 0xAu);
    /* 0x0959D6 moveq #$0, d4 */
    r->d[4] = 0x0u;
    /* 0x0959D8 move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x0959DC moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x0959DE jsr $2d284.l */
    push_long(m, r, 0x0959E4u);
    if (Gl_02D284(m, r) < 0) return -1;
L0959E4:
    /* 0x0959E4 addi.w #$c, $44(a4) */
    wr16(m, r->a[4] + 0x44u, rd16(m, r->a[4] + 0x44u) + 0xCu);
    /* 0x0959EA addq.w #$1, $7a(a4) */
    wr16(m, r->a[4] + 0x7Au, rd16(m, r->a[4] + 0x7Au) + 0x1u);
    /* 0x0959EE rts */
    r->a[7] += 4u;
    return 0;
}

/* The span begins in a table. Pointer 0x039208 selects 0x0956AE. */
int Gl_095686(const f3mem_t *m, f3regs_t *r)
{
    return launch_effect(m, r);
}

int Gl_0956AE(const f3mem_t *m, f3regs_t *r)
{
    return launch_effect(m, r);
}
