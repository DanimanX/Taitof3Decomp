/* ROM 0x045C7C: send a sound fade immediately or defer it while audio delays run.
 * Round 2: 0x0F464A writes its movem.l d0-d1/a0-a2 frame; the duplicate
 * push of d0 in the body was removed. */
#include "bb_auto.h"
/* ROM 0x0F464A: enqueue sound command 0x89 for an active sound channel. */
static int enqueue_fade(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    (void)a5;
    uint16_t sound = rd16(m, sp + 4u);                         /* 0x0F464E */
    uint32_t table = rd32(m, a5 - 0x7348u);                     /* 0x0F4652 */
    uint32_t entry = rd32(m, table + 4u * (int16_t)sound) + 1u; /* 0x0F4656-0x0F465A */
    uint8_t channel = rd8(m, entry);                           /* 0x0F465E-0x0F4662 */

    r->a[7] = sp - 20u;                                       /* 0x0F464A movem.l d0-d1/a0-a2,-(a7) */
    wr32(m, sp - 20u, r->d[0]);
    wr32(m, sp - 16u, r->d[1]);
    wr32(m, sp - 12u, r->a[0]);
    wr32(m, sp - 8u, r->a[1]);
    wr32(m, sp - 4u, r->a[2]);
    if (rd8(m, a5 - 0x7340u + (channel & 0x7Fu))) {           /* 0x0F4666-0x0F466E */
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

static int s_045C7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (!rd16(m, a5 + 0x20CCu) && !rd8(m, a5 + 0x21DCu))  /* 0x045C80-0x045C8A */
        return sound_fade_tail(m, r);                       /* fall through to 0x045C8C */
    wr8(m, a5 + 0x21DEu, 1u);                               /* 0x045CD2 */
    r->d[0] = rd32(m, r->a[7]);                             /* 0x045CD8 */
    r->a[7] += 8u;                                          /* 0x045CD8, 0x045CDC */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d0 at entry (movem.l d0,-(a7))
 * and pops it before the rts; the body is s_045C7C (unchanged translation). */
int Bb_045C7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    int rc;

    r->a[7] = sp0 - 0x4u;                    /* movem.l d0,-(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    rc = s_045C7C(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
