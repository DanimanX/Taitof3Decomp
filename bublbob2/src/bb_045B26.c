/* ROM 0x045B26: tick both audio delays and service pending requests when idle. */
#include "bb_auto.h"

/* ROM 0x0F464A: enqueue sound command 0x89 for an active sound channel. */
static int enqueue_fade(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint16_t sound = rd16(m, sp + 4u);                         /* 0x0F464E */
    uint32_t table = rd32(m, a5 - 0x7348u);                     /* 0x0F4652 */
    uint32_t entry = rd32(m, table + 4u * (int16_t)sound) + 1u; /* 0x0F4656-0x0F465A */
    uint8_t channel = rd8(m, entry);                           /* 0x0F465E-0x0F4662 */

    if (rd8(m, a5 - 0x7340u + (channel & 0x7Fu))) {           /* 0x0F4666-0x0F466E */
        r->a[7] -= 20u;                                       /* 0x0F464A */
        r->a[0] = entry;                                      /* 0x0F465A */
        r->a[1] = 0xC00000u;                                 /* 0x0F4670 */
        r->d[0] = channel & 0x7Fu;                           /* 0x0F465E-0x0F4662 */
        r->d[1] = set_word(d1, rd16(m, r->a[1] + 0x480u) >> 1); /* 0x0F4676-0x0F467A */
        if (rd8(m, sp + 9u) & 0x80u)                         /* 0x0F467C-0x0F4680 */
            wr8(m, sp + 9u, rd8(m, entry + 1u));             /* 0x0F4682 */
        if (rd8(m, sp + 11u) & 0x80u)                        /* 0x0F4688-0x0F468C */
            wr8(m, sp + 11u, rd8(m, entry + 1u));            /* 0x0F468E */
        uint32_t packet = a5 - 0x72C0u;                      /* 0x0F4694 */
        wr16(m, packet, 0x0789u);                            /* 0x0F4698 */
        wr8(m, packet + 2u, channel);                       /* 0x0F469C */
        wr8(m, packet + 3u, rd8(m, sp + 9u));                /* 0x0F469E */
        wr8(m, packet + 4u, rd8(m, sp + 11u));               /* 0x0F46A2 */
        wr8(m, packet + 5u, rd8(m, sp + 7u));                /* 0x0F46A6 */
        wr8(m, packet + 6u, 0u);                             /* 0x0F46AA */
        r->a[2] = packet + 7u;
        push_long(m, r, 0x0F46B2u);                          /* 0x0F46AE */
        if (Bb_0F4238(m, r) < 0)
            return -1;
        wr16(m, r->a[1] + 0x480u, (uint16_t)(r->d[1] << 1)); /* 0x0F46B2-0x0F46B4 */
    }
    r->d[0] = d0; r->d[1] = d1;                             /* 0x0F46B8 */
    r->a[0] = a0; r->a[1] = a1; r->a[2] = a2;
    r->a[7] = sp + 4u;                                       /* 0x0F46BC */
    return 0;
}

/* ROM 0x045C8C: process the fade request and return through a saved D0 slot. */
static int sound_fade_tail(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t sound = rd16(m, a5 + 0x20C4u);
    if (sound != 0xFFFFu) {                                  /* 0x045C8C-0x045C92 */
        r->d[0] = set_word(r->d[0], sound);                  /* 0x045C94 */
        push_word(m, r, rd16(m, a5 + 0x20D0u));              /* 0x045C98 */
        push_word(m, r, rd16(m, 0x045BBEu + 2u * (int16_t)sound)); /* 0x045C9C */
        push_word(m, r, rd16(m, a5 + 0x20CAu));              /* 0x045CA4 */
        push_word(m, r, sound);                              /* 0x045CA8 */
        push_long(m, r, 0x045CB2u);                          /* 0x045CAC */
        if (enqueue_fade(m, r) < 0)
            return -1;
        r->a[7] += 8u;                                       /* 0x045CB2 */
        wr16(m, a5 + 0x20C4u, 0xFFFFu);                      /* 0x045CB4 */
        wr16(m, a5 + 0x20CCu, rd16(m, a5 + 0x20CAu));         /* 0x045CBA */
        wr8(m, a5 + 0x21DCu, 3u);                            /* 0x045CC0 */
    }
    wr8(m, a5 + 0x21DEu, 0u);                                /* 0x045CC6 */
    r->d[0] = rd32(m, r->a[7]);                              /* 0x045CCC */
    r->a[7] += 8u;                                           /* 0x045CCC, 0x045CD0 */
    return 0;
}

int Bb_045B26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t delay = rd16(m, a5 + 0x20CCu);
    uint8_t cooldown = rd8(m, a5 + 0x21DCu);

    r->d[0] = 0u;                                            /* 0x045B26 */
    if (delay) {                                             /* 0x045B28-0x045B2C */
        wr16(m, a5 + 0x20CCu, delay - 1u);                    /* 0x045B2E */
        ++r->d[0];                                          /* 0x045B32 */
    }
    if (cooldown) {                                          /* 0x045B34-0x045B38 */
        wr8(m, a5 + 0x21DCu, cooldown - 1u);                  /* 0x045B3A */
        ++r->d[0];                                          /* 0x045B3E */
    }
    if (!r->d[0]) {                                          /* 0x045B40-0x045B42 */
        if (rd8(m, a5 + 0x21DDu)) {                          /* 0x045B44-0x045B48 */
            push_long(m, r, 0x045B4Eu);                      /* 0x045B4A */
            if (Bb_045B74(m, r) < 0)
                return -1;
        } else if (rd8(m, a5 + 0x21DEu)) {                   /* 0x045B50-0x045B54 */
            push_long(m, r, 0x045B5Au);                      /* 0x045B56 */
            return sound_fade_tail(m, r);                    /* 0x045CCC consumes the BSR return slot */
        }
    }
    r->a[7] += 4u;                                           /* 0x045B4E, 0x045B5A */
    return 0;
}
