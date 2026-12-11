/* ROM 0x0424EA: initialize scripted multi-segment object (type, speed, spark, sound) and run 0x042602 tick. */
#include "gl_auto.h"

/* ROM 0x009E26: 4x sine table (256 words at 0x9EF6). */
static void sGl_009E26(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);
    int32_t v;
    r->a[0] = 0x00009EF6u;                          /* 0x009E26 lea.l $9ef6(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | idx;        /* 0x009E2A andi.w #$ff,d0 */
    v = (int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u); /* 0x009E2E..0x009E32 */
    r->d[0] = (uint32_t)v << 2;                     /* 0x009E34..0x009E36 add.l d0,d0 (x2) */
    r->a[7] += 4u;                                  /* 0x009E38 rts */
}

/* ROM 0x009E3A: 4x cosine table (256 words at 0x9F76). */
static void sGl_009E3A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);
    int32_t v;
    r->a[0] = 0x00009F76u;                          /* 0x009E3A lea.l $9f76(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | idx;        /* 0x009E3E andi.w #$ff,d0 */
    v = (int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u); /* 0x009E42..0x009E46 */
    r->d[0] = (uint32_t)v << 2;                     /* 0x009E48..0x009E4A add.l d0,d0 (x2) */
    r->a[7] += 4u;                                  /* 0x009E4C rts */
}

/* ROM 0x009E4E: sine table (256 words at 0x9EF6), sign-extended. */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);
    r->a[0] = 0x00009EF6u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
}

/* ROM 0x009E5E: cosine table (256 words at 0x9F76), sign-extended. */
static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);
    r->a[0] = 0x00009F76u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
}

/* ROM 0x049E5C: initialize spark descriptor at A3. */
static void sGl_049E5C(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[3], 0u);                            /* 0x049E5C sf.b (a3) */
    wr8(m, r->a[3] + 1u, (uint8_t)r->d[0]);         /* 0x049E5E move.b d0,$1(a3) */
    wr16(m, r->a[3] + 2u, 0u);                      /* 0x049E62 clr.w $2(a3) */
    r->a[7] += 4u;                                  /* 0x049E66 rts */
}

/* ROM 0x0B55EA: copy the staging packet into the sound ring and advance its index. */
static void write_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t return_pc,
                               uint16_t *index, uint16_t header, const uint8_t *payload)
{
    uint32_t staging = r->a[5] + 0x7122u;
    unsigned count = header >> 8;

    wr16(m, staging, header);
    for (unsigned i = 0; i < count - 2u; ++i)
        wr8(m, staging + 2u + i, payload[i]);
    push_long(m, r, return_pc);

    /* 0x0B55EA..0x0B5608 */
    for (unsigned i = 0; i < count; ++i) {
        wr8(m, 0x00C00000u + *index, rd8(m, staging + i));
        *index = (uint16_t)((*index + 1u) & 0x3FFu);
    }
    r->a[7] += 4u;
}

/* ROM 0x0B574E: queue a replacement and two setup packets for an effect. */
static void queue_sound_effect(const f3mem_t *m, f3regs_t *r,
                               uint16_t *index, uint32_t effect)
{
    uint8_t bank = rd8(m, effect);
    uint8_t channel = rd8(m, effect + 2u);
    uint16_t slot_offset = (uint16_t)((bank - 1u) * 8u);
    slot_offset = (slot_offset & 0xFF00u) | (uint8_t)(slot_offset + channel);
    uint32_t slot = r->a[5] + 0x7075u + (uint32_t)(int16_t)slot_offset;
    push_long(m, r, slot);
    uint8_t current = rd8(m, slot);
    uint8_t replacement = rd8(m, effect + 5u);
    if (current != 0u) {
        const uint8_t payload[] = {bank, channel, current};
        write_sound_packet(m, r, 0x000B577Eu, index, 0x058Fu, payload);
    }

    const uint8_t setup[] = {bank, channel, rd8(m, effect + 3u), rd8(m, effect + 4u)};
    write_sound_packet(m, r, 0x000B5798u, index, 0x068Du, setup);

    const uint8_t start[] = {bank, channel, replacement, rd8(m, effect + 1u)};
    write_sound_packet(m, r, 0x000B57B2u, index, 0x068Eu, start);

    wr8(m, rd32(m, r->a[7]), replacement);
    r->a[7] += 8u;
}

/* ROM 0x0B562A: sound-request gate and FIFO enqueue. */
static int snd_b562a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry_sp = r->a[7];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 &&
        (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }

    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);

    int16_t command = (int16_t)rd16(m, entry_sp + 4u);
    if (rd8(m, a5 + 0x70A0u) == 0u && command >= 0 &&
        command <= (int16_t)rd16(m, 0x000B5EB4u)) {
        uint16_t index = rd16(m, 0x00C00480u) >> 1;
        uint32_t table = rd32(m, a5 + 0x709Cu);
        uint32_t descriptor = rd32(m, table + (uint32_t)command * 4u);
        uint8_t kind = rd8(m, descriptor);
        if (kind != 2u)
            return -1;
        push_long(m, r, 0x000B5682u);
        queue_sound_effect(m, r, &index, descriptor + 1u);
        wr16(m, 0x00C00480u, (uint16_t)(index * 2u));
    }

    r->a[7] = entry_sp + 4u;
    return 0;
}

int Gl_0424EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d2w;
    int rc;

    /* 0x0424EA move.b -$34ef(a5),d0 ; andi.b #$3,d0 ; bne.b $424f8 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a5 - 0x34EFu) & 0x03u);
    if ((uint8_t)r->d[0] == 0u) {
        wr16(m, a4, 0u);                            /* 0x0424F4 clr.w (a4) */
        r->a[7] += 4u;                              /* 0x0424F6 rts */
        return 0;
    }

    wr32(m, a4 + 0x10u, 0u);                        /* 0x0424F8 clr.l $10(a4) */
    wr16(m, a4 + 0x46u, 0x000Cu);                   /* 0x0424FC move.w #$c,$46(a4) */
    r->d[0] = 0x00000800u;                          /* 0x042502 move.l #$800,d0 */
    wr32(m, a4 + 0x28u, r->d[0]);                   /* 0x042508 move.l d0,$28(a4) */
    wr32(m, a4 + 0x2Cu, r->d[0]);                   /* 0x04250C move.l d0,$2c(a4) */
    wr16(m, a4 + 0x74u, 0u);                        /* 0x042510 clr.w $74(a4) */
    wr16(m, a4 + 0x72u, 0u);                        /* 0x042514 clr.w $72(a4) */
    wr32(m, a4 + 0x78u, 0u);                        /* 0x042518 clr.l $78(a4) */
    wr32(m, a4 + 0x7Cu, 0u);                        /* 0x04251C clr.l $7c(a4) */
    wr32(m, a4 + 0xA8u, 0u);                        /* 0x042520 clr.l $a8(a4) */
    wr32(m, a4 + 0xACu, 0u);                        /* 0x042524 clr.l $ac(a4) */
    wr16(m, a4 + 0x98u, 1u);                        /* 0x042528 move.w #$1,$98(a4) */

    if (rd8(m, a4 + 0x43u) == 0u) {                 /* 0x04252E tst.b $43(a4) ; bne.b $4254c */
        r->d[0] = rd32(m, a4 + 0x08u);              /* 0x042534 move.l $8(a4),d0 */
        r->d[1] = rd32(m, a4 + 0x0Cu);              /* 0x042538 move.l $c(a4),d1 */
        wr32(m, a4 + 0x64u, r->d[0]);               /* 0x04253C move.l d0,$64(a4) */
        wr32(m, a4 + 0x68u, r->d[1]);               /* 0x042540 move.l d1,$68(a4) */
        wr32(m, a4 + 0x60u, 0u);                    /* 0x042544 move.l #$0,$60(a4) */
    }

    r->d[1] = (uint32_t)rd8(m, a4 + 0x41u);         /* 0x04254C..0x04254E moveq #$0,d1 ; move.b $41(a4),d1 */
    d1w = rd16(m, 0x00042936u + (uint32_t)(int16_t)(uint16_t)r->d[1] * 2u); /* 0x042552 */
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a4 + 0x38u, d1w);                       /* 0x042558 move.w d1,$38(a4) */
    r->d[2] = (uint32_t)rd8(m, a4 + 0x42u);         /* 0x04255C..0x04255E moveq #$0,d2 ; move.b $42(a4),d2 */
    d2w = (uint16_t)r->d[2];
    d1w >>= 8;                                      /* 0x042562 lsr.w #$8,d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)d1w; /* 0x042564 move.b d1,d0 */
    push_long(m, r, 0x0004256Cu);                   /* 0x042566 jsr $9e3a.l */
    sGl_009E3A(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);    /* 0x04256C asr.l #$2,d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * (int32_t)(int16_t)d2w); /* 0x04256E muls.w d2,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);    /* 0x042570 asr.l #$8,d0 */
    wr32(m, a4 + 0x18u, r->d[0]);                   /* 0x042572 move.l d0,$18(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)d1w; /* 0x042576 move.b d1,d0 */
    push_long(m, r, 0x0004257Eu);                   /* 0x042578 jsr $9e26.l */
    sGl_009E26(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);    /* 0x04257E asr.l #$2,d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * (int32_t)(int16_t)d2w); /* 0x042580 muls.w d2,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);    /* 0x042582 asr.l #$8,d0 */
    wr32(m, a4 + 0x1Cu, r->d[0]);                   /* 0x042584 move.l d0,$1c(a4) */
    wr32(m, a4 + 0x20u, 0u);                        /* 0x042588 clr.l $20(a4) */

    r->d[0] = (uint32_t)rd8(m, a4 + 0x41u);         /* 0x04258C..0x04258E moveq #$0,d0 ; move.b $41(a4),d0 */
    wr16(m, a4 + 0x6Cu, (uint16_t)r->d[0]);         /* 0x042592 move.w d0,$6c(a4) */
    r->a[0] = 0x000CD35Cu;                          /* 0x042596 lea.l $cd35c.l,a0 */
    d1w = rd16(m, 0x00042942u + (uint32_t)(int16_t)(uint16_t)r->d[0] * 2u); /* 0x04259C */
    r->d[1] = set_word(r->d[1], d1w);
    d0w = rd16(m, 0x0004293Cu + (uint32_t)(int16_t)(uint16_t)r->d[0] * 2u); /* 0x0425A2 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a4 + 0x70u, rd16(m, r->a[0] + (uint32_t)(int16_t)d0w + 2u)); /* 0x0425A8 */
    d1w = (uint16_t)(d1w + 0x000Cu);                /* 0x0425AE addi.w #$c,d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a4 + 0x76u, d1w);                       /* 0x0425B2 move.w d1,$76(a4) */

    r->a[0] = 0x00042954u;                          /* 0x0425B6 lea.l $42954(pc),a0 */
    d0w = rd16(m, a4 + 0x6Cu);                      /* 0x0425BA move.w $6c(a4),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d1w = rd16(m, 0x00042948u + (uint32_t)(int16_t)d0w * 2u); /* 0x0425BE..0x0425C0 */
    r->d[1] = set_word(r->d[1], d1w);
    wr32(m, a4 + 0x80u, rd32(m, r->a[0] + (uint32_t)(int16_t)d1w)); /* 0x0425C6 */
    d1w = rd16(m, 0x0004294Eu + (uint32_t)(int16_t)d0w * 2u); /* 0x0425CC..0x0425CE */
    r->d[1] = set_word(r->d[1], d1w);
    wr32(m, a4 + 0x84u, rd32(m, r->a[0] + (uint32_t)(int16_t)d1w)); /* 0x0425D4 */

    r->d[0] = set_word(r->d[0], 0x0028u);           /* 0x0425DA move.w #$28,d0 */
    r->a[3] = a4 + 0x9Cu;                           /* 0x0425DE lea.l $9c(a4),a3 */
    push_long(m, r, 0x000425E8u);                   /* 0x0425E2 jsr $49e5c.l */
    sGl_049E5C(m, r);

    wr16(m, a4 + 0xB0u, 0x0023u);                   /* 0x0425E8 move.w #$23,$b0(a4) */
    push_word(m, r, 0x004Fu);                       /* 0x0425EE move.w #$4f,-(a7) */
    push_long(m, r, 0x000425F8u);                   /* 0x0425F2 jsr $b562a.l */
    rc = snd_b562a(m, r);
    r->a[7] += 2u;                                  /* 0x0425F8 addq.l #$2,a7 */
    if (rc < 0)
        return -1;
    wr32(m, a4 + 4u, 0x00042602u);                  /* 0x0425FA move.l #$42602,$4(a4) */

    /* 0x042602 tick */
    push_long(m, r, 0x00042606u);                   /* 0x042602 jsr $42684(pc) */
    Gl_042684(m, r);
    if (rd16(m, a4 + 0xB0u) == 0u) {                /* 0x042606 tst.w $b0(a4) ; bne.w $4261e */
        goto emit_trail;
    }
    {
        uint16_t b0 = (uint16_t)(rd16(m, a4 + 0xB0u) - 1u); /* 0x04261E subq.w #$1,$b0(a4) */
        wr16(m, a4 + 0xB0u, b0);
        if (b0 == 0u) {                             /* 0x042622 bne.b $4266a */
            uint8_t ang = rd8(m, a4 + 0x38u);       /* 0x042624 move.b $38(a4),d2 */
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | ang;
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang; /* 0x042628 move.b d2,d0 */
            push_long(m, r, 0x00042630u);           /* 0x04262A jsr $9e5e.l */
            sGl_009E5E(m, r);
            r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5); /* 0x042630 asr.l #$5,d0 */
            r->d[1] = (uint32_t)((int32_t)r->d[0] >> 1); /* 0x042632..0x042634 */
            r->d[0] -= r->d[1];                     /* 0x042636 sub.l d1,d0 */
            wr32(m, a4 + 0xA8u, r->d[0]);           /* 0x042638 move.l d0,$a8(a4) */

            r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang; /* 0x04263C move.b d2,d0 */
            push_long(m, r, 0x00042644u);           /* 0x04263E jsr $9e4e.l */
            sGl_009E4E(m, r);
            r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5); /* 0x042644 asr.l #$5,d0 */
            r->d[1] = (uint32_t)((int32_t)r->d[0] >> 1); /* 0x042646..0x042648 */
            r->d[0] -= r->d[1];                     /* 0x04264A sub.l d1,d0 */
            wr32(m, a4 + 0xACu, r->d[0]);           /* 0x04264C move.l d0,$ac(a4) */

            push_word(m, r, 0x004Fu);               /* 0x042650 move.w #$4f,-(a7) */
            push_long(m, r, 0x0004265Au);           /* 0x042654 jsr $b57d2.l */
            Gl_0B57D2(m, r);
            r->a[7] += 2u;                          /* 0x04265A addq.l #$2,a7 */

            push_word(m, r, 0x004Eu);               /* 0x04265C move.w #$4e,-(a7) */
            push_long(m, r, 0x00042666u);           /* 0x042660 jsr $b562a.l */
            rc = snd_b562a(m, r);
            r->a[7] += 2u;                          /* 0x042666 addq.l #$2,a7 */
            if (rc < 0)
                return -1;
        emit_trail:
            push_long(m, r, 0x00042612u);           /* 0x04260E jsr $427d6(pc) */
            Gl_0427D6(m, r);
            r->a[0] = 0x00042846u;                  /* 0x042612 lea.l $42846(pc),a0 */
            push_long(m, r, 0x0004261Cu);           /* 0x042616 jsr $2947a.l */
            Gl_02947A(m, r);
        }
    }

    if (rd16(m, a4 + 0x98u) != 0u) {                /* 0x04266A tst.w $98(a4) ; beq.b $42682 */
        r->d[0] = rd32(m, a4 + 0xA0u);              /* 0x042670 move.l $a0(a4),d0 */
        r->d[1] = rd32(m, a4 + 0xA4u);              /* 0x042674 move.l $a4(a4),d1 */
        r->a[3] = a4 + 0x9Cu;                       /* 0x042678 lea.l $9c(a4),a3 */
        r->d[7] = 0u;                               /* 0x04267C -> 0x049E7C moveq #$0,d7 */
        push_long(m, r, 0x00042682u);               /* 0x04267C jsr $49e7c.l */
        Gl_049E88(m, r);
    }

    r->a[7] += 4u;                                  /* 0x042682 rts */
    return 0;
}
