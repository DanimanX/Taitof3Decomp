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
        /* 0x0572E8..0x057368: overlay the surviving wings and core. */
        static const uint32_t tiles[] = {0xC232E, 0xC233A, 0xC2322, 0xC2328, 0xC1CE0};
        static const uint32_t returns[] = {0x057306, 0x057324, 0x05733E, 0x057358, 0x05736C};
        static const unsigned fields[] = {0xC5, 0xC4, 0xC7, 0xC6};
        for (unsigned i = 0; i < 5; i++) {
            r->d[5] = i < 4 ? rd8(m, a4 + fields[i]) : 0;
            if (i < 2 ? r->d[5] == 2 : r->d[5] != 0) continue;
            r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x276));
            r->d[6] = i;
            r->d[7] = i < 2 || i == 4;
            r->a[0] = tiles[i];
            push_long(m, r, returns[i]);
            if ((i < 2 ? Gl_057B56(m, r) : sub_057AAA(m, r)) < 0) return -1;
        }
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
        if (rd16(m, a4 + 0x00DCu) != 0u) {                          /* 0x057556 tst.w $dc(a4) ; beq.w $57608 */
            /* 0x05755E (no capture reaches it yet, not counted) */
            return -1;
        }
        /* 0x057608 */
        uint16_t w60 = (uint16_t)((rd16(m, a4 + 0x0060u) + 1u) & 0x003Fu); /* 0x057608..05760C */
        wr16(m, a4 + 0x0060u, w60);
        uint16_t d5 = (uint16_t)((((int16_t)w60 >> 4) + 2) & 3);    /* 0x057612..05761A */
        r->d[5] = set_word(r->d[5], d5);
        uint16_t d3 = 0x009Au;                                      /* 0x05761E move.w #$9a, d3 */
        int16_t ac = (int16_t)rd16(m, a4 + 0x00ACu);                /* 0x057622 move.w $ac(a4), d0 */
        if (ac >= 0) {
            /* 0x057628 (no capture reaches it yet, not counted) */
            ac--;
            wr16(m, a4 + 0x00ACu, (uint16_t)ac);
            if (ac >= 0) d3 = 2u;
        }
        r->d[3] = set_word(r->d[3], d3);
        r->d[6] = 7u;                                               /* 0x057632 moveq #$7, d6 */
        r->d[7] = 0u;                                               /* 0x057634 moveq #$0, d7 */
        r->a[0] = 0x000C2346u;                                      /* 0x057636 lea.l $c2346.l, a0 */
        push_long(m, r, 0x00057640u);                               /* 0x05763C jsr $57aaa(pc) */
        if (sub_057AAA(m, r) < 0) return -1;
        if (rd16(m, a5 - 0x5CE4u) == 0u && rd16(m, a4 + 0x00DCu) != 0u) {
            /* 0x05764E (no capture reaches it yet, not counted) */
            return -1;
        }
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
            /* 0x05786A..0x0578E6 / 0x057968..0x0579DE: both rings.
               0x0578EA..0x057964 / 0x0579E2..0x057A62: on death each
               ring is drawn again one depth unit closer. */
            static const uint32_t tiles[4] = {0xC1CE6, 0xC1FE6, 0xC1E66, 0xC2166};
            static const uint32_t sin_ret[4] = {0x0578A0, 0x05791E, 0x057998, 0x057A16};
            static const uint32_t draw_ret[4] = {0x0578E6, 0x057964, 0x0579DE, 0x057A62};
            for (unsigned layer = 0; layer < 4; ++layer) {
                unsigned ring = layer >> 1, overlay = layer & 1;
                if (overlay && !rd8(m, a4+0x62)) continue;
                uint16_t b = rd16(m, a4 + 0xB0 + 2*ring);
                uint16_t sprite = ((b >> 8) & 7) + ((d7 >> 4) & 0x38);
                uint16_t angle = (((int16_t)b >> 4) + d7) & 0x3FF;
                if (!overlay) wr16(m, a3 + 0x80*ring, sprite);
                r->d[3] = set_word(r->d[3], rd16(m, a4 + (overlay ? 0x276 : 0x46)));
                r->d[5] = set_word(r->d[5], sprite);
                r->d[0] = set_word(r->d[0], angle);
                push_long(m, r, sin_ret[layer]);
                if (Gl_00A3F6(m, r) < 0) return -1;
                int32_t dy = ((int16_t)((int32_t)r->d[0] >> 6) * d6) >> 8;
                r->d[1] = set_word(r->d[1], dy + rd16(m, a4+0x13E + 4*ring));
                r->d[0] = set_word(r->d[0], angle);
                push_long(m, r, sin_ret[layer] + 0x1E);
                if (Gl_00A454(m, r) < 0) return -1;
                int32_t dx = ((int16_t)((int32_t)r->d[0] >> 6) * d6) >> 8;
                r->d[0] = set_word((uint32_t)dx, dx + rd16(m, a4+0x13C + 4*ring));
                r->d[2] = rd32(m, a4+0x10) + (ring ? 0x1F00 : 0x1400) - 0x100*overlay;
                r->d[4] = set_word(r->d[4], rd16(m, a4+0x44));
                r->a[0] = tiles[layer];
                push_long(m, r, a3);
                push_long(m, r, set_word(r->d[7], d7));
                push_long(m, r, set_word(r->d[6], d6));
                push_long(m, r, draw_ret[layer]);
                if (Gl_029A60(m, r) < 0) return -1;
                r->d[6] = rd32(m, r->a[7]);
                r->d[7] = rd32(m, r->a[7] + 4);
                r->a[3] = rd32(m, r->a[7] + 8);
                r->a[7] += 12;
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

/* ROM 0x056A82: start the death sequence and enter the shared tick. */
static int start_death(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->a[0] = 0x00055648u;                                          /* 0x056A82 lea.l $55648(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x6784u);                           /* 0x056A86 move.w #$6784, d0 */
    r->d[1] = 5u;                                                   /* 0x056A8A moveq #$5, d1 */
    push_long(m, r, 0x00056A92u);                                   /* 0x056A8C jsr $2c50.l */
    if (Gl_002C50(m, r) < 0) return -1;

    r->a[0] = 0x00055648u;                                          /* 0x056A92 lea.l $55648(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x6884u);                           /* 0x056A96 move.w #$6884, d0 */
    r->d[1] = 5u;                                                   /* 0x056A9A moveq #$5, d1 */
    push_long(m, r, 0x00056AA2u);                                   /* 0x056A9C jsr $2c50.l */
    if (Gl_002C50(m, r) < 0) return -1;

    r->a[0] = rd32(m, a4 + 0x0294u);                                /* 0x056AA2 movea.l $294(a4), a0 */
    r->d[2] = set_word(r->d[2], 0x0040u);                           /* 0x056AA6 move.w #$40, d2 */
    r->d[0] = set_word(r->d[0], 0x6784u);                           /* 0x056AAA move.w #$6784, d0 */
    r->d[1] = 5u;                                                   /* 0x056AAE moveq #$5, d1 */
    push_long(m, r, 0x00056AB6u);                                   /* 0x056AB0 jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0) return -1;

    r->a[0] = rd32(m, a4 + 0x0298u);                                /* 0x056AB6 movea.l $298(a4), a0 */
    r->d[2] = set_word(r->d[2], 0x0040u);                           /* 0x056ABA move.w #$40, d2 */
    r->d[0] = set_word(r->d[0], 0x6884u);                           /* 0x056ABE move.w #$6884, d0 */
    r->d[1] = 5u;                                                   /* 0x056AC2 moveq #$5, d1 */
    push_long(m, r, 0x00056ACAu);                                   /* 0x056AC4 jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0) return -1;

    push_word(m, r, 0x004Fu);                                       /* 0x056ACA move.w #$4f, -(a7) */
    push_long(m, r, 0x00056AD4u);                                   /* 0x056ACE jsr $b57d2.l */
    if (Gl_0B57D2(m, r) < 0) return -1;
    r->a[7] += 2u;                                                  /* 0x056AD4 addq.l #$2, a7 */

    wr8(m, a4 + 0x00AEu, 0xFFu);                                    /* 0x056AD6 st.b $ae(a4) */
    wr16(m, a4 + 0x0046u, 0x005Au);                                 /* 0x056ADA move.w #$5a, $46(a4) */
    wr16(m, a4 + 0x02BAu, 0x0066u);                                 /* 0x056AE0 move.w #$66, $2ba(a4) */
    wr32(m, a4 + 0x0004u, 0x00056B22u);                             /* 0x056AE6 move.l #$56b22, $4(a4) */
    wr16(m, a4 + 0x00DEu, 0x0040u);                                 /* 0x056AEE move.w #$40, $de(a4) */
    wr32(m, a4 + 0x0130u, 0u);                                      /* 0x056AF4 clr.l $130(a4) */
    wr32(m, a4 + 0x0134u, 0u);                                      /* 0x056AF8 clr.l $134(a4) */

    r->a[0] = a4 + 0x00C0u;                                         /* 0x056AFC lea.l $c0(a4), a0 */
    push_long(m, r, 0x00056B06u);                                   /* 0x056B00 jsr $30884.l */
    if (Gl_030884(m, r) < 0) return -1;

    r->a[0] = a4 + 0x00B4u;                                         /* 0x056B06 lea.l $b4(a4), a0 */
    push_long(m, r, 0x00056B10u);                                   /* 0x056B0A jsr $30884.l */
    if (Gl_030884(m, r) < 0) return -1;

    r->a[0] = a4 + 0x00B8u;                                         /* 0x056B10 lea.l $b8(a4), a0 */
    push_long(m, r, 0x00056B1Au);                                   /* 0x056B14 jsr $30884.l */
    if (Gl_030884(m, r) < 0) return -1;

    wr8(m, a4 + 0x0062u, 0xFFu);                                    /* 0x056B1A st.b $62(a4) */
    return sub_057180(m, r);                                        /* 0x056B1E jmp $57180(pc) */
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
        /* Established timer, continue at 0x058C8E. */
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
    /* 0x058C8E..0x058C9C: states 2 and 3 start the shared timer. */
    wr8(m, a4 + 0xEC, 0xFF);
    r->d[0] = set_word(r->d[0], 0x140);
    wr16(m, a4 + 0xEE, 0x140);
    return Gl_058A5A(m, r);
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

/* ROM 0x03A3B8: allocate a 0x180-byte slot from 0x414208/0x418A08 (alternating
 * per call via $6209(A5)) and initialise it from D0-D4; returns the slot in A1
 * (0 if the pool is full). */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;
    uint16_t d3w, d7w;
    uint8_t tog;

    push_long(m, r, r->d[7]);                  /* 0x03A3B8 move.l d7,-(a7) */
    tog = (uint8_t)~rd8(m, r->a[5] + 0x6209u); /* 0x03A3BA not.b $6209(a5) */
    wr8(m, r->a[5] + 0x6209u, tog);
    /* 0x03A3BE bmi.b $3a3de */
    d7w = 0x002Fu;
    if ((tog & 0x80u) == 0u) {
        /* 0x03A3C0 lea.l $414208.l,a1 ; move.w #$2f,d7 */
        a1 = 0x00414208u;
        for (;;) {
            /* 0x03A3CA tst.w (a1) ; beq.b $3a3fc */
            if (rd16(m, a1) == 0u) {
                break;
            }
            /* 0x03A3CE lea.l $180(a1),a1 ; dbra d7,$3a3ca */
            a1 += 0x180u;
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                /* 0x03A3D6 move.l (a7)+,d7 ; suba.l a1,a1 ; tst.l a1 ; rts */
                r->d[7] = rd32(m, r->a[7]);
                r->a[1] = 0u;
                r->a[7] += 8u;
                return 0;
            }
        }
    } else {
        /* 0x03A3DE lea.l $418a08.l,a1 ; move.w #$2f,d7 */
        a1 = 0x00418A08u;
        for (;;) {
            /* 0x03A3E8 lea.l -$180(a1),a1 ; tst.w (a1) ; beq.b $3a3fc */
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) {
                break;
            }
            /* 0x03A3F0 dbra d7,$3a3e8 */
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                /* 0x03A3F4 move.l (a7)+,d7 ; suba.l a1,a1 ; tst.l a1 ; rts */
                r->d[7] = rd32(m, r->a[7]);
                r->a[1] = 0u;
                r->a[7] += 8u;
                return 0;
            }
        }
    }

    /* 0x03A3FC move.w d3,(a1) ; move.l $3904c(pc,d3.w*4),$4(a1) */
    d3w = (uint16_t)r->d[3];
    wr16(m, a1, d3w);
    wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)d3w * 4u));
    /* 0x03A406 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x08u, r->d[0]);
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    /* 0x03A40C move.l d4,$40(a1) ; clr.l $3c(a1) ; clr.w $34(a1) ; clr.w $3a(a1) */
    wr32(m, a1 + 0x40u, r->d[4]);
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    /* 0x03A41C move.w #$7ff,$24(a1) ; move.w #$7ff,$26(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);
    /* 0x03A428 move.l (a7)+,d7 ; tst.l a1 ; rts */
    r->d[7] = rd32(m, r->a[7]);
    r->a[1] = a1;
    r->a[7] += 8u;
    return 0;
}

/* Subsequent ticks start at the callback stored in A4+4 and transfer
   control to the shared tick, the death handler or the next pattern. */
static int wing_phase(const f3mem_t *m, f3regs_t *r)
{
    /* After SUBQ.W #1, BHI excludes both zero and a borrow.
       The stored result must be in 1..0xFFFE. */
    switch (r->pc) {
    case 0x055E2Au: goto L_055E2A; /* repeat guard, also entered from 0x055EB2 */
    case 0x055EA0u: goto L_055EA0;
    case 0x055EDAu: goto L_055EDA;
    case 0x056046u: goto L_056046;
    case 0x05621Cu: goto L_05621C;
    case 0x056246u: goto L_056246;
    case 0x056280u: goto L_056280;
    case 0x05639Eu: goto L_05639E;
    }
L_055DA0:
    if ((int16_t)rd16(m, r->a[4] + 0x2F0u) <= (int16_t)0x1248u) goto L_055E42; /* 0x055DA0..0x055DA6 */
    r->d[7] = 0x0u;                                                      /* 0x055DAA */
    if (rd8(m, r->a[4] + 0xC7u) == 0) goto L_055DB8;                     /* 0x055DAC..0x055DB0 */
    if (rd8(m, r->a[4] + 0xC6u) != 0) goto L_055E2A;                     /* 0x055DB2..0x055DB6 */
L_055DB8:
    wr8(m, r->a[4] + 0x2B0u, rd8(m, r->a[4] + 0x2B0u) == 0 ? 0xFF : 0);  /* 0x055DB8..0x055DBC */
    wr32(m, r->a[4] + 0x4u, 0x56046u);                                   /* 0x055DC0 */
    push_long(m, r, 0x055DCEu);                                          /* 0x055DC8 */
    if (sub_03A8EA(m, r) < 0) return -1;
    wr32(m, r->a[4] + 0x114u, r->a[1]);                                  /* 0x055DCE */
    wr16(m, r->a[4] + 0xDEu, 0x140u);                                    /* 0x055DD2 */
    wr32(m, r->a[4] + 0x134u, 0x0u);                                     /* 0x055DD8 */
    wr16(m, r->a[4] + 0x27Au, 0x40u);                                    /* 0x055DE0 */
    wr32(m, r->a[4] + 0x27Cu, 0);                                        /* 0x055DE6 */
    wr16(m, r->a[4] + 0x2A8u, 0);                                        /* 0x055DEA */
    r->d[2] = 0x0u;                                                      /* 0x055DEE */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x24u));               /* 0x055DF0 */
    r->d[1] = set_word(r->d[1], r->d[0]);                                /* 0x055DF4 */
    if ((int16_t)r->d[1] >= 0) goto L_055DFA;                            /* 0x055DF6 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);                           /* 0x055DF8 */
L_055DFA:
    if ((int16_t)(r->d[0] - 0x10u) < 0) goto L_055E0A;                   /* 0x055DFA..0x055DFE */
    r->d[2] = set_word(r->d[2], 0x28u);                                  /* 0x055E00 */
    if ((int16_t)r->d[1] >= 0) goto L_055E0A;                            /* 0x055E04..0x055E06 */
    r->d[2] = set_word(r->d[2], 0u - r->d[2]);                           /* 0x055E08 */
L_055E0A:
    wr16(m, r->a[4] + 0x2A8u, r->d[2]);                                  /* 0x055E0A */
    wr8(m, r->a[4] + 0xE4u, 0);                                          /* 0x055E0E */
    wr8(m, r->a[4] + 0xECu, 0);                                          /* 0x055E12 */
    wr8(m, r->a[4] + 0x2A0u, 0);                                         /* 0x055E16 */
    wr8(m, r->a[4] + 0x2A4u, 0);                                         /* 0x055E1A */
    wr8(m, r->a[4] + 0x2D4u, 0);                                         /* 0x055E1E */
    wr8(m, r->a[4] + 0x2D6u, 0);                                         /* 0x055E22 */
    goto L_056046;                                                       /* 0x055E26 */
L_055E2A:
    if ((int16_t)rd16(m, r->a[4] + 0x2F0u) <= (int16_t)0x1248u) goto L_055E42; /* 0x055E2A..0x055E30 */
    if (rd8(m, r->a[4] + 0xC5u) != 0x2u) goto L_055E8E;                  /* 0x055E32..0x055E38 */
    if (rd8(m, r->a[4] + 0xC4u) != 0x2u) goto L_055E8E;                  /* 0x055E3A..0x055E40 */

    /* Final rush and selection of the signed target offset. */
L_055E42:
    wr32(m, r->a[4] + 0x4u, 0x56280u);                                   /* 0x055E42 */
    wr8(m, r->a[4] + 0x2FEu, (int16_t)(rd16(m, r->a[4] + 0x2F0u) - 0x1248u) < 0 ? 0xFF : 0); /* 0x055E4A..0x055E50 */
    wr16(m, r->a[4] + 0x29Cu, 0x70u);                                    /* 0x055E54 */
    wr16(m, r->a[4] + 0xDEu, 0x80u);                                     /* 0x055E5A */
    push_long(m, r, 0x055E66u);                                          /* 0x055E60 */
    if (sub_03A8EA(m, r) < 0) return -1;
    wr32(m, r->a[4] + 0x114u, r->a[1]);                                  /* 0x055E66 */
    r->d[2] = 0x0u;                                                      /* 0x055E6A */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x24u));               /* 0x055E6C */
    r->d[1] = set_word(r->d[1], r->d[0]);                                /* 0x055E70 */
    if ((int16_t)r->d[1] >= 0) goto L_055E76;                            /* 0x055E72 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);                           /* 0x055E74 */
L_055E76:
    if ((int16_t)(r->d[0] - 0x10u) < 0) goto L_055E86;                   /* 0x055E76..0x055E7A */
    r->d[2] = set_word(r->d[2], 0xA0u);                                  /* 0x055E7C */
    if ((int16_t)r->d[1] >= 0) goto L_055E86;                            /* 0x055E80..0x055E82 */
    r->d[2] = set_word(r->d[2], 0u - r->d[2]);                           /* 0x055E84 */
L_055E86:
    wr16(m, r->a[4] + 0x2A8u, r->d[2]);                                  /* 0x055E86 */
    goto L_056280;                                                       /* 0x055E8A */
L_055E8E:
    r->d[0] = 0x60u;                                                     /* 0x055E8E */
    if ((int16_t)rd16(m, r->a[4] + 0x26u) < 0) goto L_055E98;            /* 0x055E90..0x055E94 */
    r->d[0] = 0u - r->d[0];                                              /* 0x055E96 */
L_055E98:
    wr32(m, r->a[4] + 0x134u, r->d[0]);                                  /* 0x055E98 */
    goto L_055DB8;                                                       /* 0x055E9C */

    /* Start the paired wing attack. */
L_055EA0:
    if ((int16_t)rd16(m, r->a[4] + 0x2F0u) <= (int16_t)0x1248u) goto L_055E42; /* 0x055EA0..0x055EA6 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0xC6u)); /* 0x055EA8 */
    if ((uint8_t)r->d[0] == 0) goto L_055EB6;                            /* 0x055EAC */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0xC7u)); /* 0x055EAE */
    if ((uint8_t)r->d[1] != 0) goto L_055E2A;                            /* 0x055EB2 */
L_055EB6:
    wr32(m, r->a[4] + 0x4u, 0x55EDAu);                                   /* 0x055EB6 */
    wr16(m, r->a[4] + 0xD4u, 0xA0u);                                     /* 0x055EBE */
    wr16(m, r->a[4] + 0xD6u, 0x90u);                                     /* 0x055EC4 */
    wr16(m, r->a[4] + 0xDEu, 0x1C0u);                                    /* 0x055ECA */
    wr32(m, r->a[4] + 0x130u, 0);                                        /* 0x055ED0 */
    wr16(m, r->a[4] + 0x138u, 0x40u);                                    /* 0x055ED4 */
L_055EDA:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x26u));               /* 0x055EDA */
    r->d[0] = set_word(r->d[0], r->d[0] - 0x20u);                        /* 0x055EDE */
    if ((int16_t)r->d[0] < 0) goto L_055EEA;                             /* 0x055EE2..0x055EE4 */
    wr32(m, r->a[4] + 0x134u, 0);                                        /* 0x055EE6 */
L_055EEA:
    wr32(m, r->a[4] + 0x130u, 0);                                        /* 0x055EEA */
    r->d[2] = 0xFFFFFF60u;                                               /* 0x055EEE */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));               /* 0x055EF4 */
    r->d[1] = set_word(r->d[1], r->d[0]);                                /* 0x055EF8 */
    if ((int16_t)r->d[1] >= 0) goto L_055F00;                            /* 0x055EFA */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);                           /* 0x055EFC */
    r->d[2] = 0u - r->d[2];                                              /* 0x055EFE */
L_055F00:
    if ((int16_t)(r->d[0] - 0x10u) < 0) goto L_055F0A;                   /* 0x055F00..0x055F04 */
    wr32(m, r->a[4] + 0x130u, r->d[2]);                                  /* 0x055F06 */
L_055F0A:
    wr16(m, r->a[4] + 0xDEu, rd16(m, r->a[4] + 0xDEu) - 0x1u);           /* 0x055F0A */
    if ((int16_t)rd16(m, r->a[4] + 0xDEu) >= 0) goto L_055F30;           /* 0x055F0E */
    if ((int16_t)(rd16(m, r->a[4] + 0x2F0u) - 0x12C0u) < 0) goto L_055F28; /* 0x055F10..0x055F16 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0xC4u)); /* 0x055F18 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + rd8(m, r->a[4] + 0xC5u)); /* 0x055F1C */
    if ((int16_t)(r->d[0] - 0x4u) < 0) goto L_055DA0;                    /* 0x055F20..0x055F24 */
L_055F28:
    push_long(m, r, 0x055F2Cu);                                          /* 0x055F28 */
    if (Gl_05911E(m, r) < 0) return -1;
    goto L_055DA0;                                                       /* 0x055F2C */
L_055F30:
    if ((int16_t)rd16(m, r->a[4] + 0x66u) <= 0) { r->pc = 0x056A82u; return 0; } /* 0x055F30..0x055F34 */
    if ((int16_t)(rd16(m, r->a[4] + 0xDEu) - 0x110u) < 0) goto L_055FE4; /* 0x055F38..0x055F3E */

    /* Each wing fires once per 32 ticks. */
    push_long(m, r, 0x055F46u);                                          /* 0x055F42 */
    if (Gl_057BD0(m, r) < 0) return -1;
    push_long(m, r, 0x055F4Au);                                          /* 0x055F46 */
    if (Gl_056A60(m, r) < 0) return -1;
    if (rd8(m, r->a[4] + 0xC6u) != 0) goto L_055F94;                     /* 0x055F4A..0x055F4E */
    wr16(m, r->a[4] + 0xD4u, rd16(m, r->a[4] + 0xD4u) - 0x1u);           /* 0x055F50 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xD4u));               /* 0x055F54 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Fu);                        /* 0x055F58 */
    if ((uint16_t)r->d[0] != 0) goto L_055F94;                           /* 0x055F5C */
    r->d[0] = rd32(m, r->a[4] + 0x8u);                                   /* 0x055F5E */
    r->d[0] = r->d[0] + 0x1500u;                                         /* 0x055F62 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);                                   /* 0x055F68 */
    r->d[1] = r->d[1] - 0x900u;                                          /* 0x055F6C */
    r->d[2] = rd32(m, r->a[4] + 0x10u);                                  /* 0x055F72 */
    r->d[2] = r->d[2] - 0x100u;                                          /* 0x055F76 */
    r->d[3] = 0x2Cu;                                                     /* 0x055F7C */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xD4u));               /* 0x055F7E */
    r->d[4] = set_word(r->d[4], (int16_t)r->d[4] >> 0x5u);               /* 0x055F82 */
    r->d[4] = set_word(r->d[4], r->d[4] & 0x7u);                         /* 0x055F84 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                         /* 0x055F88 */
    r->d[4] = set_word(r->d[4], 0xE000u);                                /* 0x055F8A */
    push_long(m, r, 0x055F94u);                                          /* 0x055F8E */
    if (sGl_03A3B8(m, r) < 0) return -1;
L_055F94:
    if (rd8(m, r->a[4] + 0xC7u) != 0) goto L_055FE0;                     /* 0x055F94..0x055F98 */
    wr16(m, r->a[4] + 0xD6u, rd16(m, r->a[4] + 0xD6u) - 0x1u);           /* 0x055F9A */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xD6u));               /* 0x055F9E */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Fu);                        /* 0x055FA2 */
    if ((uint16_t)r->d[0] != 0) goto L_055FE0;                           /* 0x055FA6 */
    r->d[0] = rd32(m, r->a[4] + 0x8u);                                   /* 0x055FA8 */
    r->d[0] = r->d[0] - 0x1500u;                                         /* 0x055FAC */
    r->d[1] = rd32(m, r->a[4] + 0xCu);                                   /* 0x055FB2 */
    r->d[1] = r->d[1] - 0x900u;                                          /* 0x055FB6 */
    r->d[2] = rd32(m, r->a[4] + 0x10u);                                  /* 0x055FBC */
    r->d[2] = r->d[2] - 0x100u;                                          /* 0x055FC0 */
    r->d[3] = 0x2Cu;                                                     /* 0x055FC6 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xD6u));               /* 0x055FC8 */
    r->d[4] = set_word(r->d[4], (int16_t)r->d[4] >> 0x5u);               /* 0x055FCC */
    r->d[4] = set_word(r->d[4], r->d[4] & 0x7u);                         /* 0x055FCE */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(0u - r->d[4]);         /* 0x055FD2 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                         /* 0x055FD4 */
    r->d[4] = set_word(r->d[4], 0xA000u);                                /* 0x055FD6 */
    push_long(m, r, 0x055FE0u);                                          /* 0x055FDA */
    if (sGl_03A3B8(m, r) < 0) return -1;
L_055FE0:
    r->pc = 0x057180u;                                      /* 0x055FE0 */
    return 0;
L_055FE4:
    r->d[2] = 0xFFFFFF60u;                                               /* 0x055FE4 */
    wr32(m, r->a[4] + 0x130u, 0);                                        /* 0x055FEA */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));               /* 0x055FEE */
    if ((int16_t)r->d[0] >= 0) goto L_055FF8;                            /* 0x055FF2 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);                           /* 0x055FF4 */
    r->d[2] = 0u - r->d[2];                                              /* 0x055FF6 */
L_055FF8:
    if ((int16_t)(r->d[0] - 0xCu) < 0) goto L_056002;                    /* 0x055FF8..0x055FFC */
    wr32(m, r->a[4] + 0x130u, r->d[2]);                                  /* 0x055FFE */
L_056002:
    r->d[2] = 0xFFFFFF80u;                                               /* 0x056002 */
    wr32(m, r->a[4] + 0x134u, 0);                                        /* 0x056004 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x26u));               /* 0x056008 */
    r->d[0] = set_word(r->d[0], r->d[0] - 0x10u);                        /* 0x05600C */
    if ((int16_t)r->d[0] >= 0) goto L_056016;                            /* 0x056010 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);                           /* 0x056012 */
    r->d[2] = 0u - r->d[2];                                              /* 0x056014 */
L_056016:
    if ((int16_t)(r->d[0] - 0xCu) < 0) { r->pc = 0x057180u; return 0; }  /* 0x056016..0x05601A */
    wr32(m, r->a[4] + 0x134u, r->d[2]);                                  /* 0x05601E */
    r->pc = 0x057180u;                                      /* 0x056022 */
    return 0;

    /* DATA 0x056026-0x056045: X/Y word tables indexed by 0x05606E and 0x056072. */
    /* Select a target from the table or steer relative to the player. */
L_056046:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0xC5u)); /* 0x056046 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + rd8(m, r->a[4] + 0xC4u)); /* 0x05604A */
    if ((uint8_t)r->d[0] == 0x4u) goto L_05605C;                         /* 0x05604E..0x056052 */
    if ((int16_t)(rd16(m, r->a[4] + 0x2F0u) - 0x12C0u) >= 0) goto L_05608E; /* 0x056054..0x05605A */
L_05605C:
    wr16(m, r->a[4] + 0xDEu, rd16(m, r->a[4] + 0xDEu) - 0x1u);           /* 0x05605C */
    if ((int16_t)rd16(m, r->a[4] + 0xDEu) < 0) goto L_056096;            /* 0x056060 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xDEu));               /* 0x056064 */
    r->d[2] = set_word(r->d[2], (int16_t)r->d[2] >> 0x5u);               /* 0x056068 */
    r->d[2] = set_word(r->d[2], r->d[2] & 0x7u);                         /* 0x05606A */
    r->d[0] = set_word(r->d[0], rd16(m, 0x56026u + 2 * (int16_t)r->d[2])); /* 0x05606E */
    r->d[1] = set_word(r->d[1], rd16(m, 0x56036u + 2 * (int16_t)r->d[2])); /* 0x056072 */
    push_long(m, r, 0x05607Au);                                          /* 0x056076 */
    if (Gl_056A00(m, r) < 0) return -1;
    if ((int16_t)rd16(m, r->a[4] + 0x66u) <= 0) { r->pc = 0x056A82u; return 0; } /* 0x05607A..0x05607E */
    push_long(m, r, 0x056086u);                                          /* 0x056082 */
    if (sub_057BBA(m, r) < 0) return -1;
    push_long(m, r, 0x05608Au);                                          /* 0x056086 */
    if (Gl_056A3E(m, r) < 0) return -1;
    goto L_05620C;                                                       /* 0x05608A */
L_05608E:
    wr16(m, r->a[4] + 0xDEu, rd16(m, r->a[4] + 0xDEu) - 0x1u);           /* 0x05608E */
    if ((int16_t)rd16(m, r->a[4] + 0xDEu) >= 0) goto L_056102;           /* 0x056092 */
L_056096:
    if ((int16_t)rd16(m, r->a[4] + 0x2F0u) <= (int16_t)0x1248u) goto L_0560E8; /* 0x056096..0x05609C */
    push_long(m, r, 0x0560A2u);                                          /* 0x05609E */
    if (Gl_057BD0(m, r) < 0) return -1;
    r->d[2] = 0xFFFFFF60u;                                               /* 0x0560A2 */
    wr32(m, r->a[4] + 0x130u, 0);                                        /* 0x0560A8 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));               /* 0x0560AC */
    r->d[1] = set_word(r->d[1], r->d[0]);                                /* 0x0560B0 */
    if ((int16_t)r->d[1] >= 0) goto L_0560B8;                            /* 0x0560B2 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);                           /* 0x0560B4 */
    r->d[2] = 0u - r->d[2];                                              /* 0x0560B6 */
L_0560B8:
    if ((int16_t)(r->d[0] - 0xCu) < 0) goto L_0560C2;                    /* 0x0560B8..0x0560BC */
    wr32(m, r->a[4] + 0x130u, r->d[2]);                                  /* 0x0560BE */
L_0560C2:
    wr16(m, r->a[4] + 0xDEu, 0x80u);                                     /* 0x0560C2 */
    wr32(m, r->a[4] + 0x134u, 0xA0u);                                    /* 0x0560C8 */
    wr32(m, r->a[4] + 0x4u, 0x5621Cu);                                   /* 0x0560D0 */
    push_word(m, r, 0x4Fu);                                              /* 0x0560D8 */
    push_long(m, r, 0x0560E2u);                                          /* 0x0560DC */
    if (Gl_0B57D2(m, r) < 0) return -1;
    r->a[7] = r->a[7] + 0x2u;                                            /* 0x0560E2 */
    goto L_05621C;                                                       /* 0x0560E4 */
L_0560E8:
    wr32(m, r->a[4] + 0x4u, 0x5639Eu);                                   /* 0x0560E8 */
    wr16(m, r->a[4] + 0xDEu, 0x40u);                                     /* 0x0560F0 */
    wr32(m, r->a[4] + 0x130u, 0);                                        /* 0x0560F6 */
    wr32(m, r->a[4] + 0x134u, 0);                                        /* 0x0560FA */
    goto L_05639E;                                                       /* 0x0560FE */
L_056102:
    if ((int16_t)rd16(m, r->a[4] + 0x66u) <= 0) { r->pc = 0x056A82u; return 0; } /* 0x056102..0x056106 */
    push_long(m, r, 0x05610Eu);                                          /* 0x05610A */
    if (sub_057BBA(m, r) < 0) return -1;
    push_long(m, r, 0x056112u);                                          /* 0x05610E */
    if (Gl_056A3E(m, r) < 0) return -1;
    if (rd8(m, r->a[4] + 0x27Cu) == 0) goto L_05614C;                    /* 0x056112..0x056116 */
    r->d[2] = 0xFFFFFF60u;                                               /* 0x05611A */
    wr32(m, r->a[4] + 0x130u, 0);                                        /* 0x056120 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));               /* 0x056124 */
    if ((int16_t)r->d[0] >= 0) goto L_05612E;                            /* 0x056128 */
    r->d[2] = 0u - r->d[2];                                              /* 0x05612A */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);                           /* 0x05612C */
L_05612E:
    if ((int16_t)(r->d[0] - 0xCu) < 0) goto L_056138;                    /* 0x05612E..0x056132 */
    wr32(m, r->a[4] + 0x130u, r->d[2]);                                  /* 0x056134 */
L_056138:
    wr16(m, r->a[4] + 0x27Au, rd16(m, r->a[4] + 0x27Au) - 0x1u);         /* 0x056138 */
    if ((uint16_t)(rd16(m, r->a[4] + 0x27Au) - 1u) < 0xFFFEu) goto L_05620C; /* 0x05613C */
    wr32(m, r->a[4] + 0x27Cu, 0);                                        /* 0x056140 */
    wr16(m, r->a[4] + 0x27Au, 0x40u);                                    /* 0x056144 */
    goto L_056176;                                                       /* 0x05614A */
L_05614C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));               /* 0x05614C */
    r->d[1] = set_word(r->d[1], r->d[0]);                                /* 0x056150 */
    if ((int16_t)r->d[1] >= 0) goto L_056156;                            /* 0x056152 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);                           /* 0x056154 */
L_056156:
    if ((int16_t)(r->d[0] - 0x10u) < 0) goto L_056176;                   /* 0x056156..0x05615A */
    wr16(m, r->a[4] + 0x27Eu, rd16(m, r->a[4] + 0x27Eu) + 0x1u);         /* 0x05615C */
    if ((int16_t)(rd16(m, r->a[4] + 0x27Eu) - 0x40u) < 0) goto L_056176; /* 0x056160..0x056166 */
    wr8(m, r->a[4] + 0x27Cu, 0xFF);                                      /* 0x056168 */
    wr16(m, r->a[4] + 0x27Au, 0x70u);                                    /* 0x05616C */
    goto L_05620C;                                                       /* 0x056172 */

    /* During the last 128 frames use the fixed target. */
L_056176:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xDEu));               /* 0x056176 */
    r->d[0] = set_word(r->d[0], r->d[0] - 0x80u);                        /* 0x05617A */
    if ((int16_t)r->d[0] >= 0) goto L_05618C;                            /* 0x05617E */
    r->d[0] = 0x0u;                                                      /* 0x056180 */
    r->d[1] = 0x40u;                                                     /* 0x056182 */
    push_long(m, r, 0x056188u);                                          /* 0x056184 */
    if (Gl_056A00(m, r) < 0) return -1;
    goto L_05620C;                                                       /* 0x056188 */
L_05618C:
    wr16(m, r->a[4] + 0x2A8u, 0);                                        /* 0x05618C */
    r->d[2] = 0x0u;                                                      /* 0x056190 */
    r->a[1] = rd32(m, r->a[4] + 0x114u);                                 /* 0x056192 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x24u));               /* 0x056196 */
    r->d[1] = set_word(r->d[1], r->d[0]);                                /* 0x05619A */
    if ((int16_t)r->d[1] >= 0) goto L_0561A0;                            /* 0x05619C */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);                           /* 0x05619E */
L_0561A0:
    if ((int16_t)(r->d[0] - 0x10u) < 0) goto L_0561C0;                   /* 0x0561A0..0x0561A4 */
    r->d[2] = set_word(r->d[2], 0x28u);                                  /* 0x0561A6 */
    if ((int16_t)(rd16(m, r->a[4] + 0xDEu) - 0xC0u) < 0) goto L_0561BA;  /* 0x0561AA..0x0561B0 */
    if (rd8(m, r->a[4] + 0x2B0u) == 0) goto L_0561BA;                    /* 0x0561B2..0x0561B6 */
    r->d[2] = set_word(r->d[2], 0u - r->d[2]);                           /* 0x0561B8 */
L_0561BA:
    if ((int16_t)r->d[1] >= 0) goto L_0561C0;                            /* 0x0561BA..0x0561BC */
    r->d[2] = set_word(r->d[2], 0u - r->d[2]);                           /* 0x0561BE */
L_0561C0:
    wr16(m, r->a[4] + 0x2A8u, r->d[2]);                                  /* 0x0561C0 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0x2A8u));              /* 0x0561C4 */
    wr32(m, r->a[4] + 0x130u, 0);                                        /* 0x0561C8 */
    r->d[2] = 0x80u;                                                     /* 0x0561CC */
    r->d[0] = set_word(r->d[0], r->d[7]);                                /* 0x0561D2 */
    r->d[1] = set_word(r->d[1], 0x0u);                                   /* 0x0561D4 */
    if (rd8(m, r->a[4] + 0x2D2u) != 0) goto L_0561F6;                    /* 0x0561D8..0x0561DC */
    r->d[1] = set_word(r->d[1], 0xFFC0u);                                /* 0x0561DE */
    push_long(m, r, 0x0561E6u);                                          /* 0x0561E2 */
    if (Gl_056A00(m, r) < 0) return -1;
    push_long(m, r, 0x0561EAu);                                          /* 0x0561E6 */
    if (sub_057092(m, r) < 0) return -1;
    push_long(m, r, 0x0561EEu);                                          /* 0x0561EA */
    if (sub_058A5A(m, r) < 0) return -1;
    push_long(m, r, 0x0561F2u);                                          /* 0x0561EE */
    if (sub_058DD8(m, r) < 0) return -1;
    r->pc = 0x057180u;                                      /* 0x0561F2 */
    return 0;
L_0561F6:
    r->d[0] = set_word(r->d[0], 0x20u);                                  /* 0x0561F6 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xDEu));               /* 0x0561FA */
    r->d[2] = set_word(r->d[2], (int16_t)r->d[2] >> 0x5u);               /* 0x0561FE */
    if ((uint8_t)(r->d[2] & 1u) == 0) goto L_056208;                     /* 0x056200..0x056204 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);                           /* 0x056206 */
L_056208:
    push_long(m, r, 0x05620Cu);                                          /* 0x056208 */
    if (Gl_056A00(m, r) < 0) return -1;
L_05620C:
    push_long(m, r, 0x056210u);                                          /* 0x05620C */
    if (sub_057092(m, r) < 0) return -1;
    push_long(m, r, 0x056214u);                                          /* 0x056210 */
    if (sub_058A5A(m, r) < 0) return -1;
    push_long(m, r, 0x056218u);                                          /* 0x056214 */
    if (sub_058DD8(m, r) < 0) return -1;
    r->pc = 0x057180u;                                      /* 0x056218 */
    return 0;
L_05621C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x148u));              /* 0x05621C */
    r->d[0] = set_word(r->d[0], r->d[0] - rd16(m, r->a[4] + 0x120u));    /* 0x056220 */
    if ((int16_t)r->d[0] >= 0) goto L_05622A;                            /* 0x056224 */
    wr16(m, r->a[4] + 0x120u, rd16(m, r->a[4] + 0x120u) - 0x2u);         /* 0x056226 */
L_05622A:
    if ((int16_t)(rd16(m, r->a[4] + 0x26u) - 0xFFE0u) < 0) goto L_056246; /* 0x05622A..0x056230 */
    wr32(m, r->a[4] + 0x4u, 0x56246u);                                   /* 0x056232 */
    if ((int16_t)rd16(m, r->a[4] + 0x2F0u) <= (int16_t)0x1248u) goto L_056246; /* 0x05623A..0x056240 */
    push_long(m, r, 0x056246u);                                          /* 0x056242 */
    if (Gl_05911E(m, r) < 0) return -1;
L_056246:
    r->d[2] = 0xFFFFFF80u;                                               /* 0x056246 */
    wr32(m, r->a[4] + 0x130u, 0);                                        /* 0x056248 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));               /* 0x05624C */
    r->d[0] = set_word(r->d[0], r->d[0] - 0x10u);                        /* 0x056250 */
    if ((int16_t)r->d[0] >= 0) goto L_05625A;                            /* 0x056254 */
    r->d[2] = 0u - r->d[2];                                              /* 0x056256 */
    r->d[0] = 0u - r->d[0];                                              /* 0x056258 */
L_05625A:
    if ((int16_t)(r->d[0] - 0x10u) < 0) goto L_056264;                   /* 0x05625A..0x05625E */
    wr32(m, r->a[4] + 0x130u, r->d[2]);                                  /* 0x056260 */
L_056264:
    if ((int16_t)(rd16(m, r->a[4] + 0x26u) - 0x20u) < 0) goto L_056274;  /* 0x056264..0x05626A */
    wr32(m, r->a[4] + 0x134u, 0);                                        /* 0x05626C */
    goto L_055EA0;                                                       /* 0x056270 */
L_056274:
    if (rd16(m, r->a[4] + 0x66u) > 0) { r->pc = 0x057180u; return 0; }   /* 0x056274..0x056278 */
    r->pc = 0x056A82u;                                      /* 0x05627C */
    return 0;

    /* Rush, then coast until the next pattern. */
L_056280:
    if ((int16_t)(rd16(m, r->a[4] + 0x120u) - 0x40u) >= 0) goto L_05628C; /* 0x056280..0x056286 */
    wr16(m, r->a[4] + 0x120u, rd16(m, r->a[4] + 0x120u) + 0x2u);         /* 0x056288 */
L_05628C:
    if ((int16_t)rd16(m, r->a[4] + 0x66u) <= 0) { r->pc = 0x056A82u; return 0; } /* 0x05628C..0x056290 */
    wr16(m, r->a[4] + 0xDEu, rd16(m, r->a[4] + 0xDEu) - 0x1u);           /* 0x056294 */
    if ((uint16_t)(rd16(m, r->a[4] + 0xDEu) - 1u) < 0xFFFEu) goto L_0562D4; /* 0x056298 */
    r->d[1] = 0xA0u;                                                     /* 0x05629A */
    r->d[2] = 0xA0u;                                                     /* 0x0562A0 */
    if ((int16_t)rd16(m, r->a[4] + 0x24u) < 0) goto L_0562AE;            /* 0x0562A6..0x0562AA */
    r->d[1] = 0u - r->d[1];                                              /* 0x0562AC */
L_0562AE:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x26u));               /* 0x0562AE */
    r->d[0] = set_word(r->d[0], r->d[0] - 0x40u);                        /* 0x0562B2 */
    if ((int16_t)r->d[0] < 0) goto L_0562BA;                             /* 0x0562B6 */
    r->d[2] = 0u - r->d[2];                                              /* 0x0562B8 */
L_0562BA:
    wr32(m, r->a[4] + 0x130u, r->d[1]);                                  /* 0x0562BA */
    wr32(m, r->a[4] + 0x134u, r->d[2]);                                  /* 0x0562BE */
    wr32(m, r->a[4] + 0x4u, 0x5639Eu);                                   /* 0x0562C2 */
    wr16(m, r->a[4] + 0xDEu, 0x40u);                                     /* 0x0562CA */
    goto L_05639E;                                                       /* 0x0562D0 */
L_0562D4:
    if (rd16(m, r->a[4] + 0xDEu) != 0xA0u) goto L_0562E2;                /* 0x0562D4..0x0562DA */
    wr16(m, r->a[4] + 0x29Cu, 0x40u);                                    /* 0x0562DC */
L_0562E2:
    if (rd8(m, r->a[4] + 0x27Cu) != 0) goto L_056312;                    /* 0x0562E2..0x0562E6 */
    r->d[2] = 0xFFFFFF60u;                                               /* 0x0562E8 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));               /* 0x0562EE */
    r->d[1] = set_word(r->d[1], r->d[0]);                                /* 0x0562F2 */
    if ((int16_t)r->d[1] >= 0) goto L_0562FA;                            /* 0x0562F4 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);                           /* 0x0562F6 */
    r->d[2] = 0u - r->d[2];                                              /* 0x0562F8 */
L_0562FA:
    if ((int16_t)(r->d[0] - 0x28u) < 0) goto L_056322;                   /* 0x0562FA..0x0562FE */
    wr32(m, r->a[4] + 0x130u, r->d[2]);                                  /* 0x056300 */
    wr8(m, r->a[4] + 0x27Cu, 0xFF);                                      /* 0x056304 */
    wr16(m, r->a[4] + 0x27Au, 0x40u);                                    /* 0x056308 */
    goto L_05639A;                                                       /* 0x05630E */
L_056312:
    wr16(m, r->a[4] + 0x27Au, rd16(m, r->a[4] + 0x27Au) - 0x1u);         /* 0x056312 */
    if ((int16_t)rd16(m, r->a[4] + 0x27Au) >= 0) goto L_05639A;          /* 0x056316 */
    wr32(m, r->a[4] + 0x27Au, 0);                                        /* 0x05631A */
    wr16(m, r->a[4] + 0x27Cu, 0);                                        /* 0x05631E */
L_056322:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xDEu));               /* 0x056322 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Fu);                        /* 0x056326 */
    if ((uint16_t)r->d[0] != 0) goto L_05633E;                           /* 0x05632A */
    r->d[2] = 0x0u;                                                      /* 0x05632C */
    r->a[1] = rd32(m, r->a[4] + 0x114u);                                 /* 0x05632E */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x24u));               /* 0x056332 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x10u);                        /* 0x056336 */
    wr16(m, r->a[4] + 0x2A8u, r->d[0]);                                  /* 0x05633A */
L_05633E:
    wr32(m, r->a[4] + 0x134u, 0);                                        /* 0x05633E */
    r->d[2] = 0xA0u;                                                     /* 0x056342 */
    r->a[1] = rd32(m, r->a[4] + 0x114u);                                 /* 0x056348 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x26u));               /* 0x05634C */
    r->d[0] = set_word(r->d[0], r->d[0] + rd16(m, r->a[4] + 0x29Cu));    /* 0x056350 */
    if ((int16_t)(r->d[0] - 0x60u) >= 0) goto L_056376;                  /* 0x056354..0x056358 */
    if ((int16_t)(r->d[0] - 0xFFE0u) < 0) goto L_056376;                 /* 0x05635A..0x05635E */
    r->d[0] = set_word(r->d[0], r->d[0] - rd16(m, r->a[4] + 0x26u));     /* 0x056360 */
    r->d[1] = set_word(r->d[1], r->d[0]);                                /* 0x056364 */
    if ((int16_t)r->d[1] >= 0) goto L_05636C;                            /* 0x056366 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);                           /* 0x056368 */
    r->d[2] = 0u - r->d[2];                                              /* 0x05636A */
L_05636C:
    if ((int16_t)(r->d[0] - 0x10u) < 0) goto L_056376;                   /* 0x05636C..0x056370 */
    wr32(m, r->a[4] + 0x134u, r->d[2]);                                  /* 0x056372 */
L_056376:
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x2A8u));              /* 0x056376 */
    wr32(m, r->a[4] + 0x130u, 0);                                        /* 0x05637A */
    r->d[2] = 0xA0u;                                                     /* 0x05637E */
    r->d[0] = set_word(r->d[0], r->d[6]);                                /* 0x056384 */
    r->d[0] = set_word(r->d[0], r->d[0] - rd16(m, r->a[4] + 0x24u));     /* 0x056386 */
    if ((int16_t)r->d[0] >= 0) goto L_056390;                            /* 0x05638A */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);                           /* 0x05638C */
    r->d[2] = 0u - r->d[2];                                              /* 0x05638E */
L_056390:
    if ((int16_t)(r->d[0] - 0x10u) < 0) goto L_05639A;                   /* 0x056390..0x056394 */
    wr32(m, r->a[4] + 0x130u, r->d[2]);                                  /* 0x056396 */
L_05639A:
    r->pc = 0x057118u;                                      /* 0x05639A */
    return 0;

    /* Reset the attack counters and select the pattern length. */
L_05639E:
    push_long(m, r, 0x0563A2u);                                          /* 0x05639E */
    if (sub_057BBA(m, r) < 0) return -1;
    push_long(m, r, 0x0563A6u);                                          /* 0x0563A2 */
    if (Gl_056A3E(m, r) < 0) return -1;
    if ((int16_t)rd16(m, r->a[4] + 0x66u) > 0) goto L_0563B8;            /* 0x0563A6..0x0563AA */
    wr8(m, r->a[4] + 0x2AEu, 0xFF);                                      /* 0x0563AC */
    wr8(m, r->a[4] + 0x2AFu, 0);                                         /* 0x0563B0 */
    r->pc = 0x056A82u;                                      /* 0x0563B4 */
    return 0;
L_0563B8:
    wr16(m, r->a[4] + 0xDEu, rd16(m, r->a[4] + 0xDEu) - 0x1u);           /* 0x0563B8 */
    if ((uint16_t)(rd16(m, r->a[4] + 0xDEu) - 1u) < 0xFFFEu) goto L_056408; /* 0x0563BC */
    wr32(m, r->a[4] + 0x130u, 0);                                        /* 0x0563BE */
    wr32(m, r->a[4] + 0x134u, 0);                                        /* 0x0563C2 */
    wr16(m, r->a[4] + 0xDEu, 0x80u);                                     /* 0x0563C6 */
    wr32(m, r->a[4] + 0x4u, 0x5649Eu);                                   /* 0x0563CC */
    wr16(m, r->a[4] + 0x2B8u, 0x2u);                                     /* 0x0563D4 */
    wr16(m, r->a[4] + 0x2B4u, 0);                                        /* 0x0563DA */
    wr16(m, r->a[4] + 0x2B6u, 0);                                        /* 0x0563DE */
    wr32(m, r->a[4] + 0x2A0u, 0);                                        /* 0x0563E2 */
    wr8(m, r->a[4] + 0xE4u, 0);                                          /* 0x0563E6 */
    wr8(m, r->a[4] + 0xECu, 0);                                          /* 0x0563EA */
    if ((int16_t)(rd16(m, r->a[4] + 0x2F0u) - 0x744u) >= 0) { r->pc = 0x057180u; return 0; } /* 0x0563EE..0x0563F4 */
    wr16(m, r->a[4] + 0xDEu, 0x80u);                                     /* 0x0563F8 */
    wr16(m, r->a[4] + 0x2B8u, 0x4u);                                     /* 0x0563FE */
    r->pc = 0x057180u;                                      /* 0x056404 */
    return 0;
L_056408:
    r->d[0] = set_word(r->d[0], 0x18u);                                  /* 0x056408 */
    r->pc = 0x05640Cu;
    return 0;
}

int Gl_055DA0(const f3mem_t *m, f3regs_t *r)
{
    int dispatch = r->pc < 0x055E2Au || r->pc >= 0x05640Cu;
    if (wing_phase(m, r) < 0) return -1;
    if (!dispatch) return 0;
    uint32_t target = r->pc;
    r->pc = rd32(m, r->a[7]);
    if (target == 0x057118u) {
        /* 0x057118..0x05711C: count down before the radial volley. */
        uint16_t timer = rd16(m, r->a[4] + 0x2BC) - 1u;
        if ((int16_t)timer < 0) return Gl_057118(m, r);
        wr16(m, r->a[4] + 0x2BC, timer);
        return sub_057180(m, r);
    }
    if (target == 0x056A82u) return start_death(m, r);
    if (target == 0x057180u) return sub_057180(m, r);
    return -1;
}
