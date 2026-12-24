/* ROM 0x004AD8: Record the round result and advance the post-round display task. */

/*
 * Natural capture:
 * seg.py cap 004AD8 004BA2 N=1 MAXF=300 STATES=V_vs3000
 *     EXIT=000A86,004C8E,0043E4,004714 F3_SRCOL=1
 *
 * Synthetic captures:
 * seg.py cap 004AD8 <PC> N=8 MAXF=80 STATES=P_play2500
 *     EXIT=000A86,004C8E,0043E4,004714 F3_SRCOL=1
 *     F3_INJECT=<PC> F3_INJECT_AT=000276 F3_INJECT_ABORT=1 F3_NOIRQ=1
 *
 * 004AD8:
 *   F3_INJECT_REGS=A2=4131CC,A3=4133CC,D0=0D|0E|0F,SR=0000|0004,A0=41FFFE|4132B5|4134B5
 *   F3_POKE8=4132B0=00,4132B5=00,4134B5=00 F3_POKEA0B=0=01
 * 004B4C:
 *   F3_INJECT_REGS=D7=0|FFFFFFFF F3_POKE16=4113A4=0002
 * 004C12:
 *   F3_INJECT_REGS=A0=41FFFE|4175E6 F3_POKE8=4175E6=00 F3_POKEA0B=0=01
 * 00AFAE:
 *   F3_COND=sp==41FFD0 F3_INJECT_REGS=SP=41FFD0,D7=FFFFFFFF,A0=41FFFE|413146
 *   F3_POKE32=41FFD0=00010000,41FFD4=4BBEFFFF,41FFD8=FFFF0000
 *   F3_POKE16=4145AC=000B,4113A6=000C F3_POKE8=413146=00 F3_POKEA0B=0=01
 * 00A9E2:
 *   F3_COND=sp==41FFD0
 *   F3_INJECT_REGS=SP=41FFD0,D3=0|F,D4=0|F,D5=0|0|1|1,A0=41FFFE|41139F
 *   F3_POKE32=41FFD0=00010000,41FFD4=4C380000
 *   F3_POKE8=41139F=00,4113A1=00 F3_POKEA0B=0=01
 * 004C70:
 *   Base injection settings above.
 */
#include "kk_auto.h"

typedef int (*routine_t)(const f3mem_t *, f3regs_t *);

static int call(const f3mem_t *m, f3regs_t *r, uint32_t next, routine_t routine)
{
    push_long(m, r, next);
    return routine(m, r);
}

static int call_word(const f3mem_t *m, f3regs_t *r, uint16_t arg,
                     uint32_t next, routine_t routine)
{
    push_word(m, r, arg);
    if (call(m, r, next, routine) != 0) return -1;
    r->a[7] += 2u;
    return 0;
}

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t next)
{
    push_word(m, r, frames);
    push_long(m, r, next);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x097068: Write a sound command packet to the sound CPU's ring buffer. */
static int sound_command(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t frame = r->a[7] - 20u;
    wr32(m, frame, r->d[0]);                                          /* 0x097068 */
    wr32(m, frame + 4u, r->d[1]);
    wr32(m, frame + 8u, r->a[0]);
    wr32(m, frame + 12u, r->a[1]);
    wr32(m, frame + 16u, r->a[2]);
    int16_t sound = (int16_t)rd16(m, frame + 0x18u);                  /* 0x09706C */
    uint32_t table = rd32(m, a5 + 0x761Cu);                           /* 0x097070 */
    uint32_t descriptor = rd32(m, table + (uint32_t)((int32_t)sound * 4)); /* 0x097074 */
    descriptor += 1u;                                                 /* 0x097078 */
    uint8_t code = rd8(m, descriptor);                                /* 0x09707C, 0x09707E */
    if (rd8(m, a5 + 0x7622u + (code & 0x7Fu))) {                      /* 0x097080–0x09708C */
        const uint32_t ring = 0xC00000u;                              /* 0x09708E */
        uint16_t pos = rd16(m, ring + 0x480u) >> 1;                   /* 0x097094, 0x097098 */
        if ((int8_t)rd8(m, frame + 0x1Du) < 0)                        /* 0x09709A, 0x09709E */
            wr8(m, frame + 0x1Du, rd8(m, descriptor + 1u));           /* 0x0970A0 */
        if ((int8_t)rd8(m, frame + 0x1Fu) < 0)                        /* 0x0970A6, 0x0970AA */
            wr8(m, frame + 0x1Fu, rd8(m, descriptor + 1u));           /* 0x0970AC */

        uint32_t packet = a5 + 0x76A2u;                               /* 0x0970B2 */
        wr16(m, packet, 0x0789u);                                     /* 0x0970B6 */
        wr8(m, packet + 2u, code);                                    /* 0x0970BA */
        wr8(m, packet + 3u, rd8(m, frame + 0x1Du));                   /* 0x0970BC */
        wr8(m, packet + 4u, rd8(m, frame + 0x1Fu));                   /* 0x0970C0 */
        wr8(m, packet + 5u, rd8(m, frame + 0x1Bu));                   /* 0x0970C4 */
        wr8(m, packet + 6u, 0u);                                      /* 0x0970C8 */
        wr32(m, frame - 4u, 0x0970D0u);                               /* 0x0970CC */

        /* ROM 0x096C5C: Copy the packet length and body into the ring. */
        for (unsigned i = 0; i < 7; ++i) {                            /* 0x096C5C–0x096C7A */
            wr8(m, ring + pos, rd8(m, packet + i));
            pos = (uint16_t)((pos + 1u) & 0x3FFu);
        }
        wr16(m, ring + 0x480u, (uint16_t)(pos * 2u));                 /* 0x0970D0, 0x0970D2 */
    }
    r->a[7] += 4u;                                                    /* 0x0970D6, 0x0970DA */
    return 0;
}

/* ROM 0x004FF4: Queue the match result sound. */
static int result_sound(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    push_word(m, r, 0u);                                              /* 0x004FF4 */
    push_word(m, r, rd16(m, a5 + 0x13AEu));                           /* 0x004FF8 */
    push_word(m, r, 0x3Cu);                                           /* 0x004FFC */
    push_word(m, r, rd16(m, a5 + 0x13ACu));                           /* 0x005000 */
    if (call(m, r, 0x00500Au, sound_command) != 0) return -1;         /* 0x005004 */
    r->a[7] += 8u;                                                    /* 0x00500A */
    r->a[7] += 4u;                                                    /* 0x00500C */
    return 0;
}

/* ROM 0x00AF48: Start the result display task and poll its completion flag. */
static int start_result_display(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    wr8(m, a5 + 0x3146u, 0xFFu);                                      /* 0x00AF48 */
    if ((int16_t)r->d[7] >= 0 && rd16(m, a5 + 0x13A4u) != 4u) {       /* 0x00AF4C tst.w d7 ; 0x00AF4E bmi.b $af60 ; 0x00AF50 cmpi.w #$4,$13a4(a5) ; 0x00AF56 beq.b $af60 */
        wr16(m, a5 - 0x1E96u, 0);                                     /* 0x00AF58 */
        wr8(m, a5 + 0x3146u, 1u);                                     /* 0x00AF5C */
    }
    push_long(m, r, 0x00AFBCu);                                       /* 0x00AF60 */
    push_word(m, r, 3u);                                              /* 0x00AF66 */
    if (call(m, r, 0x00AF6Eu, Kk_000C3E) != 0) return -1;             /* 0x00AF6A */
    r->a[7] += 6u;                                                    /* 0x00AF6E */
    return 0;
}

static int poll_result_display(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    if (rd8(m, a5 + 0x139Bu)) {                                       /* 0x00AF70, 0x00AF74 */
        uint16_t controls = (uint16_t)(rd8(m, a5 + 0x138Fu) << 8);    /* 0x00AF76, 0x00AF7A */
        controls |= rd8(m, a5 + 0x138Bu);                             /* 0x00AF7C */
        r->d[0] = set_word(r->d[0], (uint16_t)(~controls & 0x7F0));   /* 0x00AF80, 0x00AF82 */
        if ((uint16_t)r->d[0]) goto accelerate;                       /* 0x00AF86 */
    }
    if (rd8(m, a5 + 0x139Cu)) {                                       /* 0x00AF88, 0x00AF8C */
        uint16_t controls = (uint16_t)(rd8(m, a5 + 0x1391u) << 8);    /* 0x00AF8E, 0x00AF92 */
        controls |= rd8(m, a5 + 0x138Du);                             /* 0x00AF94 */
        r->d[0] = set_word(r->d[0], (uint16_t)(~controls & 0x7F0));   /* 0x00AF98, 0x00AF9A */
        if ((uint16_t)r->d[0]) goto accelerate;                       /* 0x00AF9E */
    }
    return yield_frame(m, r, 1u, 0x00AFAEu);                          /* 0x00AFA6, 0x00AFAA */
accelerate:
    wr16(m, a5 - 0x1E96u, 0x104u);                                    /* 0x00AFA0 */
    return yield_frame(m, r, 1u, 0x00AFAEu);                          /* 0x00AFA6, 0x00AFAA */
}

/* ROM 0x00A974: Apply one frame of the fade to the line RAM. */
static int fade_frame(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x626200u;                                              /* 0x00A97C */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x00A982 */
    r->d[6] = 6u;                                                     /* 0x00A986 */
    for (int group = 6; group >= 0; --group) {
        for (int i = 15; i >= 0; --i) {                               /* 0x00A988, 0x00A9B8 */
            if (i <= (int16_t)r->d[3]) {                              /* 0x00A98A, 0x00A98C */
                uint16_t value = rd16(m, r->a[0]);                    /* 0x00A98E */
                r->d[1] = set_word(r->d[1], value);
                if (value != 0xFFFFu) {                               /* 0x00A990, 0x00A994 */
                    if (group == 6 && i > 7) {                        /* 0x00A996–0x00A9A0 */
                        if (value != 0x0FFFu) {                       /* 0x00A9A2, 0x00A9A6 */
                            value = (uint16_t)(value + 0x0101u);      /* 0x00A9A8 */
                            r->d[1] = set_word(r->d[1], value);
                            wr16(m, r->a[0], value);                  /* 0x00A9AC */
                        }
                    } else {
                        value = (uint16_t)(value + 0x1111u);          /* 0x00A9B0 */
                        r->d[1] = set_word(r->d[1], value);
                        wr16(m, r->a[0], value);                      /* 0x00A9B4 */
                    }
                }
            }
            r->a[0] += 2u;                                            /* 0x00A9B6 */
        }
        for (int i = 15; i >= 0; --i) {                               /* 0x00A9BC, 0x00A9D2 */
            if (i >= (int16_t)r->d[4]) {                              /* 0x00A9BE, 0x00A9C0 */
                uint16_t value = rd16(m, r->a[0]);                    /* 0x00A9C2 */
                r->d[1] = set_word(r->d[1], value);
                if (value != 0xFFFFu) {                               /* 0x00A9C4, 0x00A9C8 */
                    value = (uint16_t)(value + 0x1111u);              /* 0x00A9CA */
                    r->d[1] = set_word(r->d[1], value);
                    wr16(m, r->a[0], value);                          /* 0x00A9CE */
                }
            }
            r->a[0] += 2u;                                            /* 0x00A9D0 */
        }
    }
    r->d[7] = 0xFFFFu;                                                /* 0x00A9D2 */
    r->d[6] = 0xFFFFu;                                                /* 0x00A9D6 */
    return yield_frame(m, r, 1u, 0x00A9E2u);                          /* 0x00A9DA, 0x00A9DE */
}

/* ROM 0x00505C: Stop or remove the round's display tasks by slot number. */
static int stop_display_tasks(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t slot;
        uint32_t next;
        routine_t routine;
    } commands[] = {
        {0x03u, 0x005064u, Kk_000B56},                                /* 0x00505C, 0x005060, 0x005064 */
        {0x04u, 0x00506Eu, Kk_000B56},                                /* 0x005066, 0x00506A, 0x00506E */
        {0x06u, 0x005078u, Kk_000B56},                                /* 0x005070, 0x005074, 0x005078 */
        {0x07u, 0x005082u, Kk_000B56},                                /* 0x00507A, 0x00507E, 0x005082 */
        {0x08u, 0x00508Cu, Kk_000B56},                                /* 0x005084, 0x005088, 0x00508C */
        {0x0Au, 0x005096u, Kk_000B56},                                /* 0x00508E, 0x005092, 0x005096 */
        {0x0Bu, 0x0050A0u, Kk_000B56},                                /* 0x005098, 0x00509C, 0x0050A0 */
        {0x0Cu, 0x0050AAu, Kk_000B98},                                /* 0x0050A2, 0x0050A6, 0x0050AA */
        {0x0Du, 0x0050B4u, Kk_000B98},                                /* 0x0050AC, 0x0050B0, 0x0050B4 */
        {0x0Eu, 0x0050BEu, Kk_000B56},                                /* 0x0050B6, 0x0050BA, 0x0050BE */
        {0x10u, 0x0050C8u, Kk_000B56},                                /* 0x0050C0, 0x0050C4, 0x0050C8 */
        {0x1Du, 0x0050D2u, Kk_000B56},                                /* 0x0050CA, 0x0050CE, 0x0050D2 */
        {0x1Eu, 0x0050DCu, Kk_000B56},                                /* 0x0050D4, 0x0050D8, 0x0050DC */
        {0x28u, 0x0050E6u, Kk_000B56},                                /* 0x0050DE, 0x0050E2, 0x0050E6 */
        {0x29u, 0x0050F0u, Kk_000B56},                                /* 0x0050E8, 0x0050EC, 0x0050F0 */
        {0x2Du, 0x0050FAu, Kk_000B56},                                /* 0x0050F2, 0x0050F6, 0x0050FA */
        {0x2Eu, 0x005104u, Kk_000B56},                                /* 0x0050FC, 0x005100, 0x005104 */
        {0x2Fu, 0x00510Eu, Kk_000B56},                                /* 0x005106, 0x00510A, 0x00510E */
        {0x30u, 0x005118u, Kk_000B56},                                /* 0x005110, 0x005114, 0x005118 */
        {0x31u, 0x005122u, Kk_000B56},                                /* 0x00511A, 0x00511E, 0x005122 */
        {0x32u, 0x00512Cu, Kk_000B56},                                /* 0x005124, 0x005128, 0x00512C */
        {0x33u, 0x005136u, Kk_000B56},                                /* 0x00512E, 0x005132, 0x005136 */
        {0x34u, 0x005140u, Kk_000B56},                                /* 0x005138, 0x00513C, 0x005140 */
        {0x35u, 0x00514Au, Kk_000B56},                                /* 0x005142, 0x005146, 0x00514A */
        {0x36u, 0x005154u, Kk_000B56},                                /* 0x00514C, 0x005150, 0x005154 */
        {0x37u, 0x00515Eu, Kk_000B56},                                /* 0x005156, 0x00515A, 0x00515E */
        {0x38u, 0x005168u, Kk_000B56},                                /* 0x005160, 0x005164, 0x005168 */
        {0x3Eu, 0x005172u, Kk_000B56},                                /* 0x00516A, 0x00516E, 0x005172 */
        {0x4Au, 0x00517Cu, Kk_000B56},                                /* 0x005174, 0x005178, 0x00517C */
        {0x4Eu, 0x005186u, Kk_000B98},                                /* 0x00517E, 0x005182, 0x005186 */
        {0x4Bu, 0x005190u, Kk_000B98},                                /* 0x005188, 0x00518C, 0x005190 */
        {0x52u, 0x00519Au, Kk_000B98},                                /* 0x005192, 0x005196, 0x00519A */
        {0x53u, 0x0051A4u, Kk_000B98},                                /* 0x00519C, 0x0051A0, 0x0051A4 */
        {0x54u, 0x0051AEu, Kk_000B98},                                /* 0x0051A6, 0x0051AA, 0x0051AE */
        {0x57u, 0x0051B8u, Kk_000B98},                                /* 0x0051B0, 0x0051B4, 0x0051B8 */
        {0x58u, 0x0051C2u, Kk_000B56},                                /* 0x0051BA, 0x0051BE, 0x0051C2 */
        {0x59u, 0x0051CCu, Kk_000B56},                                /* 0x0051C4, 0x0051C8, 0x0051CC */
        {0x5Au, 0x0051D6u, Kk_000B98},                                /* 0x0051CE, 0x0051D2, 0x0051D6 */
        {0x5Du, 0x0051E0u, Kk_000B56},                                /* 0x0051D8, 0x0051DC, 0x0051E0 */
        {0x5Eu, 0x0051EAu, Kk_000B56},                                /* 0x0051E2, 0x0051E6, 0x0051EA */
        {0x60u, 0x0051F4u, Kk_000B56},                                /* 0x0051EC, 0x0051F0, 0x0051F4 */
        {0x65u, 0x0051FEu, Kk_000B56},                                /* 0x0051F6, 0x0051FA, 0x0051FE */
        {0x6Au, 0x005208u, Kk_000B56},                                /* 0x005200, 0x005204, 0x005208 */
        {0x6Bu, 0x005212u, Kk_000B56},                                /* 0x00520A, 0x00520E, 0x005212 */
        {0x6Cu, 0x00521Cu, Kk_000B56},                                /* 0x005214, 0x005218, 0x00521C */
    };
    for (unsigned i = 0; i < sizeof(commands) / sizeof(commands[0]); ++i)
        if (call_word(m, r, commands[i].slot, commands[i].next, commands[i].routine) != 0)
            return -1;
    if (call(m, r, 0x005224u, Kk_00276A) != 0) return -1;             /* 0x00521E */
    r->a[7] += 4u;                                                    /* 0x005224 */
    return 0;
}

/* ROM 0x00262A: Reset the playfields and their video RAM. */
static int reset_playfields(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t outer_return[] = {
        0x00262Eu, 0x002632u, 0x002636u, 0x00263Au
    };
    static const uint32_t fill_return[] = {
        0x0024E8u, 0x002510u, 0x002538u, 0x00258Au
    };
    for (unsigned layer = 0; layer < 4; ++layer) {
        push_long(m, r, outer_return[layer]);                         /* 0x00262A–0x002636 */
        r->a[0] = 0x610000u + 0x1000u * layer;                        /* 0x0024D6, 0x0024FE, 0x002526, 0x002578 */
        r->d[1] = 0x1000u;                                            /* 0x0024DC, 0x002504, 0x00252C, 0x00257E */
        if (call(m, r, fill_return[layer], Kk_001FC4) != 0) return -1; /* 0x0024E2, 0x00250A, 0x002532, 0x002584 */
        r->a[0] = 0x62A000u + 0x200u * layer;                         /* 0x0024E8, 0x002510, 0x002538, 0x00258A */
        r->d[1] = 0x200u;                                             /* 0x0024EE, 0x002516, 0x00253E, 0x002590 */
        r->d[0] = set_word(r->d[0], 0x3Fu);                           /* 0x0024F4, 0x00251C, 0x002544, 0x002596 */
        if (layer < 2) {
            if (Kk_001FC6(m, r) != 0) return -1;                      /* 0x0024F8, 0x002520 */
            continue;
        }
        if (call(m, r, layer == 2 ? 0x00254Eu : 0x0025A0u, Kk_001FC6) != 0)
            return -1;                                                /* 0x002548, 0x00259A */
        r->a[0] = 0x624000u + 0x200u * layer;                         /* 0x00254E, 0x0025A0 */
        r->d[1] = 0x200u;                                             /* 0x002554, 0x0025A6 */
        push_long(m, r, layer == 2 ? 0x00255Eu : 0x0025B0u);          /* 0x00255A, 0x0025AC */
        r->d[0] = set_word(r->d[0], 0xFE00u);                         /* 0x0025CA */
        for (unsigned i = 0; i < 0x100; ++i) {                        /* 0x0025CE–0x0025D4 */
            wr16(m, r->a[0], rd16(m, r->a[0]) & 0xFE00u);
            r->a[0] += 2u;
        }
        r->d[1] = 0xFFFFu;
        r->a[7] += 4u;                                                /* 0x0025D8 */
        r->a[0] = 0x628000u + 0x200u * layer;                         /* 0x00255E, 0x0025B0 */
        r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x002564, 0x0025B6 */
        r->d[0] = set_word(r->d[0], 0x80u);                           /* 0x002568, 0x0025BA */
        r->d[1] = 0x1C0u;                                             /* 0x00256C, 0x0025BE */
        if (Kk_001FC6(m, r) != 0) return -1;                          /* 0x002572, 0x0025C4 */
    }
    if (call(m, r, 0x00263Eu, Kk_0025DA) != 0) return -1;             /* 0x00263A */
    r->a[7] += 4u;                                                    /* 0x00263E, 0x00265C */
    return 0;
}

int Kk_004AD8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    const uint32_t a3 = r->a[3];
    const uint32_t a5 = r->a[5];
    switch (r->pc) {
    case 0x004C24u: goto L_004C24;
    case 0x004C38u: goto L_004C38;
    case 0x004BBEu: goto L_004BBE;
    case 0x004AD8u: break;
    case 0x004B08u: goto L_004B08;
    case 0x004B4Cu: goto L_004B4C;
    case 0x004BA2u: goto L_004BA2;
    case 0x00AF48u:
        if (start_result_display(m, r) != 0) return -1;
        return poll_result_display(m, r);
    case 0x00AFAEu: goto L_00AFAE;
    case 0x004C12u: goto L_004C12;
    case 0x00A9E2u: goto L_00A9E2;
    case 0x004C70u: goto L_004C70;
    default: return -1;
    }

    if (!(r->sr & 4u) && !rd8(m, a2 + 0xE4u)) {                       /* 0x004AD8, 0x004ADA, 0x004ADE */
        wr8(m, a2 + 0xE4u, (uint8_t)r->d[0]);                         /* 0x004AE0 */
        wr16(m, a2 + 0x58u, 0x25u);                                   /* 0x004AE4 */
        r->d[7] = 0u;                                                 /* 0x004AEA, 0x004AEC */
    } else {
        wr8(m, a2 + 0xE5u, (uint8_t)r->d[0]);                         /* 0x004AEE */
        wr16(m, a2 + 0x58u, 0x26u);                                   /* 0x004AF2 */
        r->d[7] = 0xFFFFFFFFu;                                        /* 0x004AF8 */
        if (call(m, r, 0x004AFEu, result_sound) != 0) return -1;      /* 0x004AFA */
        if (rd16(m, 0x1FFFFEu) == 1u) {                               /* 0x004AFE, 0x004B06 */
            /* The game never gets here: the region word 0x1FFFFE is 3 in this ROM set (captured by entering at 0x004B08). */
L_004B08:
            if (!rd8(m, a2 + 0xE9u) &&                                /* 0x004B08, 0x004B0C */
                (int16_t)rd16(m, a3 + 0x60u) < 0) {                   /* 0x004B0E, 0x004B12 */
                if (call_word(m, r, 0x6Bu, 0x004B1Cu, Kk_000CC4) != 0) return -1; /* 0x004B14, 0x004B18, 0x004B1C */
                wr16(m, a5 + 0x3144u, 0xFFFFu);                       /* 0x004B1E */
            }
        }
    }
    wr16(m, a3 + 0x58u, 0x27u);                                       /* 0x004B24 */
    if (rd8(m, a2 + 0xE9u)) {                                         /* 0x004B2A, 0x004B2E */
        push_long(m, r, 0xBu);                                        /* 0x004B30 */
        push_word(m, r, 0x18u);                                       /* 0x004B36 */
        if (call(m, r, 0x004B3Eu, Kk_000CDC) != 0) return -1;         /* 0x004B3A */
        r->a[7] += 6u;                                                /* 0x004B3E */
        if (call(m, r, 0x004B44u, Kk_004C7A) != 0) return -1;         /* 0x004B40 */
        return yield_frame(m, r, 0x5Au, 0x004B4Cu);                   /* 0x004B44, 0x004B48 */
    }

    r->d[6] = 0u;                                                     /* 0x004B52 */
    if (rd8(m, a3 + 0xE9u)) {                                         /* 0x004B54, 0x004B58 */
        push_long(m, r, 0xAu);                                        /* 0x004B5A */
        push_word(m, r, 0x18u);                                       /* 0x004B60 */
        if (call(m, r, 0x004B68u, Kk_000CDC) != 0) return -1;         /* 0x004B64 */
        r->a[7] += 6u;                                                /* 0x004B68 */
        r->d[6] = 0xFFFFFFFFu;                                        /* 0x004B6A */
        uint16_t wins = (uint16_t)(rd16(m, a5 + 0x13BEu) + 1u);       /* 0x004B6C */
        wr16(m, a5 + 0x13BEu, wins);
        if ((int16_t)wins > 0x1F)                                     /* 0x004B70, 0x004B76 */
            wr16(m, a5 + 0x13BEu, 0x1Fu);                             /* 0x004B78, 0x004B7E */
    } else {
        r->d[0] = 0u;                                                 /* 0x004B80 */
        r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x56u));             /* 0x004B82 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xCu));      /* 0x004B86 */
        push_long(m, r, r->d[0]);                                     /* 0x004B8A */
        push_word(m, r, 0x18u);                                       /* 0x004B8C */
        if (call(m, r, 0x004B94u, Kk_000CDC) != 0) return -1;         /* 0x004B90 */
        r->a[7] += 6u;                                                /* 0x004B94 */
    }
    if (call(m, r, 0x004B9Au, Kk_004C7A) != 0) return -1;             /* 0x004B96 */
    return yield_frame(m, r, 0x5Au, 0x004BA2u);                       /* 0x004B9A, 0x004B9E */

L_004BA2:
    r->a[7] += 2u;                                                    /* 0x004BA2 */
    r->a[0] = 0x61C180u;                                              /* 0x004BA4 */
    for (unsigned i = 0; i <= 0x29Fu; ++i) {                          /* 0x004BAA, 0x004BB0 */
        wr32(m, r->a[0], 0u);                                         /* 0x004BAE */
        r->a[0] += 4u;
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);                             /* 0x004BB0 */
    push_long(m, r, r->d[6]);                                         /* 0x004BB4 */
    push_long(m, r, 0x004BBEu);                                       /* 0x004BB8 */
    if (start_result_display(m, r) != 0) return -1;
    return poll_result_display(m, r);

L_00AFAE:
    r->a[7] += 2u;                                                    /* 0x00AFAE */
    if (rd8(m, a5 + 0x3146u)) return poll_result_display(m, r);       /* 0x00AFB0, 0x00AFB4 */
    wr16(m, a5 - 0x1E96u, 0u);                                        /* 0x00AFB6 */
    {
        const uint32_t ra = rd32(m, r->a[7]);                         /* 0x00AFBA rts */
        r->a[7] += 4u;
        if (ra != 0x004BBEu) { r->pc = ra; return 0; }                 /* called from another place */
    }
L_004BBE:
    r->d[6] = rd32(m, r->a[7]);                                       /* 0x004BBE */
    r->a[7] += 4u;
    if (rd16(m, a5 + 0x45ACu) != 0xBu ||                              /* 0x004BC2, 0x004BC8 */
        rd16(m, a5 + 0x13A6u) != 0xCu ||                              /* 0x004BCA, 0x004BD0 */
        (int16_t)r->d[7] >= 0 ||                                      /* 0x004BD2, 0x004BD4 */
        !(uint16_t)r->d[6]) goto L_004C24;                            /* 0x004BD6, 0x004BD8 */
    wr8(m, a5 + 0x75E6u, 0xFFu);                                      /* 0x004BDA */
    if (call_word(m, r, 8u, 0x004BE6u, Kk_000B56) != 0) return -1;    /* 0x004BDE, 0x004BE2, 0x004BE6 */
    if (call_word(m, r, 0xEu, 0x004BF0u, Kk_000B56) != 0) return -1;  /* 0x004BE8, 0x004BEC, 0x004BF0 */
    if (call_word(m, r, 0x3Eu, 0x004BFAu, Kk_000B56) != 0) return -1; /* 0x004BF2, 0x004BF6, 0x004BFA */
    if (call_word(m, r, 0x5Eu, 0x004C04u, Kk_000B56) != 0) return -1; /* 0x004BFC, 0x004C00, 0x004C04 */
    if (call(m, r, 0x004C0Au, Kk_0025DA) != 0) return -1;             /* 0x004C06 */
    goto L_004C0A;
L_004C12:
    r->a[7] += 2u;                                                    /* 0x004C12 */
    if (rd8(m, a5 + 0x75E6u)) goto L_004C0A;                          /* 0x004C14, 0x004C18 */
    if (call(m, r, 0x004C1Eu, stop_display_tasks) != 0) return -1;    /* 0x004C1A */
    wr8(m, a5 + 0x139Au, 0u);                                         /* 0x004C1E */
    goto L_004C8E;                                                    /* 0x004C22 */
L_004C0A:
    return yield_frame(m, r, 1u, 0x004C12u);                          /* 0x004C0A, 0x004C0E */

L_004B4C:
    r->a[7] += 2u;                                                    /* 0x004B4C, 0x004B4E */
L_004C24:
    if ((int8_t)r->d[7] < 0)                                          /* 0x004C24, 0x004C26 */
        goto L_004C8E;
    if (rd16(m, a5 + 0x13A4u) == 4u)                                  /* 0x004C2A, 0x004C30 */
        goto L_004C8E;
    push_long(m, r, 0x004C38u);                                       /* 0x004C34 */
    r->d[3] = 0u;                                                     /* 0x00A974 */
    r->d[4] = 0xFu;                                                   /* 0x00A976 */
    r->d[5] = set_word(r->d[5], 0x1Fu);                               /* 0x00A978 */
    return fade_frame(m, r);

L_00A9E2:
    /* 0x00A974 is shared: the stacked return address tells which task is fading */
    if (rd32(m, r->a[7] + 2u) == 0x06F958u) return Kk_06F826(m, r);
    r->a[7] += 2u;                                                    /* 0x00A9E2 */
    if ((uint16_t)r->d[4]) {                                          /* 0x00A9E4, 0x00A9E6 */
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + 1u));        /* 0x00A9E8 */
        r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));        /* 0x00A9EA */
    }
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u));            /* 0x00A9EC */
    if ((uint16_t)r->d[5] != 0xFFFFu) return fade_frame(m, r);
    {
        const uint32_t ra = rd32(m, r->a[7]);                         /* 0x00A9F0 rts */
        r->a[7] += 4u;
        if (ra != 0x004C38u) { r->pc = ra; return 0; }                 /* called from another place */
    }
L_004C38:
    if (call(m, r, 0x004C3Cu, stop_display_tasks) != 0) return -1;    /* 0x004C38 */
    wr8(m, a5 + 0x139Au, 0u);                                         /* 0x004C3C */
    uint8_t players = (uint8_t)(rd8(m, a5 + 0x139Fu) +                /* 0x004C40, 0x004C44 */
                                rd8(m, a5 + 0x13A1u));
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | players;
    if (!players) {                                                   /* 0x004C48 */
        r->pc = 0x0043E4u;
        return 0;
    }
    if (call(m, r, 0x004C50u, Kk_0026BA) != 0) return -1;             /* 0x004C4C */
    if (call(m, r, 0x004C54u, reset_playfields) != 0) return -1;      /* 0x004C50 */
    if (call_word(m, r, 0x11u, 0x004C5Cu, Kk_000B98) != 0) return -1; /* 0x004C54, 0x004C58, 0x004C5C */
    if (call_word(m, r, 0x12u, 0x004C66u, Kk_000B98) != 0) return -1; /* 0x004C5E, 0x004C62, 0x004C66 */
    return yield_frame(m, r, 1u, 0x004C70u);                          /* 0x004C68, 0x004C6C */

L_004C70:
    r->a[7] += 2u;                                                    /* 0x004C70 */
    if (call(m, r, 0x004C76u, Kk_0055B2) != 0) return -1;             /* 0x004C72 */
    r->pc = 0x004714u;                                                /* 0x004C76 */
    return 0;
L_004C8E:
    r->pc = 0x004C8Eu;                                                /* 0x004C26, 0x004C30 */
    return 0;
}
