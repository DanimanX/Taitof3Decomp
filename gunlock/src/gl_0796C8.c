/* ROM 0x0796C8: multi-phase walker/turret enemy ($40=0 main body, $40=1 drone, $40=2 pod launcher) */
#include "gl_auto.h"

/* ROM 0x009E4E: sine table lookup (angle byte D0 -> signed 32-bit in D0, A0 = 0x009EF6) */
static void sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx;
    int16_t val;

    r->a[0] = 0x00009EF6u;                         /* 0x009E4E lea.l $9ef6(pc),a0 */
    idx = (uint16_t)(r->d[0] & 0x00FFu);           /* 0x009E52 andi.w #$ff,d0 */
    val = (int16_t)rd16(m, r->a[0] + ((uint32_t)idx << 1)); /* 0x009E56 */
    r->d[0] = (uint32_t)(int32_t)val;              /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                 /* 0x009E5C rts */
}

/* ROM 0x009E5E: cosine table lookup (angle byte D0 -> signed 32-bit in D0, A0 = 0x009F76) */
static void sub_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx;
    int16_t val;

    r->a[0] = 0x00009F76u;                         /* 0x009E5E lea.l $9f76(pc),a0 */
    idx = (uint16_t)(r->d[0] & 0x00FFu);           /* 0x009E62 andi.w #$ff,d0 */
    val = (int16_t)rd16(m, r->a[0] + ((uint32_t)idx << 1)); /* 0x009E66 */
    r->d[0] = (uint32_t)(int32_t)val;              /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                 /* 0x009E6C rts */
}

static uint32_t divs_w_op(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1)) {
        return dividend;
    }
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % (int32_t)divisor;
    return (((uint32_t)(uint16_t)(int16_t)rem) << 16) | (uint16_t)(int16_t)q;
}

/* ROM 0x02A0D4: project (D0, D1) through layer-1 camera at A5-0x4100 -> screen (D0.w, D1.w) */
static void sub_02A0D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t d2w = (int16_t)rd16(m, a5 - 0x40FCu);  /* 0x02A0D4 move.w -$40fc(a5),d2 */

    r->d[2] = set_word(r->d[2], (uint16_t)d2w);
    r->d[0] = divs_w_op(r->d[0], d2w);             /* 0x02A0D8 divs.w d2,d0 */
    r->d[1] -= rd32(m, a5 - 0x4100u);              /* 0x02A0DA sub.l -$4100(a5),d1 */
    r->d[1] = divs_w_op(r->d[1], d2w);             /* 0x02A0DE divs.w d2,d1 */
    r->a[7] += 4u;                                 /* 0x02A0E0 rts */
}

/* ROM 0x047DEA: initialize animation descriptor at A3 from tables 0x047ECC (D1) / 0x047EEC (D0) */
static void sub_047DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0;

    wr16(m, a3, 0xFFFFu);                          /* 0x047DEA move.w #$ffff,(a3) */
    wr32(m, a3 + 0x0Cu, rd32(m, 0x00047ECCu + (uint32_t)((int32_t)(int16_t)r->d[1] * 4))); /* 0x047DEE */
    a0 = rd32(m, 0x00047EECu + (uint32_t)((int32_t)(int16_t)r->d[0] * 4)); /* 0x047DF6 */
    wr32(m, a3 + 0x08u, rd32(m, a0));              /* 0x047DFC move.l (a0)+,$8(a3) */
    a0 += 4u;
    wr16(m, a3 + 0x02u, rd16(m, a0));              /* 0x047E00 move.w (a0)+,$2(a3) */
    a0 += 2u;
    wr32(m, a3 + 0x04u, a0);                       /* 0x047E04 move.l a0,$4(a3) */
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x047E08 rts */
}

/* ROM 0x047E0A: offset polar vector by Gl_04B65C and advance anim via Gl_047E32 */
static int sub_047E0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x00047E10u);                  /* 0x047E0A jsr $4b65c.l */
    if (Gl_04B65C(m, r) < 0) {
        return -1;
    }
    r->d[0] += rd32(m, a4 + 0x08u);                /* 0x047E10 add.l $8(a4),d0 */
    r->d[1] += rd32(m, a4 + 0x0Cu);                /* 0x047E14 add.l $c(a4),d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                 /* 0x047E18 move.l $10(a4),d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x047E1C move.w $46(a4),d3 */
    return Gl_047E32(m, r);                        /* 0x047E20 bra.b $47e32 */
}

/* ROM 0x0B55EA: copy staging sound packet into DPRAM ring */
static void write_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t return_pc,
                               uint16_t *index, uint16_t header, const uint8_t *payload)
{
    uint32_t staging = r->a[5] + 0x7122u;
    unsigned count = header >> 8;

    wr16(m, staging, header);
    for (unsigned i = 0; i < count - 2u; ++i) {
        wr8(m, staging + 2u + i, payload[i]);
    }
    push_long(m, r, return_pc);
    for (unsigned i = 0; i < count; ++i) {
        wr8(m, 0x00C00000u + *index, rd8(m, staging + i));
        *index = (uint16_t)((*index + 1u) & 0x03FFu);
    }
    r->a[7] += 4u;
}

/* ROM 0x0B574E: queue replacement and setup packets for sound effect */
static void queue_sound_effect(const f3mem_t *m, f3regs_t *r,
                               uint16_t *index, uint32_t effect)
{
    uint8_t bank = rd8(m, effect);
    uint8_t channel = rd8(m, effect + 2u);
    uint16_t slot_offset = (uint16_t)((bank - 1u) * 8u);
    uint32_t slot;
    uint8_t current, replacement;

    slot_offset = (slot_offset & 0xFF00u) | (uint8_t)(slot_offset + channel);
    slot = r->a[5] + 0x7075u + (uint32_t)(int16_t)slot_offset;
    push_long(m, r, slot);
    current = rd8(m, slot);
    replacement = rd8(m, effect + 5u);
    if (current != 0u) {
        const uint8_t payload[] = { bank, channel, current };
        write_sound_packet(m, r, 0x000B577Eu, index, 0x058Fu, payload);
    }
    {
        const uint8_t setup[] = { bank, channel, rd8(m, effect + 3u), rd8(m, effect + 4u) };
        write_sound_packet(m, r, 0x000B5798u, index, 0x068Du, setup);
    }
    {
        const uint8_t start[] = { bank, channel, replacement, rd8(m, effect + 1u) };
        write_sound_packet(m, r, 0x000B57B2u, index, 0x068Eu, start);
    }
    wr8(m, rd32(m, r->a[7]), replacement);
    r->a[7] += 8u;
}

/* ROM 0x0B562A: conditional sound command */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry_sp = r->a[7];
    int16_t command;

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 &&
        (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }

    for (int i = 2; i >= 0; --i) {
        push_long(m, r, r->a[i]);
    }
    for (int i = 2; i >= 0; --i) {
        push_long(m, r, r->d[i]);
    }

    command = (int16_t)rd16(m, entry_sp + 4u);
    if (rd8(m, a5 + 0x70A0u) == 0u && command >= 0 &&
        command <= (int16_t)rd16(m, 0x000B5EB4u)) {
        uint16_t index = rd16(m, 0x00C00480u) >> 1;
        uint32_t table = rd32(m, a5 + 0x709Cu);
        uint32_t descriptor = rd32(m, table + (uint32_t)command * 4u);
        uint8_t kind = rd8(m, descriptor);
        if (kind != 2u) {
            return -1;
        }
        push_long(m, r, 0x000B5682u);
        queue_sound_effect(m, r, &index, descriptor + 1u);
        wr16(m, 0x00C00480u, (uint16_t)(index * 2u));
    }

    r->a[7] = entry_sp + 4u;
    return 0;
}

/* ROM 0x07A008: update split/opening door gap A4+0x70 and render upper/lower halves */
static int sub_07A008(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((int8_t)rd8(m, a4 + 0x74u) < 0) {        /* 0x07A008 tst.b $74(a4) ; bpl $7a010 */
        r->a[7] += 4u;                             /* 0x07A00E rts */
        return 0;
    }
    if ((int8_t)rd8(m, a4 + 0x78u) < 0) {        /* 0x07A010 tst.b $78(a4) ; bmi $7a088 */
        int32_t v = (int32_t)rd32(m, a4 + 0x70u) - 0x3000; /* 0x07A088..0x07A08C */
        if (v < 0) {                               /* 0x07A092 bpl $7a096 */
            v = 0;                                 /* 0x07A094 moveq #$0,d0 */
        }
        r->d[0] = (uint32_t)v;
        wr32(m, a4 + 0x70u, (uint32_t)v);          /* 0x07A096 move.l d0,$70(a4) */
    } else if (rd32(m, a4 + 0x70u) == 0x00220000u) { /* 0x07A016 cmpi.l #$220000,$70(a4) ; bne */
        wr8(m, a4 + 0x78u, 0xFFu);                 /* 0x07A020 st.b $78(a4) */
    } else if ((int8_t)rd8(m, a4 + 0x75u) < 0) {   /* 0x07A028 tst.b $75(a4) ; bpl $7a084 */
        uint32_t d0 = rd32(m, a4 + 0x70u);         /* 0x07A02E move.l $70(a4),d0 */
        r->d[0] = d0;
        if (d0 == 0u) {                            /* 0x07A032 beq */
            push_word(m, r, 0x004Au);              /* 0x07A034 move.w #$4a,-(a7) */
            push_long(m, r, 0x0007A03Eu);          /* 0x07A038 jsr $b562a.l */
            if (sub_0B562A(m, r) < 0) {
                return -1;
            }
            r->a[7] += 2u;                         /* 0x07A03E addq.l #$2,a7 */
            wr32(m, a4 + 0x70u, 0x00010000u);      /* 0x07A040 move.l #$10000,$70(a4) */
        } else {
            int32_t d1 = (int32_t)(0x00220000u - d0) >> 5; /* 0x07A04A..0x07A052 */
            if (d1 > 0xA000) {                     /* 0x07A054 cmpi.l #$a000,d1 ; ble */
                d1 = 0xA000;                       /* 0x07A05C */
            }
            if (d1 < 0x1000) {                     /* 0x07A062 cmpi.l #$1000,d1 ; bge */
                d1 = 0x1000;                       /* 0x07A06A */
            }
            r->d[1] = (uint32_t)d1;
            d0 += (uint32_t)d1;                    /* 0x07A070 add.l d1,d0 */
            if ((int32_t)d0 >= 0x00220000) {       /* 0x07A072 cmpi.l #$220000,d0 ; blt */
                d0 = 0x00220000u;                  /* 0x07A07A */
            }
            r->d[0] = d0;
            wr32(m, a4 + 0x70u, d0);               /* 0x07A080 move.l d0,$70(a4) */
        }
    }

    /* 0x07A09A */
    r->d[3] = set_word(r->d[3], 0x0068u);          /* 0x07A09A move.w #$68,d3 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x07A09E movem.w $48(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x70u))); /* 0x07A0A4 add.w $70(a4),d1 */
    r->a[0] = 0x000C4ACEu;                         /* 0x07A0A8 lea.l $c4ace.l,a0 */
    push_long(m, r, 0x0007A0B4u);                  /* 0x07A0AE jsr $2a454.l */
    Gl_02A454(m, r);
    wr16(m, a4 + 0x76u, (uint16_t)r->d[1]);        /* 0x07A0B4 move.w d1,$76(a4) */
    if ((int16_t)r->d[1] < (int16_t)0xFF40u) {     /* 0x07A0B8 cmpi.w #$ff40,d1 ; bge $7a0c2 */
        wr8(m, a4 + 0x74u, 0xFFu);                 /* 0x07A0BE st.b $74(a4) */
    }
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x07A0C2 movem.w $48(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a4 + 0x70u))); /* 0x07A0C8 sub.w $70(a4),d1 */
    r->a[0] = 0x000C4AD4u;                         /* 0x07A0CC lea.l $c4ad4.l,a0 */
    return Gl_02A454(m, r);                        /* 0x07A0D2 jmp $2a454.l */
}

/* ROM 0x079CCC: prepare shadow sprite parameters for layer entry A1 */
static void sub_079CCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1 = r->a[1];
    int16_t d1w = (int16_t)(rd16(m, a1 + 0x11u) + 0x0100u); /* 0x079CD2..0x079CD6 */
    uint32_t d4 = divs_w_op(0x00014000u, d1w);     /* 0x079CCC..0x079CDA */
    int16_t d4w = (int16_t)(-(int16_t)d4 + 0x0100); /* 0x079CDC..0x079CDE */

    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    if (d4w < 0) {                                 /* 0x079CE2 bpl $79ce6 */
        r->d[4] = 0u;                              /* 0x079CE4 moveq #$0,d4 */
    } else {
        r->d[4] = set_word(d4, (uint16_t)d4w);
    }
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x079CE6 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = 0u;                                  /* 0x079CEC moveq #$0,d3 */
    r->a[0] = 0x000C2762u;                         /* 0x079CEE lea.l $c2762.l,a0 */
    r->a[7] += 4u;                                 /* 0x079CF4 rts */
}

/* ROM 0x079C8E: project shadows onto active background layers */
static int sub_079C8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[1] = a5 - 0x4724u;                        /* 0x079C8E */
    if (rd8(m, r->a[1] + 0x30u) != 0u) {           /* 0x079C92 tst.b $30(a1) ; beq */
        push_long(m, r, 0x00079C9Cu);
        sub_079CCC(m, r);
        push_long(m, r, 0x00079CA2u);
        Gl_02B394(m, r);
    }
    r->a[1] = a5 - 0x4524u;                        /* 0x079CA2 */
    if (rd8(m, r->a[1] + 0x30u) != 0u) {           /* 0x079CA6 */
        push_long(m, r, 0x00079CB0u);
        sub_079CCC(m, r);
        push_long(m, r, 0x00079CB6u);
        Gl_02B58C(m, r);
    }
    r->a[1] = a5 - 0x4124u;                        /* 0x079CB6 */
    if (rd8(m, r->a[1] + 0x30u) != 0u) {           /* 0x079CBA */
        push_long(m, r, 0x00079CC4u);
        sub_079CCC(m, r);
        return Gl_02B97C(m, r);                    /* 0x079CC4 jmp $2b97c.l */
    }
    r->a[7] += 4u;                                 /* 0x079CCA rts */
    return 0;
}

/* ROM 0x079BD0: tick hit check, render body + shadow, bounds-check and fire */
static int sub_079BD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d3w;
    int16_t d4w;
    uint32_t d4;

    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u)); /* 0x079BD0 addq.w #$1,$60(a4) */
    if ((int8_t)rd8(m, a4 + 0x75u) < 0) {          /* 0x079BD4 tst.b $75(a4) ; bpl $79c02 */
        r->a[0] = a4 + 0x3Cu;                      /* 0x079BDA jsr $307f4.l (lea $3c(a4),a0 + Gl_0307F8) */
        push_long(m, r, 0x00079BE0u);
        Gl_0307F8(m, r);
        if ((uint16_t)r->d[1] != 0u) {             /* 0x079BE0 beq $79c02 */
            uint16_t dmg = (uint16_t)(r->d[1] & 0x3FFFu);
            int16_t hp;
            r->d[0] = set_word(r->d[0], dmg);
            hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg); /* 0x079BE8 sub.w d0,$36(a4) */
            wr16(m, a4 + 0x36u, (uint16_t)hp);
            if (hp < 0) {                          /* 0x079BEC bmi $79cf6 */
                return -1;                         /* 0x079CF6 (no capture reaches it yet, not counted) */
            }
            if (rd16(m, a5 - 0x7F62u) != 0u) {     /* 0x079BF0 tst.w -$7f62(a5) ; beq $79c02 */
                d3w = (uint16_t)((rd16(m, a4 + 0x46u) & 0x00C0u) + 2u); /* 0x079BF6..0x079BFE */
                goto have_d3;
            }
        }
    }
    d3w = rd16(m, a4 + 0x46u);                     /* 0x079C02 move.w $46(a4),d3 */

have_d3:
    r->d[3] = set_word(r->d[3], d3w);
    {
        int16_t d1w = (int16_t)(rd16(m, a4 + 0x11u) + 0x0100u); /* 0x079C0C..0x079C10 */
        r->d[1] = set_word(r->d[1], (uint16_t)d1w);
        d4 = divs_w_op(0x00014000u, d1w);          /* 0x079C06..0x079C14 */
        d4w = (int16_t)(-(int16_t)d4 + 0x0100);    /* 0x079C16..0x079C18 */
        if (d4w < 0) {                             /* 0x079C1C bpl $79c20 */
            r->d[4] = 0u;                          /* 0x079C1E moveq #$0,d4 */
            d4w = 0;
        } else {
            r->d[4] = set_word(d4, (uint16_t)d4w);
        }
        wr16(m, a4 + 0x44u, (uint16_t)d4w);        /* 0x079C20 move.w d4,$44(a4) */
    }
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x079C24 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->a[0] = 0x000C2762u;                         /* 0x079C2A lea.l $c2762.l,a0 */
    push_long(m, r, 0x00079C36u);                  /* 0x079C30 jsr $29f3a.l */
    Gl_029F3A(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);        /* 0x079C36 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    if ((int8_t)rd8(m, a4 + 0x40u) < 0) {          /* 0x079C3C tst.b $40(a4) ; bpl $79c48 */
        push_long(m, r, 0x00079C46u);              /* 0x079C42 jsr $79c8e(pc) */
        sub_079C8E(m, r);
    } else {
        r->d[4] = set_word(r->d[4], 0x0060u);      /* 0x079C48 move.w #$60,d4 */
        r->d[0] = rd32(m, a4 + 0x08u);             /* 0x079C4C movem.l $8(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        push_long(m, r, 0x00079C58u);              /* 0x079C52 jsr $2b97c.l */
        Gl_02B97C(m, r);
    }

    {
        uint16_t ux = (uint16_t)(rd16(m, a4 + 0x24u) + 0x00F0u); /* 0x079C58..0x079C5C */
        r->d[0] = set_word(r->d[0], ux);
        if (ux > 0x01E0u) {                        /* 0x079C60 cmpi.w #$1e0,d0 ; bhi $79fdc */
            goto L_079FDC;
        }
        {
            uint16_t uy = (uint16_t)(rd16(m, a4 + 0x26u) + 0x0120u); /* 0x079C68..0x079C6C */
            r->d[0] = set_word(r->d[0], uy);
            if (uy > 0x0240u) {                    /* 0x079C70 cmpi.w #$240,d0 ; bhi $79fdc */
                goto L_079FDC;
            }
        }
    }

    if ((int8_t)rd8(m, a4 + 0x75u) >= 0) {         /* 0x079C78 tst.b $75(a4) ; bmi $79c80 */
        r->a[7] += 4u;                             /* 0x079C7E rts */
        return 0;
    }
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x44u)); /* 0x079C80 move.w $44(a4),d4 */
    r->d[2] = set_word(r->d[2], 0x0005u);          /* 0x079C84 move.w #$5,d2 */
    return Gl_03058A(m, r);                        /* 0x079C88 jmp $3058a.l */

L_079FDC:
    r->a[0] = a4 + 0x3Cu;                          /* 0x079FDC jsr $30880.l */
    push_long(m, r, 0x00079FE2u);
    Gl_030884(m, r);
    wr8(m, a4 + 0x62u, 0xFFu);                     /* 0x079FE2 st.b $62(a4) */
    wr16(m, a4 + 0x60u, 0x001Eu);                  /* 0x079FE6 move.w #$1e,$60(a4) */
    wr32(m, a4 + 0x04u, 0x00079FF4u);              /* 0x079FEC move.l #$79ff4,$4(a4) */
    if ((int8_t)rd8(m, a4 + 0x74u) < 0) {          /* 0x079FF4 tst.b $74(a4) ; bpl $7a000 */
        int16_t c60 = (int16_t)(rd16(m, a4 + 0x60u) - 1u); /* 0x079FFA subq.w #$1,$60(a4) */
        wr16(m, a4 + 0x60u, (uint16_t)c60);
        if (c60 < 0) {                             /* 0x079FFE bmi $7a004 */
            wr16(m, a4, 0u);                       /* 0x07A004 clr.w (a4) */
            r->a[7] += 4u;                         /* 0x07A006 rts */
            return 0;
        }
    }
    return sub_07A008(m, r);                       /* 0x07A000 bra.w $7a008 */
}

/* ROM 0x07A654: position/draw one pod segment at (A3) with angle byte D5 and radius D7 */
static int sub_07A654(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];
    int16_t d7w = (int16_t)r->d[7];
    int32_t x, y;
    int8_t st;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[5] & 0xFFu); /* 0x07A654 move.b d5,d0 */
    push_long(m, r, 0x0007A65Cu);                  /* 0x07A656 jsr $9e4e.l */
    sub_009E4E(m, r);
    y = ((int32_t)(int16_t)r->d[0] * (int32_t)d7w) >> 6; /* 0x07A65C..0x07A65E */
    r->d[1] = (uint32_t)y;                         /* 0x07A660 move.l d0,d1 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[5] & 0xFFu); /* 0x07A662 move.b d5,d0 */
    push_long(m, r, 0x0007A66Au);                  /* 0x07A664 jsr $9e5e.l */
    sub_009E5E(m, r);
    x = ((int32_t)(int16_t)r->d[0] * (int32_t)d7w) >> 6; /* 0x07A66A..0x07A66C */
    r->d[0] = (uint32_t)x + rd32(m, a4 + 0x08u);   /* 0x07A66E add.l $8(a4),d0 */
    r->d[1] = (uint32_t)y + rd32(m, a4 + 0x0Cu);   /* 0x07A672 add.l $c(a4),d1 */

    st = (int8_t)rd8(m, a3);                       /* 0x07A676 tst.b (a3) */
    if (st == 0) {                                 /* 0x07A678 beq $7a694 */
        r->a[7] += 4u;                             /* 0x07A694 rts */
        return 0;
    }
    if (st < 0) {                                  /* 0x07A67A bpl $7a696 */
        r->d[2] = rd32(m, a4 + 0x10u);             /* 0x07A67C move.l $10(a4),d2 */
        r->a[0] = 0x000C0BCAu;                     /* 0x07A680 lea.l $c0bca.l,a0 */
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x6Cu)); /* 0x07A686 move.w $6c(a4),d5 */
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x07A68A move.w $46(a4),d3 */
        return Gl_029B76(m, r);                    /* 0x07A68E jmp $29b76.l */
    }
    return -1;                                     /* 0x07A696 (no capture reaches it yet, not counted) */
}

int Gl_0796C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t type40 = rd8(m, a4 + 0x40u);           /* 0x0796C8 move.b $40(a4),d0 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | type40;

    if (type40 == 1u) {                            /* 0x0796CC..0x0796D0 */
        /* 0x07A0D8 */
        uint32_t a0;
        wr16(m, a4 + 0x46u, 0x0026u);              /* 0x07A0D8 move.w #$26,$46(a4) */
        wr8(m, a4 + 0x62u, 0u);                    /* 0x07A0DE sf.b $62(a4) */
        r->d[0] = 0u;                              /* 0x07A0E2 moveq #$0,d0 */
        wr16(m, a4 + 0x60u, 0u);                   /* 0x07A0E4 */
        wr32(m, a4 + 0x64u, 0u);                   /* 0x07A0E8 */
        wr32(m, a4 + 0x18u, 0u);                   /* 0x07A0EC */
        wr32(m, a4 + 0x1Cu, 0u);                   /* 0x07A0F0 */
        wr32(m, a4 + 0x20u, 0u);                   /* 0x07A0F4 */
        wr16(m, a4 + 0x36u, 0x003Cu);              /* 0x07A0F8 */
        wr32(m, a4 + 0x28u, 0x00000800u);          /* 0x07A0FE */
        wr32(m, a4 + 0x2Cu, 0x00000C00u);          /* 0x07A106 */
        a0 = rd32(m, a4 + 0x30u);                  /* 0x07A10E movea.l $30(a4),a0 */
        r->a[0] = a0;
        r->d[0] = rd32(m, a0 + 0x08u);             /* 0x07A112 movem.l $8(a0),d0-d1 */
        r->d[1] = rd32(m, a0 + 0x0Cu);
        wr32(m, a4 + 0x80u, r->d[0]);              /* 0x07A118 movem.l d0-d1,$80(a4) */
        wr32(m, a4 + 0x84u, r->d[1]);
        wr32(m, a4 + 0x70u, 0xFFFFF000u);          /* 0x07A11E */
        wr32(m, a4 + 0x1Cu, 0xFFFFFC00u);          /* 0x07A126 */
        wr32(m, a4 + 0x6Cu, 0x00003C00u);          /* 0x07A12E */
        wr32(m, a4 + 0x18u, 0x00000400u);          /* 0x07A136 */
        wr32(m, a4 + 0x68u, 0xFFFFC000u);          /* 0x07A13E */
        if (rd8(m, a4 + 0x43u) == 0u) {            /* 0x07A146 tst.b $43(a4) ; bne $7a158 */
            wr32(m, a4 + 0x6Cu, (uint32_t)(-(int32_t)rd32(m, a4 + 0x6Cu))); /* 0x07A14C */
            wr32(m, a4 + 0x68u, (uint32_t)(-(int32_t)rd32(m, a4 + 0x68u))); /* 0x07A150 */
            wr32(m, a4 + 0x18u, (uint32_t)(-(int32_t)rd32(m, a4 + 0x18u))); /* 0x07A154 */
        }
        wr32(m, a4 + 0x20u, 0x00000300u);          /* 0x07A158 */
        wr8(m, a4 + 0xA0u, 0u);                    /* 0x07A160 sf.b $a0(a4) */
        wr32(m, a4 + 0x04u, 0x0007A16Cu);          /* 0x07A164 */

        /* 0x07A16C */
        push_long(m, r, 0x0007A170u);              /* 0x07A16C jsr $7a354(pc) */
        if (Gl_07A354(m, r) < 0) {
            return -1;
        }
        if (rd32(m, a4 + 0x10u) == 0x00000100u) {  /* 0x07A170 cmpi.l #$100,$10(a4) ; beq $7a224 */
            return -1;                             /* 0x07A224 (no capture reaches it yet, not counted) */
        }
        if ((int32_t)rd32(m, a4 + 0x20u) < 0 && (int8_t)rd8(m, a4 + 0xA0u) >= 0) {
            int32_t v = (int32_t)rd32(m, a4 + 0x6Cu);
            wr32(m, a4 + 0x6Cu, (uint32_t)(v - (v >> 2)));
            wr32(m, a4 + 0x70u, (uint32_t)(-(int32_t)rd32(m, a4 + 0x70u) * 2));
            wr8(m, a4 + 0xA0u, 0xFFu);
        }
        {
            int32_t d0 = ((int32_t)(rd32(m, a4 + 0x80u) + rd32(m, a4 + 0x6Cu) - rd32(m, a4 + 0x08u))) >> 5;
            int32_t d1 = (int32_t)rd32(m, a4 + 0x18u);
            d0 = (d0 - d1) >> 4;
            d1 += d0;
            wr32(m, a4 + 0x18u, (uint32_t)d1);
            wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + (uint32_t)d1);
        }
        {
            int32_t d0 = ((int32_t)(rd32(m, a4 + 0x84u) + rd32(m, a4 + 0x70u) - rd32(m, a4 + 0x0Cu))) >> 5;
            int32_t d1 = (int32_t)rd32(m, a4 + 0x1Cu);
            d0 = (d0 - d1) >> 4;
            d1 += d0;
            wr32(m, a4 + 0x1Cu, (uint32_t)d1);
            wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + (uint32_t)d1);
        }
        {
            int32_t d0 = (int32_t)(-0x800 - (int32_t)rd32(m, a4 + 0x10u)) >> 4;
            int32_t d2;
            r->d[0] = (uint32_t)d0;
            if (d0 <= (int32_t)rd32(m, a4 + 0x20u)) {
                wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) - 0x20u);
            } else {
                wr32(m, a4 + 0x20u, (uint32_t)d0);
            }
            d2 = (int32_t)(rd32(m, a4 + 0x10u) + rd32(m, a4 + 0x20u));
            if (d2 < 0x100) {
                d2 = 0x100;
            }
            r->d[2] = (uint32_t)d2;
            wr32(m, a4 + 0x10u, (uint32_t)d2);
        }
        return Gl_07A378(m, r);                    /* 0x07A220 bra.w $7a378 */
    }

    if (type40 == 2u) {                            /* 0x0796D4..0x0796D8 */
        /* 0x07A4FA */
        if (rd8(m, a5 - 0x34EFu) == 0u) {          /* 0x07A4FA tst.b -$34ef(a5) ; bne $7a504 */
            wr16(m, a4, 0u);                       /* 0x07A500 clr.w (a4) */
            r->a[7] += 4u;                         /* 0x07A502 rts */
            return 0;
        }
        push_word(m, r, 0x0024u);                  /* 0x07A504 move.w #$24,-(a7) */
        push_long(m, r, 0x0007A50Eu);              /* 0x07A508 jsr $b562a.l */
        if (sub_0B562A(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                             /* 0x07A50E addq.l #$2,a7 */
        wr32(m, a4 + 0x80u, 0xFFFFFFFFu);          /* 0x07A510 move.l #$ffffffff,$80(a4) */
        wr16(m, a4 + 0x6Cu, 0u);                   /* 0x07A518 clr.w $6c(a4) */
        wr16(m, a4 + 0x46u, 0x000Cu);              /* 0x07A51C move.w #$c,$46(a4) */
        {
            uint16_t ang = (uint16_t)((uint16_t)rd8(m, a4 + 0x43u) << 8); /* 0x07A522..0x07A526 */
            r->d[0] = set_word(r->d[0], ang);
            wr16(m, a4 + 0x38u, ang);              /* 0x07A528 move.w d0,$38(a4) */
        }
        wr32(m, a4 + 0x64u, 0u);                   /* 0x07A52C clr.l $64(a4) */
        wr32(m, a4 + 0x68u, 0x0001C000u);          /* 0x07A530 move.l #$1c000,$68(a4) */
        wr32(m, a4 + 0x20u, 0u);                   /* 0x07A538 clr.l $20(a4) */
        wr32(m, a4 + 0x04u, 0x0007A544u);          /* 0x07A53C move.l #$7a544,$4(a4) */

        if (rd32(m, a4 + 0x10u) != 0x00000100u) {  /* 0x07A544 cmpi.l #$100,$10(a4) ; beq $7a5ac */
            int32_t d0 = (int32_t)(rd32(m, a4 + 0x68u) - 0x600u); /* 0x07A550..0x07A554 */
            int32_t d6 = (int32_t)rd32(m, a4 + 0x20u); /* 0x07A562 move.l $20(a4),d6 */
            wr32(m, a4 + 0x68u, (uint32_t)d0);     /* 0x07A55A */
            wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) + (uint32_t)d0); /* 0x07A55E */
            if ((int32_t)rd32(m, a4 + 0x10u) > 0x1800) { /* 0x07A566 */
                d6 -= 8;
                if (d6 < -0x180) {
                    d6 = -0x180;
                }
            } else {
                d6 += 8;
                if (d6 > -0x20) {
                    d6 = -0x20;                    /* 0x07A58C moveq #$e0,d6 */
                }
            }
            r->d[6] = (uint32_t)d6;
            wr32(m, a4 + 0x20u, (uint32_t)d6);     /* 0x07A58E */
            {
                int32_t z = (int32_t)rd32(m, a4 + 0x10u) + d6; /* 0x07A592 */
                if (z < 0x100) {                   /* 0x07A596 */
                    z = 0x100;                     /* 0x07A5A0 */
                }
                wr32(m, a4 + 0x10u, (uint32_t)z);
            }
        } else {
            /* 0x07A5AC */
            int32_t d0 = (int32_t)rd32(m, a4 + 0x68u); /* 0x07A5BE */
            int16_t cnt;
            wr16(m, a4 + 0xA2u, 0u);               /* 0x07A5AC clr.w $a2(a4) */
            wr16(m, a4 + 0xA0u, 0x0020u);          /* 0x07A5B0 move.w #$20,$a0(a4) */
            wr32(m, a4 + 0x04u, 0x0007A5BEu);      /* 0x07A5B6 move.l #$7a5be,$4(a4) */
            d0 -= (d0 >> 6);                       /* 0x07A5C2..0x07A5C6 */
            wr32(m, a4 + 0x68u, (uint32_t)d0);     /* 0x07A5C8 */
            wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) + (uint32_t)d0); /* 0x07A5CC */
            cnt = (int16_t)(rd16(m, a4 + 0xA0u) - 1u); /* 0x07A5D0..0x07A5D4 */
            wr16(m, a4 + 0xA0u, (uint16_t)cnt);    /* 0x07A5D6 */
            if (cnt < -8) {                        /* 0x07A5DA cmpi.w #$fff8,d0 ; blt $7a702 */
                wr16(m, a4, 0u);                   /* 0x07A702 clr.w (a4) */
                r->a[7] += 4u;                     /* 0x07A704 rts */
                return 0;
            }
            if ((cnt & 7) == 0) {                  /* 0x07A5E2 andi.w #$7,d0 ; bne $7a600 */
                uint16_t idx = rd16(m, a4 + 0xA2u); /* 0x07A5E8 */
                if (idx < 4u) {                    /* 0x07A5EC cmpi.w #$4,d0 ; bcc $7a600 */
                    wr8(m, a4 + 0x80u + (uint32_t)(int32_t)(int16_t)idx, 1u); /* 0x07A5F2 */
                    wr16(m, a4 + 0xA2u, (uint16_t)(idx + 1u)); /* 0x07A5FA..0x07A5FC */
                }
            }
        }

        /* 0x07A600 */
        {
            uint16_t w = (uint16_t)((rd16(m, a4 + 0x6Cu) + 1u) & 3u); /* 0x07A600..0x07A606 */
            wr16(m, a4 + 0x6Cu, w);                /* 0x07A60A move.w d0,$6c(a4) */
            r->d[7] = set_word(r->d[7], rd16(m, a4 + 0x64u)); /* 0x07A60E move.w $64(a4),d7 */
        }
        {
            static const struct { uint32_t off; int8_t delta; uint32_t ret; } segs[4] = {
                { 0x80u,  0x0A, 0x0007A622u },
                { 0x81u, -0x1E, 0x0007A632u },
                { 0x82u, -0x0A, 0x0007A642u },
                { 0x83u,  0x1E, 0x0007A652u },
            };
            for (int i = 0; i < 4; ++i) {
                r->a[3] = a4 + segs[i].off;
                r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a4 + 0x38u) + (uint8_t)segs[i].delta);
                push_long(m, r, segs[i].ret);
                if (sub_07A654(m, r) < 0) {
                    return -1;
                }
            }
        }
        r->a[7] += 4u;                             /* 0x07A652 rts */
        return 0;
    }

    /* 0x0796DC */
    if ((int8_t)type40 >= 0) {                     /* 0x0796DC tst.b $40(a4) ; bmi $796f6 */
        r->d[0] = rd32(m, a4 + 0x08u);             /* 0x0796E2 */
        r->d[1] = rd32(m, a4 + 0x14u);             /* 0x0796E6 */
        push_long(m, r, 0x000796F0u);              /* 0x0796EA jsr $2a0d4.l */
        sub_02A0D4(m, r);
        wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);    /* 0x0796F0 movem.w d0-d1,$48(a4) */
        wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);
    }
    wr32(m, a4 + 0x70u, 0u);                       /* 0x0796F6 */
    wr8(m, a4 + 0x74u, 0u);                        /* 0x0796FA */
    wr8(m, a4 + 0x75u, 0u);                        /* 0x0796FE */
    wr8(m, a4 + 0x78u, 0u);                        /* 0x079702 */
    wr16(m, a4 + 0x76u, 0x0100u);                  /* 0x079706 */
    wr8(m, a4 + 0x62u, 0u);                        /* 0x07970C */
    wr8(m, a4 + 0x68u, 0u);                        /* 0x079710 */
    wr8(m, a4 + 0x69u, 0u);                        /* 0x079714 */
    r->d[0] = 0u;                                  /* 0x079718 moveq #$0,d0 */
    wr16(m, a4 + 0x60u, 0u);                       /* 0x07971A */
    wr32(m, a4 + 0x18u, 0u);                       /* 0x07971E */
    wr32(m, a4 + 0x1Cu, 0u);                       /* 0x079722 */
    wr32(m, a4 + 0x20u, 0u);                       /* 0x079726 */
    wr16(m, a4 + 0x46u, 0x0066u);                  /* 0x07972A */
    wr16(m, a4 + 0x36u, 0x061Fu);                  /* 0x079730 */
    wr32(m, a4 + 0x28u, 0x00001400u);              /* 0x079736 */
    wr32(m, a4 + 0x2Cu, 0x00001000u);              /* 0x07973E */

    r->d[0] = 2u; r->d[1] = 7u; r->a[3] = a4 + 0x150u;
    push_long(m, r, 0x00079754u);                  /* 0x07974E jsr $47dea.l */
    sub_047DEA(m, r);
    r->d[0] = 1u; r->d[1] = 7u; r->a[3] = a4 + 0x160u;
    push_long(m, r, 0x00079762u);                  /* 0x07975C jsr $47dea.l */
    sub_047DEA(m, r);
    r->d[0] = 1u; r->d[1] = 7u; r->a[3] = a4 + 0x170u;
    push_long(m, r, 0x00079770u);                  /* 0x07976A jsr $47dea.l */
    sub_047DEA(m, r);
    wr8(m, a4 + 0x7Au, 0u);                        /* 0x079770 sf.b $7a(a4) */

    if ((int8_t)rd8(m, a4 + 0x40u) < 0) {          /* 0x079774 tst.b $40(a4) ; bpl $7978e */
        wr8(m, a4 + 0x74u, 0xFFu);                 /* 0x07977A st.b $74(a4) */
        wr32(m, a4 + 0x14u, rd32(m, a4 + 0x0Cu));  /* 0x07977E */
        wr16(m, a4 + 0x46u, 0x00A6u);              /* 0x079784 */
    } else {
        uint16_t w76 = rd16(m, a4 + 0x76u);        /* 0x079796 move.w $76(a4),d0 */
        wr32(m, a4 + 0x04u, 0x00079796u);          /* 0x07978E */
        r->d[0] = set_word(r->d[0], w76);
        if ((int16_t)w76 > (int16_t)rd16(m, a4 + 0x42u)) { /* 0x07979A cmp.w $42(a4),d0 ; bgt $7a008 */
            return sub_07A008(m, r);
        }
    }

    /* 0x0797A2 */
    if (rd8(m, a4 + 0x41u) == 0u) {                /* 0x0797A2 tst.b $41(a4) ; bne $797b0 */
        r->d[0] = 0x00017600u;                     /* 0x0797A8 */
    } else {
        r->d[0] = 0xFFFE8A00u;                     /* 0x0797B0 */
    }
    wr32(m, a4 + 0x0Cu, r->d[0]);                  /* 0x0797B6 */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + 0x2000u); /* 0x0797BA */
    if ((int16_t)rd16(m, a4 + 0x11u) < 0x0100) {   /* 0x0797C2 cmpi.w #$100,$11(a4) ; bge $797d0 */
        wr16(m, a4 + 0x46u, 0x0026u);              /* 0x0797CA */
    }
    wr16(m, a4 + 0xA0u, 0x001Du);                  /* 0x0797D0 move.w #$1d,$a0(a4) */
    wr32(m, a4 + 0x04u, 0x000797DEu);              /* 0x0797D6 move.l #$797de,$4(a4) */

    /* 0x0797DE */
    {
        int32_t d0, d1;
        if ((int8_t)rd8(m, a4 + 0x40u) < 0) {
            d0 = (int32_t)(rd32(m, a4 + 0x14u) - rd32(m, a4 + 0x0Cu));
        } else {
            d0 = (int32_t)(rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u) - rd32(m, a4 + 0x0Cu));
        }
        d1 = d0 + 0x1800;                          /* 0x0797FA..0x0797FC */
        r->d[1] = (uint32_t)d1;
        if ((uint32_t)d1 <= 0x3000u) {             /* 0x079802 cmpi.l #$3000,d1 ; bhi $79816 */
            wr8(m, a4 + 0x75u, 0xFFu);             /* 0x07980A st.b $75(a4) */
            wr16(m, a4 + 0xA0u, (uint16_t)(rd16(m, a4 + 0xA0u) - 1u)); /* 0x07980E (0x1D -> 0x1C >= 0) */
        }
        d0 >>= 5;                                  /* 0x079816 asr.l #$5,d0 */
        if (d0 > 0x300) {                          /* 0x079818 */
            d0 = 0x300;
        }
        if (d0 < -0x300) {                         /* 0x079826 */
            d0 = -0x300;
        }
        wr32(m, a4 + 0x1Cu, (uint32_t)d0);         /* 0x079834 */
        if ((int8_t)rd8(m, a4 + 0x40u) >= 0) {     /* 0x079838 */
            d0 += (int32_t)rd32(m, a5 - 0x294Cu);  /* 0x07983E */
        }
        r->d[0] = (uint32_t)d0;
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + (uint32_t)d0); /* 0x079842 */
    }

    /* 0x079846: $a0(a4) is 0x1D or 0x1C, both >= 0x18 */
    if ((int32_t)rd32(m, a4 + 0x1Cu) >= 0) {       /* 0x07984E tst.l $1c(a4) ; bmi $79882 */
        r->d[0] = set_word(r->d[0], 0x00A8u); r->d[1] = 0x1Cu;
        r->d[5] = set_word(r->d[5], 0x0040u); r->d[4] = 0x60u;
        r->a[3] = a4 + 0x160u;
        push_long(m, r, 0x0007986Au);
        if (sub_047E0A(m, r) < 0) return -1;

        r->d[0] = set_word(r->d[0], 0x00D8u); r->d[1] = 0x1Cu;
        r->d[5] = set_word(r->d[5], 0x0040u); r->d[4] = 0x60u;
        r->a[3] = a4 + 0x170u;
        push_long(m, r, 0x00079880u);
        if (sub_047E0A(m, r) < 0) return -1;
    } else {
        r->d[0] = set_word(r->d[0], 0x002Cu); r->d[1] = 0x20u;
        r->d[5] = set_word(r->d[5], 0x00C0u); r->d[4] = 0x60u;
        r->a[3] = a4 + 0x160u;
        push_long(m, r, 0x00079898u);
        if (sub_047E0A(m, r) < 0) return -1;

        r->d[0] = set_word(r->d[0], 0x0054u); r->d[1] = 0x20u;
        r->d[5] = set_word(r->d[5], 0x00C0u); r->d[4] = 0x60u;
        r->a[3] = a4 + 0x170u;
        push_long(m, r, 0x000798AEu);
        if (sub_047E0A(m, r) < 0) return -1;
    }

    push_long(m, r, 0x000798B2u);                  /* 0x0798AE jsr $7a008(pc) */
    if (sub_07A008(m, r) < 0) return -1;
    push_long(m, r, 0x000798B6u);                  /* 0x0798B2 jsr $79bd0(pc) */
    if (sub_079BD0(m, r) < 0) return -1;

    if ((int8_t)rd8(m, a4 + 0x40u) < 0) {          /* 0x0798B6 tst.b $40(a4) ; bpl $798ce */
        int nz;
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u); /* 0x0798BC movem.w $24(a4),d0-d1 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
        push_long(m, r, 0x000798C8u);              /* 0x0798C2 jsr $25a0e.l */
        Gl_025A0E(m, r);
        nz = (rd16(m, r->a[2] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2] + 2u) != 0u &&
              rd16(m, r->a[2] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] + 2u) != 0u);
        if (!nz) {                                 /* 0x0798C8 bne $798ce */
            wr8(m, a4 + 0x75u, 0xFFu);             /* 0x0798CA st.b $75(a4) */
        }
    }

    r->a[7] += 4u;                                 /* 0x0798CE rts */
    return 0;
}
