/* ROM 0x055DA0: boss phase dispatcher (homing/beam attack or final rush) and tick via 0x057180. */
#include "gl_auto.h"

/* ROM 0x03A8EA: pick nearest active player object into A1 (world-space coords). */
static int sub_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x0008u);                            /* 0x03A8EA movem.l $8(a4), d0-d1 */
    uint32_t d1 = rd32(m, a4 + 0x000Cu);
    r->d[0] = d0;
    r->d[1] = d1;

    uint8_t d4 = rd8(m, a5 - 0x34EEu);                              /* 0x03A8F0 move.b -$34ee(a5), d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;
    if (d4 == 0u || (d4 & 0x02u) == 0u) {                           /* 0x03A8F4..03A8FA */
        r->a[1] = a5 - 0x34ECu;                                     /* 0x03A92A lea.l -$34ec(a5), a1 */
        r->a[7] += 4u;                                              /* 0x03A92E rts */
        return 0;
    }
    if ((d4 & 0x01u) == 0u) {                                       /* 0x03A8FC..03A900 */
        /* 0x03A930 (no capture reaches it yet, not counted) */
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }
    push_long(m, r, d1);                                            /* 0x03A902 movem.l d0-d1, -(a7) */
    push_long(m, r, d0);
    r->d[2] = rd32(m, a5 - 0x34E4u);                                /* 0x03A906 movem.l -$34e4(a5), d2-d3 */
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);                                   /* 0x03A90C jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0) return -1;
    uint16_t dist0 = (uint16_t)r->d[1];                             /* 0x03A912 move.w d1, d4 */
    r->d[4] = set_word(r->d[4], dist0);

    r->d[0] = rd32(m, r->a[7]);                                     /* 0x03A914 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = rd32(m, a5 - 0x33E4u);                                /* 0x03A918 movem.l -$33e4(a5), d2-d3 */
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);                                   /* 0x03A91E jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] <= dist0) {                               /* 0x03A924 cmp.w d4, d1 ; bls.b $3a930 */
        /* 0x03A930 (no capture reaches it yet, not counted) */
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }
    r->d[1] = set_word(r->d[1], dist0);                             /* 0x03A928 move.w d4, d1 */
    r->a[1] = a5 - 0x34ECu;                                         /* 0x03A92A lea.l -$34ec(a5), a1 */
    r->a[7] += 4u;                                                  /* 0x03A92E rts */
    return 0;
}

/* ROM 0x057BBA: compute step ((word@A4+0x66 >> 9) & 6) + 6, double it into A4+0x148. */
static int sub_057BBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d0 = (int16_t)rd16(m, a4 + 0x0066u);                    /* 0x057BBA move.w $66(a4), d0 */
    d0 = (int16_t)((((d0 >> 8) >> 1) & 0x0006) + 6);                /* 0x057BBE..057BC6 */
    d0 = (int16_t)(d0 + d0);                                        /* 0x057BC8 add.w d0, d0 */
    wr16(m, a4 + 0x0148u, (uint16_t)d0);                            /* 0x057BCA move.w d0, $148(a4) */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    r->a[7] += 4u;                                                  /* 0x057BCE rts */
    return 0;
}

/* ROM 0x009E4E: sine table lookup (sign-extended word at 0x009EF6 + (D0.b & 0xFF)*2). */
static int sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w = (uint16_t)(r->d[0] & 0x00FFu);
    r->a[0] = 0x00009EF6u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009EF6u + (uint32_t)w * 2u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x009E5E: cosine table lookup (sign-extended word at 0x009F76 + (D0.b & 0xFF)*2). */
static int sub_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w = (uint16_t)(r->d[0] & 0x00FFu);
    r->a[0] = 0x00009F76u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009F76u + (uint32_t)w * 2u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03C830: allocate bullet slot via Gl_03C61C and compute angled velocity from D4/D5. */
static int sub_03C830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    push_long(m, r, 0x0003C834u);                                   /* 0x03C830 jsr $3c61c(pc) */
    if (Gl_03C61C(m, r) < 0) return -1;
    if (r->a[1] == 0u) {                                            /* Gl_03C61C empty branch returns to caller */
        /* 0x03C642 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    uint32_t a1 = r->a[1];
    uint16_t d4 = (uint16_t)((((uint16_t)r->d[4] & 3u) << 4) + rd16(m, a5 - 0x5CF0u)); /* 0x03C834..03C83A */
    uint16_t spd = rd16(m, 0x0003C59Cu + (uint32_t)(int16_t)d4 * 2u); /* 0x03C83E move.w $fd5c(a16, d4.w*2), d4 */
    r->d[4] = set_word(r->d[4], spd);

    if (rd8(m, a5 - 0x34EFu) == 0u) {                               /* 0x03C844 tst.b -$34ef(a5) ; beq.w $3c87a */
        /* 0x03C87A (no capture reaches it yet, not counted) */
        wr32(m, a1, 0xFFFFFFFFu);
        r->a[1] = 0u;
        r->a[7] += 4u;
        return 0;
    }

    uint8_t ang = (uint8_t)r->d[5];                                 /* 0x03C84C..03C84E */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | ang;
    push_long(m, r, 0x0003C856u);                                   /* 0x03C850 jsr $9e5e.l */
    if (sub_009E5E(m, r) < 0) return -1;
    int32_t vx = (int32_t)(int16_t)spd * (int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x03C856 muls.w d4, d0 */
    vx = (int32_t)(int16_t)(uint16_t)(((uint32_t)vx << 6) >> 16);   /* 0x03C858..03C85C asl.l #6 ; swap ; ext.l */
    wr32(m, a1 + 0x0014u, (uint32_t)vx);                            /* 0x03C85E move.l d0, $14(a1) */

    r->d[0] = ((uint32_t)vx & 0xFFFFFF00u) | ang;                   /* 0x03C862 move.b d1, d0 */
    push_long(m, r, 0x0003C86Au);                                   /* 0x03C864 jsr $9e4e.l */
    if (sub_009E4E(m, r) < 0) return -1;
    int32_t vy = (int32_t)(int16_t)spd * (int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x03C86A muls.w d4, d0 */
    vy = (int32_t)(int16_t)(uint16_t)(((uint32_t)vy << 6) >> 16);   /* 0x03C86C..03C870 asl.l #6 ; swap ; ext.l */
    wr32(m, a1 + 0x0018u, (uint32_t)vy);                            /* 0x03C872 move.l d0, $18(a1) */
    r->d[0] = (uint32_t)vy;
    r->a[7] += 4u;                                                  /* 0x03C878 rts */
    return 0;
}

/* ROM 0x025676: player-shot collision query wrapper (jsr 0x256AA + bra 0x25930). */
static int sub_025676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002567Au);                                   /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0) return -1;
    return Gl_025930(m, r);                                         /* 0x02567A bra.w $25930 */
}

/* ROM 0x058620: left-wing player-shot hit check across 3 hitboxes. */
static int sub_058620(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a2;
    if (rd8(m, a4 + 0x00C5u) == 0u) {                               /* 0x058620..058624 */
        a2 = 0x000585C0u;
        wr16(m, a4 + 0x02DCu, 0x023Fu);
        wr8(m, a4 + 0x02DEu, 1u);
    } else {
        a2 = 0x000585F0u;
        wr16(m, a4 + 0x02DCu, 0u);
        wr8(m, a4 + 0x02DEu, 2u);
    }
    uint16_t d7 = 2u;                                               /* 0x05862A / 0x058640 moveq #$2, d7 */
    uint32_t d6 = 0u;                                               /* 0x05862C / 0x058642 moveq #$0, d6 */
    for (;;) {
        r->d[2] = rd32(m, a2) + rd32(m, a4 + 0x0008u);             /* 0x05864E..058652 */
        r->d[3] = rd32(m, a2 + 4u) + rd32(m, a4 + 0x0008u);        /* 0x058656 */
        r->d[4] = rd32(m, a2 + 8u) + rd32(m, a4 + 0x000Cu);        /* 0x05865A */
        r->d[5] = rd32(m, a2 + 12u) + rd32(m, a4 + 0x000Cu);       /* 0x05865E */
        a2 += 16u;
        r->a[2] = a2;
        r->d[6] = d6;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        push_long(m, r, 0x00058668u);                               /* 0x058662 jsr $25676.l */
        if (sub_025676(m, r) < 0) return -1;
        uint16_t d1 = (uint16_t)r->d[1];
        uint16_t d0 = d1 & 0x3FFFu;                                 /* 0x058668..05866E */
        d1 &= 0xC000u;                                              /* 0x05866A */
        d6 += (uint32_t)d0;                                         /* 0x058672 add.l d0, d6 */
        d6 = (d6 & 0xFFFF0000u) | (d6 & 0x3FFFu);                   /* 0x058674 andi.w #$3fff, d6 */
        d6 = ((d6 << 16) | (d6 >> 16));                             /* 0x058678 swap d6 */
        d6 = (d6 & 0xFFFF0000u) | ((uint16_t)d6 | d1);              /* 0x05867A or.w d1, d6 */
        d6 = ((d6 << 16) | (d6 >> 16));                             /* 0x05867C swap d6 */
        if (d7 == 0u) { d7 = 0xFFFFu; break; }                      /* 0x05867E dbra d7, $5864e */
        d7--;
    }
    r->d[6] = d6;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    uint16_t hit = (uint16_t)d6;                                    /* 0x058682 move.w d6, d0 */
    r->d[0] = set_word(r->d[0], hit);
    if (hit != 0u) {                                                /* 0x058684 beq.w $58716 */
        /* 0x058688 (no capture reaches it yet, not counted) */
        int16_t hp = (int16_t)(rd16(m, a4 + 0x007Au) - hit);
        wr16(m, a4 + 0x007Au, (uint16_t)hp);
        if (hp < 0) {
            wr8(m, a4 + 0x00C5u, 2u);
            if (rd8(m, a4 + 0x0122u) == 0u) {
                wr16(m, a4 + 0x02B4u, 0u);
                wr8(m, a4 + 0x02B6u, 0u);
                wr32(m, a4 + 0x0004u, 0x00056E6Au);
            }
        } else if ((uint16_t)(hp - rd16(m, a4 + 0x02DCu)) <= 0u) {
            return -1;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)(d6 >> 16));
        r->d[0] = (hp < 0) ? 0x5000u : 0x2000u;
        push_long(m, r, 0x000586FAu);
        if (Gl_001F24(m, r) < 0) return -1;
        wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 5u));
        return -1;
    }
    r->a[7] += 4u;                                                  /* 0x058716 rts */
    return 0;
}

/* ROM 0x058778: right-wing player-shot hit check across 3 hitboxes. */
static int sub_058778(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a2;
    if (rd8(m, a4 + 0x00C4u) == 0u) {                               /* 0x058778..05877C */
        a2 = 0x00058718u;
        wr16(m, a4 + 0x02DCu, 0x023Fu);
        wr8(m, a4 + 0x02DEu, 1u);
    } else {
        a2 = 0x00058748u;
        wr8(m, a4 + 0x02DEu, 2u);
        wr16(m, a4 + 0x02DCu, 0u);
    }
    uint16_t d7 = 2u;
    uint32_t d6 = 0u;
    for (;;) {
        r->d[2] = rd32(m, a2) + rd32(m, a4 + 0x0008u);
        r->d[3] = rd32(m, a2 + 4u) + rd32(m, a4 + 0x0008u);
        r->d[4] = rd32(m, a2 + 8u) + rd32(m, a4 + 0x000Cu);
        r->d[5] = rd32(m, a2 + 12u) + rd32(m, a4 + 0x000Cu);
        a2 += 16u;
        r->a[2] = a2;
        r->d[6] = d6;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        push_long(m, r, 0x000587C0u);                               /* 0x0587BA jsr $25676.l */
        if (sub_025676(m, r) < 0) return -1;
        uint16_t d1 = (uint16_t)r->d[1];
        uint16_t d0 = d1 & 0x3FFFu;
        d1 &= 0xC000u;
        d6 += (uint32_t)d0;
        d6 = (d6 & 0xFFFF0000u) | (d6 & 0x3FFFu);
        d6 = ((d6 << 16) | (d6 >> 16));
        d6 = (d6 & 0xFFFF0000u) | ((uint16_t)d6 | d1);
        d6 = ((d6 << 16) | (d6 >> 16));
        if (d7 == 0u) { d7 = 0xFFFFu; break; }
        d7--;
    }
    r->d[6] = d6;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    uint16_t hit = (uint16_t)d6;
    r->d[0] = set_word(r->d[0], hit);
    if (hit != 0u) {
        /* 0x0587E0 (no capture reaches it yet, not counted) */
        int16_t hp = (int16_t)(rd16(m, a4 + 0x0078u) - hit);
        wr16(m, a4 + 0x0078u, (uint16_t)hp);
        if (hp < 0) {
            wr8(m, a4 + 0x00C4u, 2u);
            if (rd8(m, a4 + 0x0122u) == 0u) {
                wr16(m, a4 + 0x02B4u, 0u);
                wr8(m, a4 + 0x02B6u, 0u);
                wr32(m, a4 + 0x0004u, 0x00056E6Au);
            }
        } else if ((uint16_t)(hp - rd16(m, a4 + 0x02DCu)) <= 0u) {
            return -1;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)(d6 >> 16));
        r->d[0] = (hp < 0) ? 0x5000u : 0x2000u;
        push_long(m, r, 0x00058852u);
        if (Gl_001F24(m, r) < 0) return -1;
        wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 5u));
        return -1;
    }
    r->a[7] += 4u;                                                  /* 0x05886E rts */
    return 0;
}

/* ROM 0x057AAA: draw boss sprite part D6 at offset from tables 0x57AF6/0x57B16/0x57B36. */
static int sub_057AAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d4 = (uint16_t)(0x0100u - rd16(m, a4 + 0x0044u));      /* 0x057AAA..057AAE */
    uint16_t d6 = (uint16_t)(r->d[6] & 0x000Fu);                    /* 0x057AB2 andi.w #$f, d6 */
    r->d[6] = set_word(r->d[6], d6);

    int16_t tx = (int16_t)rd16(m, 0x00057AF6u + (uint32_t)d6 * 2u); /* 0x057AB6 */
    int16_t ty = (int16_t)rd16(m, 0x00057B16u + (uint32_t)d6 * 2u); /* 0x057ABC */
    int16_t px = (int16_t)(((int32_t)(int16_t)d4 * (int32_t)tx) >> 8) + (int16_t)rd16(m, a4 + 0x0024u); /* 0x057AC2..057AC6 */
    int16_t py = (int16_t)(((int32_t)(int16_t)d4 * (int32_t)ty) >> 8) + (int16_t)rd16(m, a4 + 0x0026u); /* 0x057ACA..057ACE */
    int32_t pz = (int32_t)(int16_t)rd16(m, 0x00057B36u + (uint32_t)d6 * 2u); /* 0x057AD2..057AD8 */
    r->d[0] = set_word(r->d[0], (uint16_t)px);
    r->d[1] = set_word(r->d[1], (uint16_t)py);
    r->d[2] = rd32(m, a4 + 0x0010u) + (uint32_t)pz;                 /* 0x057ADA add.l $10(a4), d2 */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x0044u));             /* 0x057ADE move.w $44(a4), d4 */

    if ((uint8_t)r->d[7] == 0u) {                                   /* 0x057AE2 tst.b d7 ; bne.b $57aee */
        push_long(m, r, 0x00057AECu);                               /* 0x057AE6 jsr $29a0e.l */
        if (Gl_029A0E(m, r) < 0) return -1;
        r->a[7] += 4u;                                              /* 0x057AEC rts */
        return 0;
    } else {
        push_long(m, r, 0x00057AF4u);                               /* 0x057AEE jsr $29a60.l */
        if (Gl_029A60(m, r) < 0) return -1;
        r->a[7] += 4u;                                              /* 0x057AF4 rts */
        return 0;
    }
}

/* Shared boss velocity/tick tail at 0x057180..0x057AA8. */
static int sub_057180(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    int32_t vx = (int32_t)(rd32(m, a4 + 0x0130u) - rd32(m, a4 + 0x0018u)) >> 6; /* 0x057180..057188 */
    uint32_t nvx = rd32(m, a4 + 0x0018u) + (uint32_t)vx;            /* 0x05718A add.l d0, $18(a4) */
    wr32(m, a4 + 0x0018u, nvx);
    int32_t vy = (int32_t)(rd32(m, a4 + 0x0134u) - rd32(m, a4 + 0x001Cu)) >> 6; /* 0x05718E..057196 */
    uint32_t nvy = rd32(m, a4 + 0x001Cu) + (uint32_t)vy;            /* 0x057198 add.l d1, $1c(a4) */
    wr32(m, a4 + 0x001Cu, nvy);
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + nvx);             /* 0x05719C..0571A0 */
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + nvy);             /* 0x0571A4..0571A8 */
    r->d[0] = nvx;
    r->d[1] = nvy;

    if ((int16_t)rd16(m, a4 + 0x02F0u) >= 0) {                      /* 0x0571AC tst.w $2f0(a4) ; bmi.b $571b6 */
        wr16(m, a4 + 0x02F0u, (uint16_t)(rd16(m, a4 + 0x02F0u) - 1u)); /* 0x0571B2 subq.w #$1, $2f0(a4) */
    }
    if (rd8(m, a4 + 0x0122u) == 0u && rd8(m, a4 + 0x0062u) == 0u
        && rd8(m, a5 - 0x34EFu) != 0u && (int16_t)rd16(m, a4 + 0x02F0u) < 0) {
        /* 0x0571CE (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x05720C */
    uint8_t b274 = (uint8_t)(rd8(m, a4 + 0x0274u) + 1u);
    wr8(m, a4 + 0x0274u, b274);
    uint16_t d0 = ((b274 & 1u) != 0u) ? 0x00A2u : 0x009Eu;
    wr16(m, a4 + 0x0276u, d0);
    r->d[0] = set_word(r->d[0], d0);

    if (rd8(m, a4 + 0x010Cu) != 0u) {
        r->a[0] = 0x00055684u;
        uint16_t diff = (uint16_t)(0x1A3Fu - rd16(m, a4 + 0x0036u));
        uint32_t d2 = diff;
        if (diff != 0u) {
            if ((int16_t)diff < 0x00E0) {
                /* 0x057240 (no capture reaches it yet, not counted) */
                d2 = 0u;
            } else {
                uint16_t q = (uint16_t)(d2 / 0x00E0u);
                int16_t sq = (int16_t)q >> 1;
                d2 = (uint32_t)(sq & 0x001F);
                if ((int16_t)d2 >= 0x13) d2 = 0x13u;
                d2 = (uint32_t)(uint16_t)((uint16_t)d2 << 4);
            }
            uint32_t a0 = 0x00055684u + d2;
            wr32(m, a4 + 0x0294u, a0);
            r->a[0] = a0;
            r->d[2] = d2;
            r->d[1] = 5u;
            r->d[0] = set_word(r->d[0], 0x6784u);
            push_long(m, r, 0x0005726Cu);
            if (Gl_002C50(m, r) < 0) return -1;

            a0 = 0x000557C4u + d2;
            wr32(m, a4 + 0x0298u, a0);
            r->a[0] = a0;
            r->d[1] = 5u;
            r->d[0] = set_word(r->d[0], 0x6884u);
            push_long(m, r, 0x00057282u);
            if (Gl_002C50(m, r) < 0) return -1;
        }
    }

    /* 0x057282 */
    int16_t z10 = (int16_t)(((int32_t)rd32(m, a4 + 0x0010u) >> 8) + 0x0100);
    int32_t d1s = 0x00012000 / z10;
    int16_t d4 = (int16_t)(0x0100 - (int16_t)d1s);
    if (d4 < 0) d4 = 0;
    wr16(m, a4 + 0x0044u, (uint16_t)d4);
    r->d[4] = set_word(r->d[4], (uint16_t)d4);

    int32_t px = (int32_t)(rd32(m, a4 + 0x0008u) - rd32(m, a5 - 0x2968u));
    int32_t py = (int32_t)rd32(m, a4 + 0x000Cu);
    int16_t z2 = (int16_t)(((int32_t)rd32(m, a4 + 0x0010u) >> 8) + 0x0100);
    int16_t sx = (int16_t)(px / z2);
    int16_t sy = (int16_t)(py / z2);
    wr16(m, a4 + 0x0024u, (uint16_t)sx);
    wr16(m, a4 + 0x0026u, (uint16_t)sy);

    r->d[0] = ((uint32_t)(uint16_t)(px % z2) << 16) | (uint16_t)sx;
    r->d[1] = ((uint32_t)(uint16_t)(py % z2) << 16) | (uint16_t)sy;
    r->d[2] = rd32(m, a4 + 0x0010u);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
    r->d[5] = 0u;
    r->a[0] = 0x000C1CCEu;
    push_long(m, r, 0x000572E0u);                                   /* 0x0572DA jsr $29a60.l */
    if (Gl_029A60(m, r) < 0) return -1;

    if (rd8(m, a4 + 0x0062u) != 0u) {
        /* 0x0572E8 (no capture reaches it yet, not counted) */
        return -1;
    }

    if (rd8(m, a4 + 0x00C7u) == 0u) {                               /* 0x05736C */
        if (rd8(m, a4 + 0x0062u) == 0u && rd8(m, a4 + 0x0118u) == 0u) {
            r->a[0] = a4 + 0x00B4u;
            push_long(m, r, 0x0005738Au);
            if (Gl_0307F8(m, r) < 0) return -1;
            uint16_t hit = (uint16_t)r->d[1] & 0x3FFFu;
            r->d[0] = set_word(r->d[0], hit);
            if (hit != 0u) {
                /* 0x057392 (no capture reaches it yet, not counted) */
                int16_t hp = (int16_t)(rd16(m, a4 + 0x009Au) - hit);
                wr16(m, a4 + 0x009Au, (uint16_t)hp);
                if (hp < 0) return -1;
                if ((int16_t)rd16(m, a4 + 0x0092u) < 0) wr16(m, a4 + 0x0092u, 1u);
            }
        }
        r->d[5] = 0u;
        uint16_t d3_7 = rd16(m, a4 + 0x0046u);
        if (rd16(m, a5 - 0x5CE4u) == 0u) {
            int16_t w92 = (int16_t)rd16(m, a4 + 0x0092u);
            if (w92 >= 0) {
                w92--;
                wr16(m, a4 + 0x0092u, (uint16_t)w92);
                if (w92 >= 0) d3_7 = 2u;
            }
        }
        r->d[3] = set_word(r->d[3], d3_7);
        if (rd32(m, a4 + 0x0010u) == 0u) {
            /* 0x0573E0 (no capture reaches it yet, not counted) */
            r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0024u) - 0x0018u));
            r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x0026u) - 8u));
            r->d[2] = rd32(m, a4 + 0x0010u) - 0x0200u;
            r->d[4] = set_word(r->d[4], 0u);
            r->a[0] = 0x000C22E6u;
            push_long(m, r, 0x00057406u);
            if (Gl_029A0E(m, r) < 0) return -1;
        } else {
            r->d[6] = 5u;
            r->d[7] = 0u;
            r->a[0] = 0x000C22E6u;
            push_long(m, r, 0x00057416u);
            if (sub_057AAA(m, r) < 0) return -1;
        }
        if (rd8(m, a4 + 0x0118u) == 0u && rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x0062u) == 0u) {
            r->d[2] = ((uint32_t)rd16(m, a4 + 0x009Au) << 16) | 4u;
            r->d[3] = 4u;
            r->d[5] = rd32(m, a4 + 0x0008u) - 0x1B00u;
            r->d[6] = rd32(m, a4 + 0x000Cu) - 0x0900u;
            r->d[7] = rd32(m, a4 + 0x0010u) - 0x0200u;
            r->a[0] = a4 + 0x00B4u;
            push_long(m, r, 0x0005745Eu);
            if (Gl_030446(m, r) < 0) return -1;
        }
    }

    if (rd8(m, a4 + 0x00C6u) == 0u) {                               /* 0x05745E */
        if (rd8(m, a4 + 0x0062u) == 0u && rd8(m, a4 + 0x0118u) == 0u) {
            r->a[0] = a4 + 0x00B8u;
            push_long(m, r, 0x0005747Cu);
            if (Gl_0307F8(m, r) < 0) return -1;
            uint16_t hit = (uint16_t)r->d[1] & 0x3FFFu;
            r->d[0] = set_word(r->d[0], hit);
            if (hit != 0u) {
                /* 0x057484 (no capture reaches it yet, not counted) */
                int16_t hp98 = (int16_t)(rd16(m, a4 + 0x0098u) - hit);
                wr16(m, a4 + 0x0098u, (uint16_t)hp98);
                if (hp98 < 0) return -1;
                if ((int16_t)rd16(m, a4 + 0x0090u) < 0) wr16(m, a4 + 0x0090u, 1u);
            }
        }
        r->d[5] = 0u;
        uint16_t d3_6 = rd16(m, a4 + 0x0046u);
        if (rd16(m, a5 - 0x5CE4u) == 0u) {
            int16_t w90 = (int16_t)rd16(m, a4 + 0x0090u);
            if (w90 >= 0) {
                w90--;
                wr16(m, a4 + 0x0090u, (uint16_t)w90);
                if (w90 >= 0) d3_6 = 2u;
            }
        }
        r->d[3] = set_word(r->d[3], d3_6);
        if (rd32(m, a4 + 0x0010u) == 0u) {
            /* 0x0574D2 (no capture reaches it yet, not counted) */
            r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0024u) + 0x0018u));
            r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x0026u) - 8u));
            r->d[2] = rd32(m, a4 + 0x0010u) - 0x0200u;
            r->d[4] = set_word(r->d[4], 0u);
            r->a[0] = 0x000C22ECu;
            push_long(m, r, 0x000574F8u);
            if (Gl_029A0E(m, r) < 0) return -1;
        } else {
            r->d[6] = 6u;
            r->d[7] = 0u;
            r->a[0] = 0x000C22ECu;
            push_long(m, r, 0x00057508u);
            if (sub_057AAA(m, r) < 0) return -1;
        }
        if (rd8(m, a4 + 0x0118u) == 0u && rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x0062u) == 0u) {
            r->d[2] = ((uint32_t)rd16(m, a4 + 0x0098u) << 16) | 4u;
            r->d[3] = 4u;
            r->d[5] = rd32(m, a4 + 0x0008u) + 0x1B00u;
            r->d[6] = rd32(m, a4 + 0x000Cu) - 0x0900u;
            r->d[7] = rd32(m, a4 + 0x0010u) - 0x0200u;
            r->a[0] = a4 + 0x00B8u;
            push_long(m, r, 0x0005754Eu);
            if (Gl_030446(m, r) < 0) return -1;
        }
    }

    if (rd8(m, a4 + 0x0062u) != 0u) {
        /* 0x057556 (no capture reaches it yet, not counted) */
        return -1;
    }

    if (rd8(m, a4 + 0x00C5u) != 2u) {                               /* 0x05767C */
        uint16_t d3_5 = rd16(m, a4 + 0x0046u);
        if (rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x0062u) == 0u) {
            if (rd8(m, a4 + 0x0118u) == 0u && rd32(m, a4 + 0x0010u) <= 0x2000u) {
                push_long(m, r, 0x000576AAu);                       /* 0x0576A6 jsr $58620(pc) */
                if (sub_058620(m, r) < 0) return -1;
            }
            d3_5 = rd16(m, a4 + 0x0046u);
            int16_t w82 = (int16_t)rd16(m, a4 + 0x0082u);
            if (w82 >= 0) {
                w82--;
                wr16(m, a4 + 0x0082u, (uint16_t)w82);
                if (w82 >= 0) d3_5 = 2u;
            }
        }
        r->d[3] = set_word(r->d[3], d3_5);
        r->d[5] = (uint32_t)rd8(m, a4 + 0x00C5u);
        r->d[6] = 8u;
        r->d[7] = 1u;
        r->a[0] = 0x000C22F2u;
        push_long(m, r, 0x000576D2u);
        if (Gl_057B56(m, r) < 0) return -1;
    }

    if (rd8(m, a4 + 0x00C4u) != 2u) {                               /* 0x0576D2 */
        uint16_t d3_4 = rd16(m, a4 + 0x0046u);
        if (rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x0062u) == 0u) {
            if (rd8(m, a4 + 0x0118u) == 0u && rd32(m, a4 + 0x0010u) <= 0x2000u) {
                push_long(m, r, 0x00057700u);                       /* 0x0576FC jsr $58778(pc) */
                if (sub_058778(m, r) < 0) return -1;
            }
            d3_4 = rd16(m, a4 + 0x0046u);
            int16_t w80 = (int16_t)rd16(m, a4 + 0x0080u);
            if (w80 >= 0) {
                w80--;
                wr16(m, a4 + 0x0080u, (uint16_t)w80);
                if (w80 >= 0) d3_4 = 2u;
            }
        }
        r->d[3] = set_word(r->d[3], d3_4);
        r->d[5] = (uint32_t)rd8(m, a4 + 0x00C4u);
        r->d[6] = 9u;
        r->d[7] = 1u;
        r->a[0] = 0x000C22FEu;
        push_long(m, r, 0x00057728u);
        if (Gl_057B56(m, r) < 0) return -1;
    }

    /* 0x057728 */
    uint16_t d3 = rd16(m, a4 + 0x02BAu);
    r->d[3] = set_word(r->d[3], d3);
    if (rd8(m, a4 + 0x0118u) == 0u) {
        r->a[0] = a4 + 0x00C0u;
        push_long(m, r, 0x0005773Cu);
        if (Gl_0307F8(m, r) < 0) return -1;
        uint16_t hit = (uint16_t)r->d[1] & 0x3FFFu;
        r->d[0] = set_word(r->d[0], hit);
        if (hit != 0u) {
            /* 0x057744 (no capture reaches it yet, not counted) */
            if ((int16_t)rd16(m, a4 + 0x0066u) > 0 && rd8(m, a4 + 0x0122u) == 0u) {
                wr16(m, a4 + 0x0066u, (uint16_t)(rd16(m, a4 + 0x0066u) - hit));
            }
            if ((int16_t)rd16(m, a4 + 0x0064u) < 0) {
                wr16(m, a4 + 0x0064u, 1u);
            }
        }
        d3 = rd16(m, a4 + 0x02BAu);
        int16_t w64 = (int16_t)rd16(m, a4 + 0x0064u);
        if (w64 >= 0) {
            w64--;
            wr16(m, a4 + 0x0064u, (uint16_t)w64);
            if (w64 >= 0) d3 = 2u;
        }
        r->d[3] = set_word(r->d[3], d3);
    }

    /* 0x057772 */
    int16_t d5 = (int16_t)(((int16_t)rd16(m, a4 + 0x00B2u) >> 7) + 2) & 3;
    r->d[5] = set_word(r->d[5], (uint16_t)d5);
    r->d[7] = 1u;
    r->d[6] = 0x0Au;
    r->a[0] = 0x000C230Au;
    push_long(m, r, 0x0005778Cu);
    if (sub_057AAA(m, r) < 0) return -1;

    if (rd8(m, a4 + 0x0118u) == 0u && rd16(m, a5 - 0x5CE4u) == 0u && rd8(m, a4 + 0x00AEu) == 0u) {
        r->d[5] = rd32(m, a4 + 0x0008u);
        r->d[6] = rd32(m, a4 + 0x000Cu) + 0x1B00u;
        uint32_t d7 = rd32(m, a4 + 0x0010u);
        r->d[7] = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 - 0x0100u);
        r->d[2] = ((uint32_t)rd16(m, a4 + 0x0066u) << 16) | 4u;
        r->d[3] = set_word(r->d[3], 4u);
        r->a[0] = a4 + 0x00C0u;
        push_long(m, r, 0x000577CCu);
        if (Gl_030446(m, r) < 0) return -1;
    }

    if (rd8(m, a4 + 0x006Au) == 0u) {                               /* 0x0577CC */
        int32_t bx = (int32_t)(rd32(m, a4 + 0x0008u) - rd32(m, a5 - 0x2968u));
        int32_t by = (int32_t)(rd32(m, a4 + 0x000Cu) + 0x1000u);
        int16_t bz1 = (int16_t)(((int32_t)(rd32(m, a4 + 0x0010u) + 0x1400u) >> 8) + 0x0100);
        wr16(m, a4 + 0x013Cu, (uint16_t)(int16_t)(bx / bz1));
        wr16(m, a4 + 0x013Eu, (uint16_t)(int16_t)(by / bz1));

        int16_t bz2 = (int16_t)(((int32_t)(rd32(m, a4 + 0x0010u) + 0x1F00u) >> 8) + 0x0100);
        wr16(m, a4 + 0x0140u, (uint16_t)(int16_t)(bx / bz2));
        wr16(m, a4 + 0x0142u, (uint16_t)(int16_t)(by / bz2));

        int16_t d6 = (int16_t)(((int32_t)(int16_t)(0x0100u - rd16(m, a4 + 0x0044u)) * 0x0030) >> 8);
        wr8(m, a4 + 0x0119u, ((rd16(m, a4 + 0x00B0u) & 0x07F8u) == 0u) ? 0xFFu : 0x00u);

        uint16_t step = (rd8(m, a4 + 0x0118u) == 0u) ? rd16(m, a4 + 0x0120u) : 0u;
        wr16(m, a4 + 0x00B0u, (uint16_t)((rd16(m, a4 + 0x00B0u) + step) & 0x07FFu));
        wr16(m, a4 + 0x00B2u, (uint16_t)((rd16(m, a4 + 0x00B2u) - (step << 1)) & 0x07FFu));

        uint16_t d7 = 0u;
        uint32_t a3 = a4 + 0x0160u;
        while ((int16_t)d7 < 0x0400) {
            uint16_t b0 = rd16(m, a4 + 0x00B0u);
            int16_t s5 = (int16_t)((((int16_t)b0 >> 4) & 0x7F) >> 4) + (int16_t)(((int16_t)d7 >> 4) & 0x38);
            wr16(m, a3, (uint16_t)s5);

            r->d[0] = set_word(r->d[0], (uint16_t)((((int16_t)b0 >> 4) + (int16_t)d7) & 0x03FF));
            push_long(m, r, 0x000578A0u);
            if (Gl_00A3F6(m, r) < 0) return -1;
            int16_t ry0 = (int16_t)((((int32_t)(int16_t)(uint16_t)((int32_t)r->d[0] >> 6) * (int32_t)d6) >> 8) + (int16_t)rd16(m, a4 + 0x013Eu));

            r->d[0] = set_word(r->d[0], (uint16_t)((((int16_t)b0 >> 4) + (int16_t)d7) & 0x03FF));
            push_long(m, r, 0x000578BEu);
            if (Gl_00A454(m, r) < 0) return -1;
            int16_t rx0 = (int16_t)((((int32_t)(int16_t)(uint16_t)((int32_t)r->d[0] >> 6) * (int32_t)d6) >> 8) + (int16_t)rd16(m, a4 + 0x013Cu));

            r->d[0] = set_word(r->d[0], (uint16_t)rx0);
            r->d[1] = set_word(r->d[1], (uint16_t)ry0);
            r->d[2] = rd32(m, a4 + 0x0010u) + 0x1400u;
            r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
            r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x0044u));
            r->d[5] = set_word(r->d[5], (uint16_t)s5);
            r->a[0] = 0x000C1CE6u;
            push_long(m, r, a3);
            push_long(m, r, (r->d[7] & 0xFFFF0000u) | d7);
            push_long(m, r, (r->d[6] & 0xFFFF0000u) | (uint16_t)d6);
            push_long(m, r, 0x000578E6u);
            if (Gl_029A60(m, r) < 0) return -1;
            d6 = (int16_t)rd32(m, r->a[7]);
            d7 = (uint16_t)rd32(m, r->a[7] + 4u);
            a3 = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            if (rd8(m, a4 + 0x0062u) != 0u) {
                /* 0x0578F2 (no capture reaches it yet, not counted) */
                return -1;
            }

            uint16_t b2 = rd16(m, a4 + 0x00B2u);
            int16_t s5b = (int16_t)((((int16_t)b2 >> 4) & 0x7F) >> 4) + (int16_t)(((int16_t)d7 >> 4) & 0x38);
            wr16(m, a3 + 0x0080u, (uint16_t)s5b);

            r->d[0] = set_word(r->d[0], (uint16_t)((((int16_t)b2 >> 4) + (int16_t)d7) & 0x03FF));
            push_long(m, r, 0x00057998u);
            if (Gl_00A3F6(m, r) < 0) return -1;
            int16_t ry1 = (int16_t)((((int32_t)(int16_t)(uint16_t)((int32_t)r->d[0] >> 6) * (int32_t)d6) >> 8) + (int16_t)rd16(m, a4 + 0x0142u));

            r->d[0] = set_word(r->d[0], (uint16_t)((((int16_t)b2 >> 4) + (int16_t)d7) & 0x03FF));
            push_long(m, r, 0x000579B6u);
            if (Gl_00A454(m, r) < 0) return -1;
            int16_t rx1 = (int16_t)((((int32_t)(int16_t)(uint16_t)((int32_t)r->d[0] >> 6) * (int32_t)d6) >> 8) + (int16_t)rd16(m, a4 + 0x0140u));

            r->d[0] = set_word(r->d[0], (uint16_t)rx1);
            r->d[1] = set_word(r->d[1], (uint16_t)ry1);
            r->d[2] = rd32(m, a4 + 0x0010u) + 0x1F00u;
            r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
            r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x0044u));
            r->d[5] = set_word(r->d[5], (uint16_t)s5b);
            r->a[0] = 0x000C1E66u;
            push_long(m, r, a3);
            push_long(m, r, (r->d[7] & 0xFFFF0000u) | d7);
            push_long(m, r, (r->d[6] & 0xFFFF0000u) | (uint16_t)d6);
            push_long(m, r, 0x000579DEu);
            if (Gl_029A60(m, r) < 0) return -1;
            d6 = (int16_t)rd32(m, r->a[7]);
            d7 = (uint16_t)rd32(m, r->a[7] + 4u);
            a3 = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            if (rd8(m, a4 + 0x0062u) != 0u) {
                /* 0x0579EA (no capture reaches it yet, not counted) */
                return -1;
            }

            d7 += 0x0080u;
            a3 += 0x0010u;
        }
        r->d[6] = set_word(r->d[6], (uint16_t)d6);
        r->d[7] = set_word(r->d[7], d7);
        r->a[3] = a3;
    }

    /* 0x057A78 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u);
    r->d[5] = 0u;
    r->d[7] = 1u;
    r->d[6] = 0x0Bu;
    r->a[0] = 0x000C1CD4u;
    push_long(m, r, 0x00057A90u);
    if (Gl_057B56(m, r) < 0) return -1;

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u);
    r->d[5] = 0u;
    r->d[7] = 1u;
    r->d[6] = 0x0Bu;
    r->a[0] = 0x000C1CDAu;
    push_long(m, r, 0x00057AA8u);
    if (Gl_057B56(m, r) < 0) return -1;

    r->a[7] += 4u;                                                  /* 0x057AA8 rts */
    return 0;
}

/* ROM 0x057092: select player target pointer into A4+0x110 (delegates 1/2 to Gl_057092, handles 0/3). */
static int sub_057092(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t b = rd8(m, a5 - 0x34EFu);                               /* 0x057092 move.b -$34ef(a5), d0 */
    uint16_t idx = (uint16_t)(b & 3u);                              /* 0x057096 andi.w #$3, d0 */
    if (idx == 1u || idx == 2u) {
        return Gl_057092(m, r);
    }
    /* 0x05710C (table index 0 or 3) */
    uint16_t off = rd16(m, 0x000570A4u + (uint32_t)idx * 2u);
    r->d[0] = set_word(r->d[0], off);
    push_long(m, r, 0x00057112u);                                   /* 0x05710C jsr $3a8ea.l */
    if (sub_03A8EA(m, r) < 0) return -1;
    wr32(m, a4 + 0x0110u, r->a[1]);                                 /* 0x057112 move.l a1, $110(a4) */
    r->a[7] += 4u;                                                  /* 0x057116 rts */
    return 0;
}

/* ROM 0x058A5A: left-wing turret aim/state tick (handles $EC==0 states 0 and 1, delegates $EC!=0 to Gl_058A5A). */
static int sub_058A5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if (rd8(m, a4 + 0x00ECu) != 0u) {
        /* 0x058C8E (no capture reaches it yet, not counted) */
        return Gl_058A5A(m, r);
    }

    if (rd8(m, a4 + 0x02D2u) == 0u) {                               /* 0x058A5A tst.b $2d2(a4) ; bne.b $58a64 */
        wr8(m, a4 + 0x02D2u, 0xFFu);                                /* 0x058A60 st.b $2d2(a4) */
    }
    if (rd8(m, a4 + 0x0101u) != 0u) {                               /* 0x058A6C tst.b $101(a4) ; beq.w $58ae4 */
        /* 0x058A74 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x058AE4 */
    uint8_t c5 = rd8(m, a4 + 0x00C5u);
    uint16_t idx = (uint16_t)(c5 & 3u);
    uint16_t off = rd16(m, 0x00058AF6u + (uint32_t)idx * 2u);
    r->d[0] = set_word(r->d[0], off);

    if (idx == 0u) {                                                /* 0x058AFE */
        if (rd8(m, a4 + 0x0100u) == 0u) {                           /* 0x058AFE tst.b $100(a4) ; bne.b $58b20 */
            /* 0x058B04 (no capture reaches it yet, not counted) */
            uint16_t sub = (uint16_t)(((int16_t)rd16(m, a5 - 0x5CF0u) >> 2) & 3);
            wr16(m, a4 + 0x0102u, (uint16_t)(0x0040u - sub));
            wr8(m, a4 + 0x0100u, 0xFFu);
            wr8(m, a4 + 0x0101u, 0x00u);
        }
        uint16_t orig = rd16(m, a4 + 0x0102u);                      /* 0x058B20 subq.w #$1, $102(a4) */
        uint16_t next = (uint16_t)(orig - 1u);
        wr16(m, a4 + 0x0102u, next);
        if (orig <= 1u) {                                           /* 0x058B24 bhi.w $58b30 */
            /* 0x058B28 (no capture reaches it yet, not counted) */
            wr8(m, a4 + 0x0100u, 0x00u);
            wr8(m, a4 + 0x0101u, 0xFFu);
        }
        if ((int16_t)next >= 0x20) {                                /* 0x058B30 cmpi.w #$20, $102(a4) ; bpl.b $58b8c */
            r->a[7] += 4u;                                          /* 0x058B8C rts */
            return 0;
        }
        r->d[7] = set_word(r->d[7], next);                          /* 0x058B38 move.w $102(a4), d7 */
        r->d[6] = set_word(r->d[6], next);                          /* 0x058B3C move.w d7, d6 */
        uint16_t d7m = next & 0x001Fu;                              /* 0x058B3E andi.w #$1f, d7 */
        r->d[7] = set_word(r->d[7], d7m);
        r->d[0] = set_word(r->d[0], d7m & 3u);                      /* 0x058B42..058B44 */
        if ((d7m & 3u) != 0u) {                                     /* 0x058B48 bne.b $58b8c */
            r->a[7] += 4u;                                          /* 0x058B8C rts */
            return 0;
        }
        return -1;                                                  /* 0x058B4A..058B86 (3c830 not needed) */
    } else if (idx == 1u) {                                         /* 0x058BFE */
        if (rd8(m, a4 + 0x0100u) == 0u) {
            /* 0x058C04 (no capture reaches it yet, not counted) */
            wr16(m, a4 + 0x0102u, 0x0050u);
            wr8(m, a4 + 0x0100u, 0xFFu);
            wr8(m, a4 + 0x0101u, 0x00u);
        }
        uint16_t orig = rd16(m, a4 + 0x0102u);                      /* 0x058C12 subq.w #$1, $102(a4) */
        uint16_t next = (uint16_t)(orig - 1u);
        wr16(m, a4 + 0x0102u, next);
        if (orig <= 1u) {                                           /* 0x058C16 bhi.b $58c20 */
            /* 0x058C18 (no capture reaches it yet, not counted) */
            wr8(m, a4 + 0x0100u, 0x00u);
            wr8(m, a4 + 0x0101u, 0xFFu);
        }
        if ((int16_t)next < 0x30) {                                 /* 0x058C20 cmpi.w #$30, $102(a4) ; bmi.b $58c7c */
            r->a[7] += 4u;                                          /* 0x058C7C rts */
            return 0;
        }
        r->d[7] = set_word(r->d[7], next);                          /* 0x058C28 move.w $102(a4), d7 */
        r->d[0] = set_word(r->d[0], next & 3u);                     /* 0x058C2C..058C2E */
        if ((next & 3u) != 0u) {                                    /* 0x058C32 bne.b $58c7c */
            r->a[7] += 4u;                                          /* 0x058C7C rts */
            return 0;
        }
        return -1;
    }
    return -1;
}

/* ROM 0x058DD8: right-wing turret aim/state tick (adds state 1 at 0x058F52, delegates state 0 to Gl_058DD8). */
static int sub_058DD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    if (rd8(m, a4 + 0x00E4u) == 0u && rd8(m, a4 + 0x0105u) == 0u && (rd8(m, a4 + 0x00C4u) & 3u) == 1u) {
        if (rd8(m, a4 + 0x02D2u) == 0u) {
            /* 0x058DDE (no capture reaches it yet, not counted) */
            wr8(m, a4 + 0x02D2u, 0xFFu);
        }
        r->d[0] = set_word(r->d[0], rd16(m, 0x00058E78u + 2u));
        if (rd8(m, a4 + 0x0104u) == 0u) {                           /* 0x058F52 */
            /* 0x058F58 (no capture reaches it yet, not counted) */
            wr16(m, a4 + 0x0106u, 0x0050u);
            wr8(m, a4 + 0x0105u, 0x00u);
            wr8(m, a4 + 0x0104u, 0xFFu);
        }
        uint16_t orig = rd16(m, a4 + 0x0106u);                      /* 0x058F66 subq.w #$1, $106(a4) */
        uint16_t next = (uint16_t)(orig - 1u);
        wr16(m, a4 + 0x0106u, next);
        if (orig <= 1u) {
            /* 0x058F6C (no capture reaches it yet, not counted) */
            wr8(m, a4 + 0x0104u, 0x00u);
            wr8(m, a4 + 0x0105u, 0xFFu);
        }
        if ((int16_t)next < 0x30) {                                 /* 0x058F74 cmpi.w #$30, $106(a4) ; bmi.b $58fc8 */
            r->a[7] += 4u;                                          /* 0x058FC8 rts */
            return 0;
        }
        r->d[7] = set_word(r->d[7], next);                          /* 0x058F7C move.w $106(a4), d7 */
        r->d[0] = set_word(r->d[0], next & 3u);                     /* 0x058F80..058F82 */
        if ((next & 3u) != 0u) {                                    /* 0x058F86 bne.b $58fc8 */
            r->a[7] += 4u;                                          /* 0x058FC8 rts */
            return 0;
        }
        return -1;
    }
    if (rd8(m, a4 + 0x00E4u) == 0u && rd8(m, a4 + 0x0105u) == 0u && (rd8(m, a4 + 0x00C4u) & 3u) == 0u) {
        if (rd16(m, a4 + 0x0106u) >= 0x10u && rd16(m, a4 + 0x0106u) <= 0x30u) {
            if (Gl_058DD8(m, r) == 0) return 0;
            /* 0x058EC2..058F1E: Gl_058DD8 already updated $104/$105/$106 before returning -1 at 0x058EC2 */
            uint16_t d7 = (uint16_t)(rd16(m, a4 + 0x0106u) - 0x0010u); /* 0x058EC2..058EC6 */
            r->d[6] = set_word(r->d[6], d7);                        /* 0x058ECA move.w d7, d6 */
            d7 &= 0x001Fu;                                          /* 0x058ECC andi.w #$1f, d7 */
            r->d[7] = set_word(r->d[7], d7);
            r->d[0] = set_word(r->d[0], d7 & 3u);                   /* 0x058ED0..058ED2 */
            if ((d7 & 3u) == 0u) {                                  /* 0x058ED6 bne.b $58f20 */
                d7 = (uint16_t)(((int16_t)d7 >> 2) & 7);            /* 0x058ED8..058EDA */
                r->d[7] = set_word(r->d[7], d7);
                uint8_t d5 = rd8(m, a4 + 0x0108u);                  /* 0x058EDE move.b $108(a4), d5 */
                int16_t d4 = (int16_t)rd16(m, 0x00058F22u + (uint32_t)d7 * 2u); /* 0x058EE2 */
                r->d[4] = set_word(r->d[4], (uint16_t)d4);
                if (d4 >= 0) {                                      /* 0x058EE8 bmi.b $58f20 */
                    d5 = (uint8_t)(d5 - (uint8_t)d4);               /* 0x058EEA sub.b d4, d5 */
                    r->d[5] = (r->d[5] & 0xFFFFFF00u) | d5;
                    int32_t x = (int32_t)(int16_t)rd16(m, 0x00058F32u + (uint32_t)d7 * 2u) << 8; /* 0x058EEC..058EFC */
                    int32_t y = (int32_t)(int16_t)rd16(m, 0x00058F42u + (uint32_t)d7 * 2u) << 8; /* 0x058EF2..058EFE */
                    r->d[0] = (uint32_t)x + rd32(m, a4 + 0x0008u);  /* 0x058F00 add.l $8(a4), d0 */
                    r->d[1] = (uint32_t)y + rd32(m, a4 + 0x000Cu);  /* 0x058F04 add.l $c(a4), d1 */
                    r->d[4] = 0x00050000u;                          /* 0x058F08..058F0C */
                    if (rd8(m, r->a[5] - 0x34EFu) != 0u) {          /* 0x058F10..058F14 */
                        r->a[0] = a4 + 0x0008u;                     /* 0x058F16 lea.l $8(a4), a0 */
                        push_long(m, r, 0x00058F20u);               /* 0x058F1A jsr $3c830.l */
                        if (sub_03C830(m, r) < 0) return -1;
                    }
                }
            }
            r->a[7] += 4u;                                          /* 0x058F20 rts */
            return 0;
        }
    }
    return Gl_058DD8(m, r);
}

int Gl_055DA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w2f0 = rd16(m, a4 + 0x02F0u);

    if ((int16_t)w2f0 <= 0x1248) {                                  /* 0x055DA0 cmpi.w #$1248, $2f0(a4) ; ble.w $55e42 */
        /* 0x055E42 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[7] = 0u;                                                   /* 0x055DAA moveq #$0, d7 */
    if (rd8(m, a4 + 0x00C7u) != 0u && rd8(m, a4 + 0x00C6u) != 0u) { /* 0x055DAC..055DB6 */
        if (rd8(m, a4 + 0x00C5u) == 2u && rd8(m, a4 + 0x00C4u) == 2u) { /* 0x055E32..055E40 */
            /* 0x055E42 (no capture reaches it yet, not counted) */
            return -1;
        }
        int32_t d0s = 0x60;                                         /* 0x055E8E moveq #$60, d0 */
        if ((int16_t)rd16(m, a4 + 0x0026u) >= 0) {                  /* 0x055E90 tst.w $26(a4) ; bmi.b $55e98 */
            d0s = -d0s;                                             /* 0x055E96 neg.l d0 */
        }
        wr32(m, a4 + 0x0134u, (uint32_t)d0s);                       /* 0x055E98 move.l d0, $134(a4) */
        r->d[0] = (uint32_t)d0s;
    }

    /* 0x055DB8 */
    wr8(m, a4 + 0x02B0u, (rd8(m, a4 + 0x02B0u) == 0u) ? 0xFFu : 0x00u); /* 0x055DB8..055DBC tst.b/seq.b $2b0(a4) */
    wr32(m, a4 + 0x0004u, 0x00056046u);                             /* 0x055DC0 move.l #$56046, $4(a4) */
    push_long(m, r, 0x00055DCEu);                                   /* 0x055DC8 jsr $3a8ea.l */
    if (sub_03A8EA(m, r) < 0) return -1;

    uint32_t a1 = r->a[1];
    wr32(m, a4 + 0x0114u, a1);                                      /* 0x055DCE move.l a1, $114(a4) */
    wr16(m, a4 + 0x00DEu, 0x0140u);                                 /* 0x055DD2 move.w #$140, $de(a4) */
    wr32(m, a4 + 0x0134u, 0u);                                      /* 0x055DD8 move.l #$0, $134(a4) */
    wr16(m, a4 + 0x027Au, 0x0040u);                                 /* 0x055DE0 move.w #$40, $27a(a4) */
    wr32(m, a4 + 0x027Cu, 0u);                                      /* 0x055DE6 clr.l $27c(a4) */
    wr16(m, a4 + 0x02A8u, 0u);                                      /* 0x055DEA clr.w $2a8(a4) */

    uint16_t d2 = 0u;                                               /* 0x055DEE moveq #$0, d2 */
    int16_t d1w = (int16_t)rd16(m, a1 + 0x0024u);                   /* 0x055DF0..055DF4 */
    int16_t d0w = (d1w < 0) ? (int16_t)(-d1w) : d1w;                /* 0x055DF6..055DF8 */
    if (d0w >= 0x10) {                                              /* 0x055DFA cmpi.w #$10, d0 ; bmi.b $55e0a */
        d2 = 0x0028u;                                               /* 0x055E00 move.w #$28, d2 */
        if (d1w < 0) d2 = (uint16_t)(-(int16_t)d2);                 /* 0x055E04..055E08 */
    }
    wr16(m, a4 + 0x02A8u, d2);                                      /* 0x055E0A move.w d2, $2a8(a4) */
    wr8(m, a4 + 0x00E4u, 0u);                                       /* 0x055E0E sf.b $e4(a4) */
    wr8(m, a4 + 0x00ECu, 0u);                                       /* 0x055E12 sf.b $ec(a4) */
    wr8(m, a4 + 0x02A0u, 0u);                                       /* 0x055E16 sf.b $2a0(a4) */
    wr8(m, a4 + 0x02A4u, 0u);                                       /* 0x055E1A sf.b $2a4(a4) */
    wr8(m, a4 + 0x02D4u, 0u);                                       /* 0x055E1E sf.b $2d4(a4) */
    wr8(m, a4 + 0x02D6u, 0u);                                       /* 0x055E22 sf.b $2d6(a4) */

    /* 0x055E26 jmp $56046(pc) */
    uint8_t sum = (uint8_t)(rd8(m, a4 + 0x00C5u) + rd8(m, a4 + 0x00C4u)); /* 0x056046..05604A */
    if (sum == 4u || (int16_t)rd16(m, a4 + 0x02F0u) < 0x12C0) {     /* 0x05604E..05605A */
        int16_t de = (int16_t)(rd16(m, a4 + 0x00DEu) - 1u);         /* 0x05605C subq.w #$1, $de(a4) */
        wr16(m, a4 + 0x00DEu, (uint16_t)de);
        if (de < 0) return -1;                                      /* 0x056060 bmi.w $56096 */

        uint16_t idx = (uint16_t)((de >> 5) & 7);                   /* 0x056064..05606A */
        r->d[2] = set_word(0u, idx);
        r->d[0] = set_word(r->d[0], rd16(m, 0x00056026u + (uint32_t)idx * 2u)); /* 0x05606E */
        r->d[1] = set_word(r->d[1], rd16(m, 0x00056036u + (uint32_t)idx * 2u)); /* 0x056072 */
        push_long(m, r, 0x0005607Au);                               /* 0x056076 jsr $56a00(pc) */
        if (Gl_056A00(m, r) < 0) return -1;
        if ((int16_t)rd16(m, a4 + 0x0066u) <= 0) return -1;         /* 0x05607A..05607E */
        push_long(m, r, 0x00056086u);                               /* 0x056082 jsr $57bba(pc) */
        if (sub_057BBA(m, r) < 0) return -1;
        push_long(m, r, 0x0005608Au);                               /* 0x056086 jsr $56a3e(pc) */
        if (Gl_056A3E(m, r) < 0) return -1;
    } else {
        int16_t de = (int16_t)(rd16(m, a4 + 0x00DEu) - 1u);         /* 0x05608E subq.w #$1, $de(a4) */
        wr16(m, a4 + 0x00DEu, (uint16_t)de);
        if (de < 0) return -1;                                      /* 0x056092 bpl.w $56102 */

        if ((int16_t)rd16(m, a4 + 0x0066u) <= 0) return -1;         /* 0x056102..056106 */
        push_long(m, r, 0x0005610Eu);                               /* 0x05610A jsr $57bba(pc) */
        if (sub_057BBA(m, r) < 0) return -1;
        push_long(m, r, 0x00056112u);                               /* 0x05610E jsr $56a3e(pc) */
        if (Gl_056A3E(m, r) < 0) return -1;

        /* $27c(a4) was cleared to 0 at 0x055DE6 */
        int16_t x24 = (int16_t)rd16(m, a4 + 0x0024u);               /* 0x05614C move.w $24(a4), d0 */
        int16_t ax24 = (x24 < 0) ? (int16_t)(-x24) : x24;           /* 0x056152..056154 */
        if (ax24 >= 0x10) {                                         /* 0x056156 cmpi.w #$10, d0 ; bmi.b $56176 */
            int16_t w27e = (int16_t)(rd16(m, a4 + 0x027Eu) + 1u);   /* 0x05615C addq.w #$1, $27e(a4) */
            wr16(m, a4 + 0x027Eu, (uint16_t)w27e);
            if (w27e >= 0x40) {                                     /* 0x056160 cmpi.w #$40, $27e(a4) ; bmi.b $56176 */
                /* 0x056168 (no capture reaches it yet, not counted) */
                wr8(m, a4 + 0x027Cu, 0xFFu);
                wr16(m, a4 + 0x027Au, 0x0070u);
                goto L_05620C;
            }
        }

        /* 0x056176: $de(a4) is 0x13F >= 0x80 */
        wr16(m, a4 + 0x02A8u, 0u);                                  /* 0x05618C clr.w $2a8(a4) */
        uint16_t d2_8 = 0u;                                         /* 0x056190 moveq #$0, d2 */
        a1 = rd32(m, a4 + 0x0114u);                                 /* 0x056192 movea.l $114(a4), a1 */
        r->a[1] = a1;
        d1w = (int16_t)rd16(m, a1 + 0x0024u);                       /* 0x056196..05619A */
        d0w = (d1w < 0) ? (int16_t)(-d1w) : d1w;
        if (d0w >= 0x10) {                                          /* 0x0561A0 cmpi.w #$10, d0 ; bmi.b $561c0 */
            d2_8 = 0x0028u;                                         /* 0x0561A6 move.w #$28, d2 */
            if (de >= 0xC0 && rd8(m, a4 + 0x02B0u) != 0u) {         /* 0x0561AA..0561B6 */
                d2_8 = (uint16_t)(-(int16_t)d2_8);                  /* 0x0561B8 neg.w d2 */
            }
            if (d1w < 0) d2_8 = (uint16_t)(-(int16_t)d2_8);         /* 0x0561BA..0561BE */
        }
        wr16(m, a4 + 0x02A8u, d2_8);                                /* 0x0561C0 move.w d2, $2a8(a4) */
        r->d[7] = set_word(r->d[7], d2_8);                          /* 0x0561C4 move.w $2a8(a4), d7 */
        wr32(m, a4 + 0x0130u, 0u);                                  /* 0x0561C8 clr.l $130(a4) */
        r->d[2] = 0x00000080u;                                      /* 0x0561CC move.l #$80, d2 */
        if (rd8(m, a4 + 0x02D2u) == 0u) {                           /* 0x0561D8 tst.b $2d2(a4) ; bne.b $561f6 */
            r->d[0] = set_word(r->d[0], d2_8);                      /* 0x0561D2 move.w d7, d0 */
            r->d[1] = set_word(r->d[1], 0xFFC0u);                   /* 0x0561DE move.w #$ffc0, d1 */
            push_long(m, r, 0x000561E6u);                           /* 0x0561E2 jsr $56a00(pc) */
            if (Gl_056A00(m, r) < 0) return -1;
        } else {
            /* 0x0561F6 (no capture reaches it yet, not counted) */
            int16_t sx = 0x0020;
            if (((de >> 5) & 1) != 0) sx = -sx;
            r->d[0] = set_word(r->d[0], (uint16_t)sx);
            r->d[1] = 0u;
            r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(de >> 5);
            push_long(m, r, 0x0005620Cu);
            if (Gl_056A00(m, r) < 0) return -1;
        }
    }

L_05620C:
    push_long(m, r, 0x00056210u);                                   /* 0x05620C / 0x0561E6 jsr $57092(pc) */
    if (sub_057092(m, r) < 0) return -1;
    push_long(m, r, 0x00056214u);                                   /* 0x056210 / 0x0561EA jsr $58a5a(pc) */
    if (sub_058A5A(m, r) < 0) return -1;
    push_long(m, r, 0x00056218u);                                   /* 0x056214 / 0x0561EE jsr $58dd8(pc) */
    if (sub_058DD8(m, r) < 0) return -1;
    return sub_057180(m, r);                                        /* 0x056218 / 0x0561F2 jmp $57180(pc) */
}
