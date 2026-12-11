/* ROM 0x005AE4: apply a pending sound mix adjustment. */
#include "gl_auto.h"

/* ROM 0x005A5A: read the default sound volume for the command in D0. */
static void read_sound_volume(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[0]);                             /* 0x005A5A */
    uint32_t table = rd32(m, r->a[5] + 0x709Cu);          /* 0x005A5C */
    uint32_t command = rd32(m, table + (uint16_t)r->d[0] * 4u);
    r->d[0] = set_word(r->d[0], rd8(m, command + 2u));    /* 0x005A60, 0x005A66 */
    r->a[0] = rd32(m, r->a[7]);                           /* 0x005A6A */
    r->a[7] += 8u;                                       /* 0x005A6C */
}

/* ROM 0x0B55EA: submit a length-prefixed message to the sound ring buffer. */
static uint16_t write_sound_message(const f3mem_t *m, f3regs_t *r, uint16_t head)
{
    uint32_t message = r->a[5] + 0x7122u;                 /* 0x0B55EA, 0x0B55EE */
    unsigned length = rd8(m, message);                   /* 0x0B55F0 */
    wr8(m, 0xC00000u + head, (uint8_t)length);            /* 0x0B55F2, 0x0B55F6, 0x0B55F8 */
    for (unsigned i = 1; i < length; ++i) {              /* 0x0B5604 */
        head = (head + 1u) & 0x3FFu;                     /* 0x0B55FE, 0x0B5600 */
        wr8(m, 0xC00000u + head, rd8(m, message + i));     /* 0x0B55FA */
    }
    r->a[7] += 4u;                                       /* 0x0B5608 */
    return (head + 1u) & 0x3FFu;                         /* 0x0B55FE, 0x0B5600 */
}

/* ROM 0x0B594C: update the mix of an active sound. */
static void update_active_sound(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x0703u);                           /* 0x0B594C */
    uint32_t args = r->a[7] + 24u;                       /* 0x0B5950 */
    uint32_t table = rd32(m, r->a[5] + 0x709Cu);          /* 0x0B5954 */
    uint32_t sound = rd32(m, table + rd16(m, args) * 4u) + 1u; /* 0x0B5958, 0x0B595C */
    uint8_t channel = rd8(m, sound);                     /* 0x0B5960, 0x0B5962 */
    uint32_t active = r->a[5] + 0x70A2u + (channel & 0x7Fu); /* 0x0B5964, 0x0B5968 */

    if (rd8(m, active) != 0) {                           /* 0x0B596C, 0x0B5970 */
        uint16_t head = rd16(m, 0xC00480u) >> 1;          /* 0x0B5972, 0x0B5978, 0x0B597C */
        if (rd8(m, args + 5u) & 0x80u)                   /* 0x0B597E, 0x0B5982 */
            wr8(m, args + 5u, rd8(m, sound + 1u));        /* 0x0B5984 */
        if (rd8(m, args + 7u) & 0x80u)                   /* 0x0B598A, 0x0B598E */
            wr8(m, args + 7u, rd8(m, sound + 1u));        /* 0x0B5990 */
        uint32_t message = r->a[5] + 0x7122u;             /* 0x0B5996 */
        wr16(m, message, 0x0789u);                       /* 0x0B599A */
        wr8(m, message + 2u, channel);                   /* 0x0B599E */
        wr8(m, message + 3u, rd8(m, args + 5u));          /* 0x0B59A0 */
        wr8(m, message + 4u, rd8(m, args + 7u));          /* 0x0B59A4 */
        wr8(m, message + 5u, rd8(m, args + 3u));          /* 0x0B59A8 */
        wr8(m, message + 6u, 0u);                        /* 0x0B59AC */
        push_long(m, r, 0x0B59B4u);                     /* 0x0B59B0 */
        head = write_sound_message(m, r, head);
        wr16(m, 0xC00480u, head * 2u);                   /* 0x0B59B4, 0x0B59B6 */
    }

    r->a[7] += 24u;                                      /* 0x0B59BA, 0x0B59BE */
}

int Gl_005AE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t pending = r->a[5] - 0x5CEAu;
    uint16_t request = rd16(m, pending);                 /* 0x005AE4 */
    r->d[1] = set_word(r->d[1], request);
    if (request != 0) {                                  /* 0x005AE8 */
        wr16(m, pending, 0u);                            /* 0x005AEA */
        if (request <= 14u) {                            /* 0x005AEE, 0x005AF2 */
            uint16_t sound = rd16(m, 0x005A3Cu + request * 2u); /* 0x005AF4 */
            r->d[1] = set_word(r->d[1], sound);
            r->d[0] = set_word(r->d[0], sound);           /* 0x005AFA */
            push_long(m, r, 0x005B00u);                  /* 0x005AFC */
            read_sound_volume(m, r);
            push_word(m, r, 0u);                        /* 0x005B00 */
            push_word(m, r, (uint16_t)r->d[0]);          /* 0x005B04 */
            push_word(m, r, 0x2Au);                     /* 0x005B06 */
            push_word(m, r, sound);                     /* 0x005B0A */
            push_long(m, r, 0x005B12u);                  /* 0x005B0C */
            update_active_sound(m, r);
            r->a[7] += 8u;                               /* 0x005B12 */
        }
    }
    r->a[7] += 4u;                                       /* 0x005B14 */
    return 0;
}
