/* ROM 0x026252: run the attract logo/title animation sequence. */
#include "kk_auto.h"

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x096D0A: play sound command unless muted/blocked by game flags. */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    /* 0x096D0A tst.b $1398(a5); 0x096D0E bmi.b $96d1a */
    if ((int8_t)rd8(m, a5 + 0x1398u) < 0)
        return Kk_096D1A(m, r);
    /* 0x096D10 btst.b #$6, $3156(a5); 0x096D16 bne.b $96d1a */
    if ((rd8(m, a5 + 0x3156u) & 0x40u) != 0u)
        return Kk_096D1A(m, r);
    /* 0x096D18 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_026252(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00026420u:
        goto L_026420;
    case 0x0002643Cu:
        goto L_02643C;
    case 0x0002644Cu:
        goto L_02644C;
    case 0x00026496u:
        goto L_026496;
    case 0x000264B4u:
        goto L_0264B4;
    case 0x00026516u:
        goto L_026516;
    case 0x0002652Cu:
        goto L_02652C;
    case 0x0002658Cu:
        goto L_02658C;
    case 0x00026252u: goto L_026252;
    case 0x00026264u: goto L_026264;
    case 0x000262FCu: goto L_0262FC;
    case 0x00026328u: goto L_026328;
    case 0x0002639Au: goto L_02639A;
    case 0x000263A2u: goto L_0263A2;
    case 0x000263ECu: goto L_0263EC;
    case 0x000265C4u: goto L_0265C4;
    case 0x000265D4u: goto L_0265D4;
    case 0x00026608u: goto L_026608;
    case 0x00026660u: goto L_026660;
    case 0x000266C2u: goto L_0266C2;
    case 0x0002677Cu: goto L_02677C;
    default:
        return -1;
    }

L_026252:
    push_word(m, r, 0x0005u);                                          /* 0x026252 move.w #$5, -(a7) */
    push_long(m, r, 0x0002625Au);                                      /* 0x026256 jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x02625A addq.l #$2, a7 */
    push_word(m, r, 0x0001u);                                          /* 0x02625C move.w #$1, -(a7) */
    push_long(m, r, 0x00026264u);                                      /* 0x026260 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_026264:
    r->a[7] += 2u;                                                     /* 0x026264 addq.l #$2, a7 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x30C0u);          /* 0x026266 move.b $30c0(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x03u); /* 0x02626A..0x02626E andi.b #$3, d0 ; bne.w $26bb4 */
    if ((uint8_t)r->d[0] != 0u) { r->pc = 0x00026BB4u; return 0; }
    wr8(m, a5 + 0x40EEu, (uint8_t)(rd8(m, a5 + 0x40EEu) + 0x01u));     /* 0x026272 addq.b #$1, $40ee(a5) */
    wr8(m, a5 + 0x40EEu, (uint8_t)(rd8(m, a5 + 0x40EEu) & 0x01u));     /* 0x026276 andi.b #$1, $40ee(a5) */
    wr8(m, a5 + 0x40ECu, 0u);                                          /* 0x02627C sf.b $40ec(a5) */
    push_long(m, r, 0x0002874Cu);                                      /* 0x026280 move.l #$2874c, -(a7) */
    push_word(m, r, 0x003Au);                                          /* 0x026286 move.w #$3a, -(a7) */
    push_long(m, r, 0x0002628Eu);                                      /* 0x02628A jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x02628E addq.l #$6, a7 */
    push_long(m, r, 0x00028608u);                                      /* 0x026290 move.l #$28608, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x026296 move.w #$3, -(a7) */
    push_long(m, r, 0x0002629Eu);                                      /* 0x02629A jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x02629E addq.l #$6, a7 */
    wr16(m, a5 + 0x40E4u, 0x5002u);                                    /* 0x0262A0 move.w #$5002, $40e4(a5) */
    wr16(m, a5 + 0x40E6u, 0x5004u);                                    /* 0x0262A6 move.w #$5004, $40e6(a5) */
    wr16(m, a5 + 0x40E8u, 0x9006u);                                    /* 0x0262AC move.w #$9006, $40e8(a5) */
    wr16(m, a5 + 0x40EAu, 0x9008u);                                    /* 0x0262B2 move.w #$9008, $40ea(a5) */
    wr8(m, a5 + 0x40DBu, 0x77u);                                       /* 0x0262B8 move.b #$77, $40db(a5) */
    wr16(m, a5 + 0x40E0u, 0x5300u);                                    /* 0x0262BE move.w #$5300, $40e0(a5) */
    r->d[0] = 0xFF100000u;                                             /* 0x0262C4 move.l #$ff100000, d0 */
    wr32(m, a5 - 0x7EECu, r->d[0]);                                    /* 0x0262CA move.l d0, -$7eec(a5) */
    wr32(m, a5 + 0x40F0u, r->d[0]);                                    /* 0x0262CE move.l d0, $40f0(a5) */
    wr32(m, a5 + 0x40F4u, r->d[0]);                                    /* 0x0262D2 move.l d0, $40f4(a5) */
    r->d[0] = 0x1200001Fu;                                             /* 0x0262D6 move.l #$1200001f, d0 */
    push_long(m, r, 0x000262E0u);                                      /* 0x0262DC jsr $2812.w */
    if (Kk_002812(m, r) < 0) return -1;
    r->d[0] = 0x1220001Fu;                                             /* 0x0262E0 move.l #$1220001f, d0 */
    push_long(m, r, 0x000262EAu);                                      /* 0x0262E6 jsr $2812.w */
    if (Kk_002812(m, r) < 0) return -1;
    r->d[0] = 0x0E60001Fu;                                             /* 0x0262EA move.l #$e60001f, d0 */
    push_long(m, r, 0x000262F4u);                                      /* 0x0262F0 jsr $2812.w */
    if (Kk_002812(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x0262F4 move.w #$1, -(a7) */
    push_long(m, r, 0x000262FCu);                                      /* 0x0262F8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0262FC:
    r->a[7] += 2u;                                                     /* 0x0262FC addq.l #$2, a7 */
    r->d[0] = 0x0E20001Fu;                                             /* 0x0262FE move.l #$e20001f, d0 */
    push_long(m, r, 0x00026308u);                                      /* 0x026304 jsr $2812.w */
    if (Kk_002812(m, r) < 0) return -1;
    r->d[0] = 0x0E40001Fu;                                             /* 0x026308 move.l #$e40001f, d0 */
    push_long(m, r, 0x00026312u);                                      /* 0x02630E jsr $2812.w */
    if (Kk_002812(m, r) < 0) return -1;
    r->d[0] = 0x0E00001Fu;                                             /* 0x026312 move.l #$e00001f, d0 */
    r->a[0] = 0x00028B42u;                                             /* 0x026318 lea.l $28b42(pc), a0 */
    push_long(m, r, 0x00026320u);                                      /* 0x02631C jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x026320 move.w #$1, -(a7) */
    push_long(m, r, 0x00026328u);                                      /* 0x026324 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_026328:
    r->a[7] += 2u;                                                     /* 0x026328 addq.l #$2, a7 */
    push_word(m, r, 0xC6E6u);                                          /* 0x02632A move.w #$c6e6, -(a7) */
    push_long(m, r, 0x00611350u);                                      /* 0x02632E pea.l $611350.l */
    push_long(m, r, 0x0010A34Au);                                      /* 0x026334 pea.l $10a34a.l */
    push_long(m, r, 0x0002633Eu);                                      /* 0x02633A jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x02633E adda.l #$a, a7 */
    push_word(m, r, 0xC4E2u);                                          /* 0x026344 move.w #$c4e2, -(a7) */
    push_long(m, r, 0x00610FD0u);                                      /* 0x026348 pea.l $610fd0.l */
    push_long(m, r, 0x0010A422u);                                      /* 0x02634E pea.l $10a422.l */
    push_long(m, r, 0x00026358u);                                      /* 0x026354 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x026358 adda.l #$a, a7 */
    push_word(m, r, 0xC4E4u);                                          /* 0x02635E move.w #$c4e4, -(a7) */
    push_long(m, r, 0x00610C50u);                                      /* 0x026362 pea.l $610c50.l */
    push_long(m, r, 0x0010A466u);                                      /* 0x026368 pea.l $10a466.l */
    push_long(m, r, 0x00026372u);                                      /* 0x02636E jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x026372 adda.l #$a, a7 */
    wr16(m, a5 + 0x40E4u, 0x7002u);                                    /* 0x026378 move.w #$7002, $40e4(a5) */
    wr16(m, a5 + 0x40E6u, 0x3008u);                                    /* 0x02637E move.w #$3008, $40e6(a5) */
    wr16(m, a5 + 0x40E8u, 0xB004u);                                    /* 0x026384 move.w #$b004, $40e8(a5) */
    wr16(m, a5 + 0x40EAu, 0xB006u);                                    /* 0x02638A move.w #$b006, $40ea(a5) */
    if (rd16(m, 0x001FFFFEu) != 0x0001u) goto L_0263A4;                /* 0x026390..0x026398 cmpi.w #$1, $1ffffe.l ; bne.b $263a4 */
L_02639A:
    push_word(m, r, 0x001Eu);                                          /* 0x02639A move.w #$1e, -(a7) */
    push_long(m, r, 0x000263A2u);                                      /* 0x02639E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0263A2:
    r->a[7] += 2u;                                                     /* 0x0263A2 addq.l #$2, a7 */
L_0263A4:
    push_long(m, r, 0x00029566u);                                      /* 0x0263A4 move.l #$29566, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x0263AA move.w #$3, -(a7) */
    push_long(m, r, 0x000263B2u);                                      /* 0x0263AE jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x0263B2 addq.l #$6, a7 */
    push_long(m, r, 0x00027552u);                                      /* 0x0263B4 move.l #$27552, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x0263BA move.w #$3, -(a7) */
    push_long(m, r, 0x000263C2u);                                      /* 0x0263BE jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x0263C2 addq.l #$6, a7 */
    push_long(m, r, 0x000274D0u);                                      /* 0x0263C4 move.l #$274d0, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x0263CA move.w #$3, -(a7) */
    push_long(m, r, 0x000263D2u);                                      /* 0x0263CE jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x0263D2 addq.l #$6, a7 */
    push_long(m, r, 0x0002751Cu);                                      /* 0x0263D4 move.l #$2751c, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x0263DA move.w #$3, -(a7) */
    push_long(m, r, 0x000263E2u);                                      /* 0x0263DE jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x0263E2 addq.l #$6, a7 */
    push_word(m, r, 0x010Eu);                                          /* 0x0263E4 move.w #$10e, -(a7) */
    push_long(m, r, 0x000263ECu);                                      /* 0x0263E8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0263EC:
    r->a[7] += 2u;                                                     /* 0x0263EC addq.l #$2, a7 */
    r->d[7] = 3u;                                                      /* 0x0263EE moveq #$3, d7 */
    r->d[6] = 0u;                                                      /* 0x0263F0 moveq #$0, d6 */
    if ((rd8(m, a5 + 0x40EEu) & 0x1u) != 0u) goto L_0263FC; /* 0x0263F2..0x0263F8 btst.b #$0, $40ee(a5) ; bne.b $263fc */
    r->d[6] = 4u;                                                      /* 0x0263FA moveq #$4, d6 */

L_0263FC:
    /* 0x0263FC..0x02641C */
    r->d[0] = r->d[6] & 0xFFu;
    r->d[0] = (r->d[0] >> 8) | (r->d[0] << 24);
    r->d[0] += 0x00027660u;
    push_long(m, r, r->d[0]);
    push_word(m, r, 0x003Au);
    push_long(m, r, 0x00026416u);
    if (Kk_000C56(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    return yield_frame(m, r, 0x0078u, 0x00026420u);

L_026420:
    /* 0x026420..0x026438 */
    r->a[7] += 2u;
    if ((uint16_t)r->d[7] == 3u) {
        push_word(m, r, 0x020Bu);
        push_long(m, r, 0x00026432u);
        if (sKk_096D0A(m, r) < 0)
            return -1;
        r->a[7] += 2u;
    }
    return yield_frame(m, r, 0x001Eu, 0x0002643Cu);

L_02643C:
    /* 0x02643C..0x026448 */
    r->a[7] += 2u;
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 1u));
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_0263FC;
    return yield_frame(m, r, 0x005Au, 0x0002644Cu);

L_02644C:
    /* 0x02644C..0x026492 */
    r->a[7] += 2u;
    r->d[0] = 0x1B00001Fu;
    r->a[0] = 0x00029142u;
    push_long(m, r, 0x0002645Cu);
    if (Kk_0027FA(m, r) < 0)
        return -1;
    r->d[0] = 0x0E80001Fu;
    r->a[0] = 0x00028E02u;
    push_long(m, r, 0x0002646Au);
    if (Kk_0027FA(m, r) < 0)
        return -1;
    wr8(m, a5 + 0x40DBu, 0x75u);
    wr16(m, a5 + 0x40E0u, 0x4300u);
    wr16(m, a5 + 0x40E4u, 0x7002u);
    wr16(m, a5 + 0x40E6u, 0x7004u);
    wr16(m, a5 + 0x40E8u, 0x5006u);
    wr16(m, a5 + 0x40EAu, 0x5008u);
    return yield_frame(m, r, 1u, 0x00026496u);

L_026496:
    /* 0x026496..0x0264B0 */
    r->a[7] += 2u;
    r->d[0] = 0x1260001Fu;
    r->a[0] = 0x00029142u;
    push_long(m, r, 0x000264A6u);
    if (Kk_0027FA(m, r) < 0)
        return -1;
    wr8(m, a5 + 0x40ECu, 1u);
    return yield_frame(m, r, 0x0036u, 0x000264B4u);

L_0264B4:
    /* 0x0264B4..0x026512 */
    r->a[7] += 2u;
    r->d[0] = 0x0E20001Fu;
    r->d[1] = 0x40010040u;
    r->a[0] = 0x00028B82u;
    push_long(m, r, 0x000264CAu);
    if (Kk_0028AA(m, r) < 0)
        return -1;
    r->d[0] = 0x0E40001Fu;
    r->d[1] = 0x40010040u;
    r->a[0] = 0x00028C02u;
    push_long(m, r, 0x000264DEu);
    if (Kk_0028AA(m, r) < 0)
        return -1;
    push_long(m, r, 0x000264E2u);
    if (Kk_0260EA(m, r) < 0)
        return -1;
    r->d[0] = 0xC4EC0001u;
    r->a[0] = 0x00612080u;
    r->d[1] = set_word(r->d[1], 0x01BFu);
    do {
        wr32(m, r->a[0], r->d[0]);
        r->a[0] += 4u;
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    push_long(m, r, 0x000291C2u);
    push_word(m, r, 0x003Au);
    push_long(m, r, 0x00026506u);
    if (Kk_000C56(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    wr8(m, a5 + 0x40ECu, 2u);
    return yield_frame(m, r, 0x00A2u, 0x00026516u);

L_026516:
    /* 0x026516..0x026528 */
    r->a[7] += 2u;
    push_word(m, r, 0x00ECu);
    push_long(m, r, 0x00026522u);
    if (sKk_096D0A(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    return yield_frame(m, r, 0x006Eu, 0x0002652Cu);

L_02652C:
    /* 0x02652C..0x026559 */
    r->a[7] += 2u;
    wr8(m, a5 + 0x40ECu, 3u);
    push_long(m, r, 0x00027994u);
    push_word(m, r, 0x003Au);
    push_long(m, r, 0x00026542u);
    if (Kk_000CDC(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    r->d[0] = 0x9B00001Fu;
    r->d[1] = 0x08180010u;
    push_long(m, r, 0x00026554u);
    if (Kk_0028AA(m, r) < 0)
        return -1;
    r->d[7] = 0x0000E0E0u;

L_02655A:
    /* 0x02655A..0x026588 */
    r->d[0] = set_word(r->d[0], 0x14BEu);
    r->d[2] = set_word(r->d[2], 0x00A0u);
    r->d[3] = set_word(r->d[3], 0x0020u);
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[7]);
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);
    r->d[4] = set_word(r->d[4], 0x7D00u);
    r->d[5] = set_word(r->d[5], 0x03B0u);
    push_long(m, r, r->d[7]);
    push_long(m, r, 0x0002657Au);
    if (Kk_003E3C(m, r) < 0)
        return -1;
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] -= 0x00002020u;
    if ((int32_t)r->d[7] >= 0)
        return yield_frame(m, r, 1u, 0x0002658Cu);
    /* 0x026590..0x0265C0 */
    r->d[0] = 0x0EA0001Fu;
    push_long(m, r, 0x0002659Au);
    if (Kk_002812(m, r) < 0)
        return -1;
    r->d[0] = 0xC6EA0001u;
    r->a[0] = 0x00613800u;
    r->d[1] = set_word(r->d[1], 0x01BFu);
    do {
        wr32(m, r->a[0], r->d[0]);
        r->a[0] += 4u;
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    push_long(m, r, 0x000265B4u);
    if (Kk_026106(m, r) < 0)
        return -1;
    wr32(m, a5 - 0x7EBCu, 0x00F00000u);
    return yield_frame(m, r, 1u, 0x000265C4u);

L_02658C:
    /* 0x02658C addq.l #$2, a7; 0x02658E bra.b $2655a */
    r->a[7] += 2u;
    goto L_02655A;

L_0265C4:
    r->a[7] += 2u;                                                     /* 0x0265C4 addq.l #$2, a7 */
    wr16(m, a5 + 0x40EAu, 0x300Au);                                    /* 0x0265C6 move.w #$300a, $40ea(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x0265CC move.w #$1, -(a7) */
    push_long(m, r, 0x000265D4u);                                      /* 0x0265D0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0265D4:
    r->a[7] += 2u;                                                     /* 0x0265D4 addq.l #$2, a7 */
    push_word(m, r, 0xC4E6u);                                          /* 0x0265D6 move.w #$c4e6, -(a7) */
    push_long(m, r, 0x00611350u);                                      /* 0x0265DA pea.l $611350.l */
    push_long(m, r, 0x0010A356u);                                      /* 0x0265E0 pea.l $10a356.l */
    push_long(m, r, 0x000265EAu);                                      /* 0x0265E6 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x0265EA adda.l #$a, a7 */
    push_long(m, r, 0x0002795Au);                                      /* 0x0265F0 move.l #$2795a, -(a7) */
    push_word(m, r, 0x003Au);                                          /* 0x0265F6 move.w #$3a, -(a7) */
    push_long(m, r, 0x000265FEu);                                      /* 0x0265FA jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x0265FE addq.l #$6, a7 */
    push_word(m, r, 0x0001u);                                          /* 0x026600 move.w #$1, -(a7) */
    push_long(m, r, 0x00026608u);                                      /* 0x026604 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_026608:
    r->a[7] += 2u;                                                     /* 0x026608 addq.l #$2, a7 */
    r->d[0] = 0x0EA0001Fu;                                             /* 0x02660A move.l #$ea0001f, d0 */
    /* DATA 0x0288E0-0x02895F: Palette source for $26614. D0 selects 32 words of $FFFE. The adjacent bank repeats $F008 32 times before the next palette at $28960. */
    r->a[0] = 0x000288E0u;                                             /* 0x026610 lea.l $288e0(pc), a0 */
    push_long(m, r, 0x00026618u);                                      /* 0x026614 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
    wr32(m, a5 - 0x7EBCu, 0u);                                         /* 0x026618 clr.l -$7ebc(a5) */
    push_long(m, r, 0x00027B6Eu);                                      /* 0x02661C move.l #$27b6e, -(a7) */
    push_word(m, r, 0x003Au);                                          /* 0x026622 move.w #$3a, -(a7) */
    push_long(m, r, 0x0002662Au);                                      /* 0x026626 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x02662A addq.l #$6, a7 */
    push_long(m, r, 0x01027B6Eu);                                      /* 0x02662C move.l #$1027b6e, -(a7) */
    push_word(m, r, 0x003Au);                                          /* 0x026632 move.w #$3a, -(a7) */
    push_long(m, r, 0x0002663Au);                                      /* 0x026636 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x02663A addq.l #$6, a7 */
    push_long(m, r, 0x02027B6Eu);                                      /* 0x02663C move.l #$2027b6e, -(a7) */
    push_word(m, r, 0x003Au);                                          /* 0x026642 move.w #$3a, -(a7) */
    push_long(m, r, 0x0002664Au);                                      /* 0x026646 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x02664A addq.l #$6, a7 */
    push_word(m, r, 0x00EDu);                                          /* 0x02664C move.w #$ed, -(a7) */
    push_long(m, r, 0x00026656u);                                      /* 0x026650 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x026656 addq.l #$2, a7 */
    push_word(m, r, 0x0001u);                                          /* 0x026658 move.w #$1, -(a7) */
    push_long(m, r, 0x00026660u);                                      /* 0x02665C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_026660:
    r->a[7] += 2u;                                                     /* 0x026660 addq.l #$2, a7 */
    wr16(m, a5 + 0x40E4u, 0x7002u);                                    /* 0x026662 move.w #$7002, $40e4(a5) */
    wr16(m, a5 + 0x40E6u, 0x7004u);                                    /* 0x026668 move.w #$7004, $40e6(a5) */
    wr16(m, a5 + 0x40E8u, 0x5006u);                                    /* 0x02666E move.w #$5006, $40e8(a5) */
    wr16(m, a5 + 0x40EAu, 0xB008u);                                    /* 0x026674 move.w #$b008, $40ea(a5) */
    push_long(m, r, 0x0002667Eu);                                      /* 0x02667A jsr $26106(pc) */
    if (Kk_026106(m, r) < 0) return -1;
    r->d[6] = 0u;                                                      /* 0x02667E moveq #$0, d6 */
    r->d[7] = set_word(r->d[7], 0x012Bu);                              /* 0x026680 move.w #$12b, d7 */
L_026684:
    r->d[2] = set_word(r->d[2], 0x0100u);                              /* 0x026684 move.w #$100, d2 */
    r->a[0] = 0x006137D0u;                                             /* 0x026688 lea.l $6137d0.l, a0 */
    if ((uint16_t)r->d[6] == 0u) goto L_02669A;                        /* 0x02668E..0x026690 tst.w d6 ; beq.b $2669a */
    r->d[2] = 0u;                                                      /* 0x026692 moveq #$0, d2 */
    r->a[0] = 0x00613FD0u;                                             /* 0x026694 lea.l $613fd0.l, a0 */
L_02669A:
    wr16(m, a5 - 0x7EBCu, (uint16_t)r->d[2]);                          /* 0x02669A move.w d2, -$7ebc(a5) */
    push_word(m, r, 0xC4E8u);                                          /* 0x02669E move.w #$c4e8, -(a7) */
    push_long(m, r, r->a[0]);                                          /* 0x0266A2 move.l a0, -(a7) */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                       /* 0x0266A4 swap d6 */
    push_long(m, r, rd32(m, 0x000267A6u + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u)); /* 0x0266A6 move.l $fe(a16, d6.w * 4), -(a7) */
    ;                                                                  /* 0x0266AC nop  */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                       /* 0x0266AE swap d6 */
    push_long(m, r, 0x000266B4u);                                      /* 0x0266B0 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x0266B4 adda.l #$a, a7 */
    push_word(m, r, 0x0001u);                                          /* 0x0266BA move.w #$1, -(a7) */
    push_long(m, r, 0x000266C2u);                                      /* 0x0266BE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0266C2:
    r->a[7] += 2u;                                                     /* 0x0266C2 addq.l #$2, a7 */
    r->d[6] -= 0x00008000u;                                            /* 0x0266C4..0x0266CA subi.l #$8000, d6 ; bpl.b $266d2 */
    if ((int32_t)r->d[6] >= 0) goto L_0266D2;
    r->d[6] += 0x00030000u;                                            /* 0x0266CC addi.l #$30000, d6 */
L_0266D2:
    if ((uint16_t)r->d[7] != 0x0008u) goto L_026700;                   /* 0x0266D2..0x0266D6 cmpi.w #$8, d7 ; bne.b $26700 */
    wr8(m, a5 + 0x40ECu, 0xFFu);                                       /* 0x0266D8 move.b #$ff, $40ec(a5) */
    push_word(m, r, 0x00EEu);                                          /* 0x0266DE move.w #$ee, -(a7) */
    push_long(m, r, 0x000266E8u);                                      /* 0x0266E2 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x0266E8 addq.l #$2, a7 */
    push_word(m, r, 0x00EFu);                                          /* 0x0266EA move.w #$ef, -(a7) */
    push_long(m, r, 0x000266F4u);                                      /* 0x0266EE jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x0266F4 addq.l #$2, a7 */
    push_word(m, r, 0x0015u);                                          /* 0x0266F6 move.w #$15, -(a7) */
    push_long(m, r, 0x000266FEu);                                      /* 0x0266FA jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x0266FE addq.l #$2, a7 */
L_026700:
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x026700 dbra d7, $26684 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_026684;
    r->d[0] = 0x8E80001Fu;                                             /* 0x026704 move.l #$8e80001f, d0 */
    r->d[1] = 0x0C150010u;                                             /* 0x02670A move.l #$c150010, d1 */
    push_long(m, r, 0x00026714u);                                      /* 0x026710 jsr $28aa.w */
    if (Kk_0028AA(m, r) < 0) return -1;
    r->a[0] = 0x00620800u;                                             /* 0x026714 lea.l $620800.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0006u);                              /* 0x02671A move.w #$6, d0 */
    push_long(m, r, 0x00026724u);                                      /* 0x02671E jsr $29da8.l */
    if (Kk_029DA8(m, r) < 0) return -1;
    wr8(m, a5 + 0x40D8u, 0x06u);                                       /* 0x026724 move.b #$6, $40d8(a5) */
    r->d[5] = 0u;                                                      /* 0x02672A moveq #$0, d5 */
    r->d[4] = 0x40u;                                                   /* 0x02672C moveq #$40, d4 */
    r->d[7] = set_word(r->d[7], 0x000Bu);                              /* 0x02672E move.w #$b, d7 */
L_026732:
    push_long(m, r, r->d[7]);                                          /* 0x026732 movem.l d4-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, 0x0002673Au);                                      /* 0x026736 jsr $267b2(pc) */
    if (Kk_0267B2(m, r) < 0) return -1;
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x02673A movem.l (a7)+, d4-d7 */
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = set_word(r->d[2], 0x0100u);                              /* 0x02673E move.w #$100, d2 */
    r->a[0] = 0x006137D0u;                                             /* 0x026742 lea.l $6137d0.l, a0 */
    if ((uint16_t)r->d[6] == 0u) goto L_026754;                        /* 0x026748..0x02674A tst.w d6 ; beq.b $26754 */
    r->d[2] = 0u;                                                      /* 0x02674C moveq #$0, d2 */
    r->a[0] = 0x00613FD0u;                                             /* 0x02674E lea.l $613fd0.l, a0 */
L_026754:
    wr16(m, a5 - 0x7EBCu, (uint16_t)r->d[2]);                          /* 0x026754 move.w d2, -$7ebc(a5) */
    push_word(m, r, 0xC4E8u);                                          /* 0x026758 move.w #$c4e8, -(a7) */
    push_long(m, r, r->a[0]);                                          /* 0x02675C move.l a0, -(a7) */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                       /* 0x02675E swap d6 */
    push_long(m, r, rd32(m, 0x000267A6u + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u)); /* 0x026760 move.l $267a6(pc, d6.w), -(a7) */
    ;                                                                  /* 0x026764 nop  */
    ;                                                                  /* 0x026766 nop  */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                       /* 0x026768 swap d6 */
    push_long(m, r, 0x0002676Eu);                                      /* 0x02676A jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x02676E adda.l #$a, a7 */
    push_word(m, r, 0x0001u);                                          /* 0x026774 move.w #$1, -(a7) */
    push_long(m, r, 0x0002677Cu);                                      /* 0x026778 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_02677C:
    r->a[7] += 2u;                                                     /* 0x02677C addq.l #$2, a7 */
    r->d[6] -= 0x00008000u;                                            /* 0x02677E..0x026784 subi.l #$8000, d6 ; bpl.b $2678c */
    if ((int32_t)r->d[6] >= 0) goto L_02678C;
    r->d[6] += 0x00030000u;                                            /* 0x026786 addi.l #$30000, d6 */
L_02678C:
    r->d[0] = r->d[4];                                                 /* 0x02678C move.l d4, d0 */
    r->d[0] = (uint32_t)(r->d[0] >> 1);                                /* 0x02678E lsr.l #$1, d0 */
    r->d[4] += r->d[0];                                                /* 0x026790 add.l d0, d4 */
    r->d[5] += r->d[4];                                                /* 0x026792 add.l d4, d5 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x026794 dbra d7, $26732 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_026732;
    push_word(m, r, 0x0015u);                                          /* 0x026798 move.w #$15, -(a7) */
    push_long(m, r, 0x000267A0u);                                      /* 0x02679C jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x0267A0 addq.l #$2, a7 */
    { r->pc = 0x00026818u; return Kk_026818(m, r); }                   /* 0x0267A2 bra.w $26818 */
}
