/* ROM 0x027BBA: animate sixteen projected sprites through their entrance, rotation, and exit. */
#include "kk_auto.h"

enum animation_phase {
    ENTRANCE,
    ROTATION,
    SPREAD,
    EXIT
};

static uint16_t tick_phase(const f3mem_t *m, uint32_t counter)
{
    const uint16_t remaining = rd16(m, counter) - 1u;
    wr16(m, counter, remaining);
    return remaining;
}

int Kk_027BBA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t frame = r->a[6];
    const uint32_t counter = frame - 0x104u;
    const uint32_t clock = r->a[5] - 0x7EECu;
    enum animation_phase phase;
    uint32_t draw_return;
    uint32_t resume;

    switch (r->pc) {
    case 0x027BBAu:
        r->d[6] = 0u;                                          /* 0x027BBA */
        wr16(m, counter, 39u);                                 /* 0x027BBC */
        phase = ENTRANCE;
        break;
    case 0x027C42u:
        r->a[7] += 2u;                                        /* 0x027C42 */
        r->d[0] = set_word(r->d[0], rd16(m, frame - 0x102u));    /* 0x027C44 */
        r->d[0] = set_word(r->d[0], r->d[0] - r->d[6]);          /* 0x027C48 */
        r->d[1] = 9u;                                         /* 0x027C4A */
        r->d[0] = set_word(r->d[0], (int16_t)r->d[0] >> 9);      /* 0x027C4C */
        r->d[6] = set_word(r->d[6], r->d[6] + r->d[0]);          /* 0x027C4E */
        phase = ENTRANCE;
        if ((int16_t)tick_phase(m, counter) < 0) {             /* 0x027C50..0x027C54 */
            wr16(m, counter, 199u);                           /* 0x027C58 */
            phase = ROTATION;
        }
        break;
    case 0x027CA6u:
        r->a[7] += 2u;                                        /* 0x027CA6 */
        r->d[0] = set_word(r->d[0], rd16(m, frame - 0x102u));    /* 0x027CA8 */
        r->d[0] = set_word(r->d[0], r->d[0] - r->d[6]);          /* 0x027CAC */
        r->d[0] = set_word(r->d[0], (int16_t)r->d[0] >> 7);      /* 0x027CAE */
        r->d[6] = set_word(r->d[6], r->d[6] + r->d[0]);          /* 0x027CB0 */
        phase = ROTATION;
        if ((int16_t)tick_phase(m, counter) < 0) {             /* 0x027CB2..0x027CB6 */
            r->d[5] = 0u;                                     /* 0x027CB8 */
            wr16(m, counter, 59u);                            /* 0x027CBA */
            phase = SPREAD;
        }
        break;
    case 0x027D0Au:
        r->a[7] += 2u;                                        /* 0x027D0A */
        r->d[0] = set_word(r->d[0], r->d[6]);                   /* 0x027D0C */
        r->d[0] = set_word(r->d[0], (int16_t)r->d[0] >> 5);      /* 0x027D0E */
        r->d[6] = set_word(r->d[6], r->d[6] - r->d[0]);          /* 0x027D10 */
        phase = SPREAD;
        if ((int16_t)tick_phase(m, counter) < 0) {             /* 0x027D12..0x027D16 */
            wr16(m, counter, 59u);                            /* 0x027D18 */
            r->d[3] = set_word(r->d[3], rd16(m, clock));         /* 0x027D1E */
            r->d[4] = 0x200u;                                 /* 0x027D22 */
            phase = EXIT;
        }
        break;
    case 0x027D7Cu:
        r->a[7] += 2u;                                        /* 0x027D7C */
        r->d[4] -= 12u;                                       /* 0x027D7E */
        if ((int16_t)tick_phase(m, counter) < 0) {             /* 0x027D84..0x027D88 */
            push_long(m, r, 0x027D8Eu);                        /* 0x027D8A */
            r->pc = 0x000CFEu;
            return 0;
        }
        phase = EXIT;
        break;
    default:
        return -1;
    }

    if (phase == EXIT) {
        r->d[2] = set_word(r->d[2], rd16(m, clock));             /* 0x027D28 */
        r->d[2] = set_word(r->d[2], r->d[2] - r->d[3]);          /* 0x027D2C */
        r->d[3] = set_word(r->d[3], rd16(m, clock));             /* 0x027D2E */
        r->d[2] = set_word(r->d[2], 0u - r->d[2]);              /* 0x027D32 */
        r->d[5] = 0u;                                         /* 0x027D34 */
    }
    r->d[7] = 15u;                                            /* 0x027BC2, 0x027C5E, 0x027CC0, 0x027D36 */
    r->a[4] = frame - 0x100u;                                 /* 0x027BC4, 0x027C60, 0x027CC2, 0x027D38 */
    r->a[3] = rd32(m, frame - 0x108u);                        /* 0x027BC8, 0x027C64, 0x027CC6, 0x027D3C */

    do {
        const uint32_t target = r->a[3];
        const uint32_t sprite = r->a[4];
        const uint32_t radius = rd32(m, sprite + 4u);
        const uint32_t height = rd32(m, sprite + 8u);

        switch (phase) {
        case ENTRANCE: {
            int32_t delta = (int32_t)(((uint32_t)rd16(m, target + 2u) << 16) - radius) >> 4; /* 0x027BCC..0x027BDA */
            r->d[2] = (uint32_t)(delta >> 1);                 /* 0x027BDC..0x027BDE */
            delta += delta >> 1;                             /* 0x027BE0 */
            if (delta < 0x1800)                               /* 0x027BE2..0x027BE8 */
                delta = 0x1800;                               /* 0x027BEA */
            r->d[1] = radius + (uint32_t)delta;                /* 0x027BF0 */
            wr32(m, sprite + 4u, r->d[1]);                     /* 0x027BF2 */

            const uint32_t target_height = (uint32_t)(int32_t)(int16_t)rd16(m, target + 4u) << 8; /* 0x027BF6..0x027BFC */
            delta = (int32_t)(target_height - height) >> 4;    /* 0x027BFE..0x027C04 */
            r->d[2] = (uint32_t)(delta >> 1);                 /* 0x027C06..0x027C08 */
            delta += delta >> 1;                              /* 0x027C0A */
            if (delta < 0x18)                                 /* 0x027C0C..0x027C12 */
                delta = 0x18;                                 /* 0x027C14 */
            r->d[1] = height + (uint32_t)delta;                /* 0x027C16 */
            wr32(m, sprite + 8u, r->d[1]);                     /* 0x027C18 */
            draw_return = 0x027C2Eu;                            /* 0x027C2A */
            break;
        }
        case ROTATION:
            r->d[1] = 10u;                                    /* 0x027C6C */
            wr32(m, sprite + 4u, radius + (uint32_t)((int32_t)radius >> 10)); /* 0x027C68..0x027C70 */
            draw_return = 0x027C92u;                            /* 0x027C8E */
            break;
        case SPREAD:
            r->d[5] += 0x40u;                                 /* 0x027CCA */
            wr32(m, sprite + 4u, radius - r->d[5]);            /* 0x027CD0 */
            draw_return = 0x027CF4u;                            /* 0x027CF0 */
            break;
        case EXIT:
            wr32(m, sprite + 4u, radius + 0x300000u);          /* 0x027D40 */
            wr32(m, sprite + 8u, height + r->d[5]);            /* 0x027D48 */
            r->d[5] += r->d[4];                               /* 0x027D4C */
            r->d[0] = (uint32_t)((int16_t)(rd16(m, sprite + 4u) + 0x100u) *
                                (int16_t)r->d[2]);            /* 0x027D4E..0x027D56 */
            wr32(m, sprite + 8u, rd32(m, sprite + 8u) + r->d[0]); /* 0x027D58 */
            draw_return = 0x027D64u;                            /* 0x027D60 */
            break;
        default:
            return -1;
        }

        if (phase == ROTATION || phase == SPREAD) {
            r->d[1] = 9u;                                     /* 0x027C78, 0x027CD8 */
            wr32(m, sprite + 8u, height + (uint32_t)((int32_t)height >> 9)); /* 0x027C74..0x027C7C, 0x027CD4..0x027CDC */
        }
        if (phase != EXIT) {
            const int16_t spin = (int16_t)(rd16(m, target + 6u) - 0x14B4u);
            r->d[0] = (uint32_t)(spin * (int16_t)r->d[6]) << 5; /* 0x027C1C..0x027C26, 0x027C80..0x027C8A, 0x027CE0..0x027CEA */
            wr32(m, sprite, rd32(m, sprite) + r->d[0]);        /* 0x027C28, 0x027C8C, 0x027CEC */
        }

        if (phase == SPREAD)
            push_long(m, r, r->d[5]);                          /* 0x027CEE */
        if (phase == EXIT)
            push_movem(m, r, 0x003Cu);                         /* 0x027D5C */
        push_long(m, r, draw_return);
        if (Kk_027D8E(m, r) < 0)
            return -1;
        if (phase == SPREAD) {
            r->d[5] = rd32(m, r->a[7]);                        /* 0x027CF4 */
            r->a[7] += 4u;
        }
        if (phase == EXIT) {
            for (unsigned i = 2; i <= 5; ++i, r->a[7] += 4u)  /* 0x027D64 */
                r->d[i] = rd32(m, r->a[7]);
        }
        r->a[3] += 8u;                                        /* 0x027C2E, 0x027C92, 0x027CF6, 0x027D68 */
        r->a[4] += 16u;                                       /* 0x027C32, 0x027C96, 0x027CFA, 0x027D6C */
        r->d[7] = set_word(r->d[7], r->d[7] - 1u);              /* 0x027C36, 0x027C9A, 0x027CFE, 0x027D70 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    switch (phase) {
    case ENTRANCE: resume = 0x027C42u; break;                   /* 0x027C3A..0x027C3E */
    case ROTATION: resume = 0x027CA6u; break;                   /* 0x027C9E..0x027CA2 */
    case SPREAD: resume = 0x027D0Au; break;                     /* 0x027D02..0x027D06 */
    case EXIT: resume = 0x027D7Cu; break;                       /* 0x027D74..0x027D78 */
    default: return -1;
    }
    push_word(m, r, 1u);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}
