/* ROM 0x00434A: entry branch into the round-start task at 0x0043A4; segment from the entry to its first yield at 0x00458E. */
#include "kk_auto.h"

static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                int (*routine)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return routine(m, r);
}

static int call_word(const f3mem_t *m, f3regs_t *r, uint16_t arg, uint32_t ret,
                     int (*routine)(const f3mem_t *, f3regs_t *))
{
    push_word(m, r, arg);
    int status = call(m, r, ret, routine);
    r->a[7] += 2u;
    return status;
}

/* ROM 0x096C5C: copy a sound command into the DPRAM ring. */
static void copy_sound_command(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, ret);
    uint32_t source = r->a[5] + 0x76A2u;                           /* 0x096C5C */
    uint16_t count = rd8(m, source);                               /* 0x096C60-0x096C62 */
    uint16_t index = (uint16_t)r->d[1];
    do {
        wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)index,
            rd8(m, source++));                                     /* 0x096C64, 0x096C6C */
        index = (index + 1u) & 0x3FFu;                             /* 0x096C70-0x096C72 */
    } while (--count != 0u);                                       /* 0x096C68-0x096C76 */
    r->d[1] = set_word(r->d[1], index);
    r->a[7] += 4u;                                                 /* 0x096C7A */
}

/* 0x096F16: clear an active sample and queue its two stop commands. */
static void stop_sample(const f3mem_t *m, f3regs_t *r)
{
    uint32_t slot = r->a[5] + 0x7622u + (rd8(m, r->a[0]) & 0x7Fu); /* 0x096F16-0x096F22 */
    uint8_t id = rd8(m, slot);
    if (id != 0u) {                                                /* 0x096F26 */
        wr8(m, slot, 0u);                                          /* 0x096F28 */
        uint32_t buffer = r->a[5] + 0x76A2u;                       /* 0x096F2C */
        wr16(m, buffer, 0x0486u);                                  /* 0x096F30 */
        wr8(m, buffer + 2u, id);                                   /* 0x096F34 */
        wr8(m, buffer + 3u, 0u);                                   /* 0x096F36 */
        copy_sound_command(m, r, 0x096F3Eu);                       /* 0x096F3A */
        wr16(m, buffer, 0x0382u);                                  /* 0x096F3E-0x096F42 */
        wr8(m, buffer + 2u, id);                                   /* 0x096F46 */
        copy_sound_command(m, r, 0x096F4Cu);                       /* 0x096F48 */
    }
    r->a[7] += 4u;                                                 /* 0x096F4C */
}

/* ROM 0x096ED4: look up the current sound and dispatch its stop command. */
static int stop_sound(const f3mem_t *m, f3regs_t *r)
{
    for (int i = 3; i >= 0; --i)                                   /* 0x096ED4 movem.l */
        push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);
    int16_t id = (int16_t)rd16(m, r->a[7] + 0x20u);                /* 0x096ED8 */
    r->a[1] = 0xC00000u;                                           /* 0x096EDC */
    r->d[1] = set_word(r->d[1], rd16(m, 0xC00480u) >> 1);          /* 0x096EE2-0x096EE6 */
    r->a[0] = rd32(m, rd32(m, r->a[5] + 0x761Cu) + (uint32_t)(id * 4)); /* 0x096EE8-0x096EEC */
    uint8_t type = rd8(m, r->a[0]++);                              /* 0x096EF0-0x096EF2 */
    r->d[0] = rd16(m, 0x096F0Cu + 2u * type);                      /* 0x096EF4-0x096EFA */
    push_long(m, r, 0x096F00u);                                    /* 0x096EFC */
    switch (r->d[0]) {
    case 0x0Au:
        stop_sample(m, r);
        break;
    case 0x42u:
        if (Kk_096F4E(m, r) != 0)
            return -1;
        break;
    case 0x7Eu:
        r->a[7] += 4u;                                             /* 0x096F8A rts */
        break;
    default:
        return -1;
    }
    wr16(m, 0xC00480u, (uint16_t)(r->d[1] * 2u));                  /* 0x096F00-0x096F02 */
    for (unsigned i = 0; i < 3; ++i)                               /* 0x096F06 movem.l */
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    for (unsigned i = 0; i < 4; ++i)
        r->a[i] = rd32(m, r->a[7] + 12u + 4u * i);
    r->a[7] += 32u;                                                /* 0x096F06-0x096F0A */
    return 0;
}

/* ROM 0x097068: queue a sound start command. Local copy: Kk_097068 in src reads its first argument at the wrong stack offset. */
static void start_sound(const f3mem_t *m, f3regs_t *r)
{
    for (int i = 2; i >= 0; --i)                                   /* 0x097068 movem.l d0-d1/a0-a2 */
        push_long(m, r, r->a[i]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    const uint32_t sp = r->a[7];
    const int16_t arg = (int16_t)rd16(m, sp + 0x18u);              /* 0x09706C */
    uint32_t a0 = rd32(m, rd32(m, r->a[5] + 0x761Cu) + (uint32_t)(arg * 4)) + 1u; /* 0x097070-0x097078 */
    const uint8_t ch = rd8(m, a0) & 0x7Fu;                         /* 0x09707C-0x097080 */

    if (rd8(m, r->a[5] + 0x7622u + ch) != 0u) {                    /* 0x097084-0x09708C */
        r->a[1] = 0xC00000u;                                       /* 0x09708E */
        r->d[1] = set_word(r->d[1], rd16(m, 0xC00480u) >> 1);      /* 0x097094-0x097098 */
        if (rd8(m, sp + 0x1Du) & 0x80u)                            /* 0x09709A-0x09709E */
            wr8(m, sp + 0x1Du, rd8(m, a0 + 1u));                   /* 0x0970A0 */
        if (rd8(m, sp + 0x1Fu) & 0x80u)                            /* 0x0970A6-0x0970AA */
            wr8(m, sp + 0x1Fu, rd8(m, a0 + 1u));                   /* 0x0970AC */
        const uint32_t buf = r->a[5] + 0x76A2u;                    /* 0x0970B2 */
        wr16(m, buf, 0x0789u);                                     /* 0x0970B6 */
        wr8(m, buf + 2u, rd8(m, a0));                              /* 0x0970BA */
        wr8(m, buf + 3u, rd8(m, sp + 0x1Du));                      /* 0x0970BC */
        wr8(m, buf + 4u, rd8(m, sp + 0x1Fu));                      /* 0x0970C0 */
        wr8(m, buf + 5u, rd8(m, sp + 0x1Bu));                      /* 0x0970C4 */
        wr8(m, buf + 6u, 0u);                                      /* 0x0970C8 */
        copy_sound_command(m, r, 0x0970D0u);                       /* 0x0970CC */
        wr16(m, 0xC00480u, (uint16_t)(r->d[1] * 2u));              /* 0x0970D0-0x0970D2 */
    }

    r->d[0] = rd32(m, sp);                                         /* 0x0970D6 movem.l */
    r->d[1] = rd32(m, sp + 4u);
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = rd32(m, sp + 8u + 4u * i);
    r->a[7] = sp + 24u;                                            /* 0x0970DA rts */
}

int Kk_00434A(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x00434Au) {
        return -1;
    }
    const uint32_t a5 = r->a[5];                                   /* 0x00434A bra.b $43a4 */

    wr8(m, a5 + 0x139Au, 0u);                                      /* 0x0043A4 sf.b */
    wr16(m, a5 + 0x13A4u, 0u);                                     /* 0x0043A8 */
    r->a[0] = a5 + 0x31CCu;                                        /* 0x0043AC */
    r->a[1] = a5 + 0x33CCu;                                        /* 0x0043B0 */
    wr16(m, r->a[0] + 0xE4u, 0u);                                  /* 0x0043B4 */
    wr16(m, r->a[1] + 0xE4u, 0u);                                  /* 0x0043B8 */
    wr16(m, r->a[0] + 0xEAu, 0u);                                  /* 0x0043BC */
    wr16(m, r->a[1] + 0xEAu, 0u);                                  /* 0x0043C0 */
    wr16(m, r->a[0] + 0xECu, 0u);                                  /* 0x0043C4 */
    wr16(m, r->a[1] + 0xECu, 0u);                                  /* 0x0043C8 */

    push_word(m, r, 0u);                                           /* 0x0043CC */
    push_word(m, r, 0x60u);                                        /* 0x0043D0 */
    push_word(m, r, 0x28u);                                        /* 0x0043D4 */
    push_word(m, r, rd16(m, a5 + 0x13ACu));                        /* 0x0043D8 */
    push_long(m, r, 0x0043E2u);                                    /* 0x0043DC jsr $97068 */
    start_sound(m, r);
    r->a[7] += 8u;                                                 /* 0x0043E2 */

    wr16(m, a5 + 0x13A4u, (uint16_t)(rd16(m, a5 + 0x13A4u) + 1u)); /* 0x0043E4 */
    wr8(m, a5 + 0x13A2u, 0u);                                      /* 0x0043E8 */
    wr8(m, a5 - 0x7EA0u, 0u);                                      /* 0x0043EC */
    if (rd16(m, a5 + 0x13A4u) != 1u || rd8(m, a5 + 0x45B6u) != 0u) { /* 0x0043F0-0x0043FC */
        wr16(m, a5 + 0x13A8u, 0u);                                 /* 0x0043FE */
        r->d[0] = rd32(m, a5 + 0x13C2u);                           /* 0x004402 */
        wr16(m, a5 - 0x1E90u, (uint16_t)r->d[0]);                  /* 0x004406 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);               /* 0x00440A swap */
        wr16(m, a5 - 0x1E96u, (uint16_t)r->d[0]);                  /* 0x00440C */
    }
    if (rd16(m, a5 + 0x13A4u) != 1u)                               /* 0x004410 cmpi.w ; 0x004416 beq.w $4536 */
        return -1;                                                 /* 0x00441A (not counted: impossible, $13A4 was cleared and counted up to 1 above) */

    if (call_word(m, r, 0x3Eu, 0x00453Eu, Kk_000C4C) < 0)          /* 0x004536-0x00453E */
        return -1;
    if (call_word(m, r, 0x08u, 0x004548u, Kk_000C4C) < 0)          /* 0x004540-0x004548 */
        return -1;
    if (call_word(m, r, 0x4Bu, 0x004552u, Kk_000BEA) < 0)          /* 0x00454A-0x004552 */
        return -1;

    r->a[0] = a5 + 0x31CCu;                                        /* 0x004554 */
    if (rd8(m, r->a[0] + 0xE8u) != 7u)                             /* 0x004558 ; 0x00455E */
        r->a[0] = a5 + 0x33CCu;                                    /* 0x004560 */
    if (rd8(m, r->a[0] + 0xE8u) == 7u) {                           /* 0x004564 ; 0x00456A */
        if (call_word(m, r, 0x60u, 0x004574u, Kk_000CD2) < 0)      /* 0x00456C-0x004574 */
            return -1;
    }
    /* 0x004576 cmpi.w #1,$13a4(a5) ; 0x00457C bne.b $458a */
    if (rd16(m, a5 + 0x13A4u) == 1u) {
        if (call_word(m, r, rd16(m, a5 + 0x13ACu), 0x004588u, stop_sound) < 0) /* 0x00457E-0x004588 */
            return -1;
    }
    push_word(m, r, 0x0Au);                                        /* 0x00458A */
    push_long(m, r, 0x004592u);                                    /* 0x00458E jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
