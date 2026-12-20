/* ROM 0x00AA68: tick the continue countdown and draw its prompt until the next frame. */
#include "kk_auto.h"

/* ROM 0x00AEA2: handle a continue request through its first scheduler yield. */
static int continue_request(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    if (rd8(m, r->a[2] + 1u) == 0u) {                            /* 0x00AEA2..0x00AEA6 */
        r->a[7] += 4u;                                          /* 0x00AEA0 */
        return 0;
    }
    const uint8_t pending = rd8(m, a5 + 0x139Eu)                 /* 0x00AEA8..0x00AEAC */
                          + rd8(m, a5 + 0x13A0u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | pending;
    if (pending == 0u)                                          /* 0x00AEB0 */
        wr8(m, a5 + 0x13CFu, 0u);                               /* 0x00AEB2 */
    push_long(m, r, 0x00AEBAu);                                  /* 0x00AEB6 */
    if (Kk_00AB0C(m, r) < 0)
        return -1;
    push_word(m, r, 3u);                                        /* 0x00AEBA */
    push_long(m, r, 0x00AEC2u);                                  /* 0x00AEBE */
    r->pc = 0x000A86u;
    return 1;
}

int Kk_00AA68(const f3mem_t *m, f3regs_t *r)
{
    int request;

    switch (r->pc) {
    case 0x00AA68u:
        goto compare_buttons;
    case 0x00AAC8u:                                              /* 0x00AAC8..0x00AACA */
    case 0x00AB06u:                                              /* 0x00AB06..0x00AB08 */
        r->a[7] += 2u;
        break;
    default:
        return -1;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (rd8(m, r->a[3]) & 0x70u);      /* 0x00AA38, 0x00AA3E */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (rd8(m, r->a[3] + 1u) & 0x70u); /* 0x00AA3A, 0x00AA42 */
    if ((uint8_t)r->d[1] != 0x70u && (uint8_t)r->d[1] != (uint8_t)r->d[0]) { /* 0x00AA46..0x00AA4E */
        r->d[7] = 1u;                                           /* 0x00AA50 */
        goto countdown;                                        /* 0x00AA52 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (rd8(m, r->a[4]) & 7u);       /* 0x00AA54, 0x00AA5A */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (rd8(m, r->a[4] + 1u) & 7u);  /* 0x00AA56, 0x00AA5E */
    if ((uint8_t)r->d[0] != 7u)                                 /* 0x00AA62..0x00AA66 */
        goto countdown;

compare_buttons:
    if ((uint8_t)r->d[1] != (uint8_t)r->d[0])                    /* 0x00AA68..0x00AA6A */
        r->d[7] = 1u;                                           /* 0x00AA6C */

countdown:
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                  /* 0x00AA6E */
    if ((uint16_t)r->d[7] == 0u) {                              /* 0x00AA70 */
        r->d[6] = set_word(r->d[6], r->d[6] - 1u);              /* 0x00AA72 */
        if ((int16_t)r->d[6] < 0) {                             /* 0x00AA74 */
            push_long(m, r, 0x00AAD2u);                         /* 0x00AACE */
            request = continue_request(m, r);
            if (request != 0)
                return request < 0 ? -1 : 0;
            push_long(m, r, 0x00AAD6u);                         /* 0x00AAD2 */
            if (Kk_00AB0C(m, r) < 0)
                return -1;
            r->pc = 0x00AB86u;                                 /* 0x00AAD6 */
            return 0;
        }
        r->d[7] = set_word(r->d[7], 60u);                       /* 0x00AA76 */
        push_long(m, r, 0x00AA7Eu);                             /* 0x00AA7A */
        if (Kk_00AB0C(m, r) < 0)
            return -1;
    }

    if (rd16(m, 0x1FFFFEu) == 2u && (int16_t)r->d[7] <= 30) {   /* 0x00AA7E..0x00AA8C */
        for (unsigned i = 8; i > 0; --i)                       /* 0x00AADA */
            push_long(m, r, r->d[i - 1u]);
        r->d[6] = set_word(r->d[6], 0x8700u);                   /* 0x00AADE..0x00AAE4 */
        if ((uint16_t)r->d[2] == 0x140u) {                      /* 0x00AAE8..0x00AAEC */
            /* 0x00AD40 (no capture reaches it yet, not counted). */
            return -1;                                         /* 0x00AAEE */
        }
        push_long(m, r, 0x00AAFAu);                             /* 0x00AAF6 */
        if (Kk_00ADC4(m, r) < 0)
            return -1;
        for (unsigned i = 0; i < 8; ++i, r->a[7] += 4u)          /* 0x00AAFA */
            r->d[i] = rd32(m, r->a[7]);
        push_word(m, r, 1u);                                    /* 0x00AAFE */
        push_long(m, r, 0x00AB06u);                             /* 0x00AB02 */
        r->pc = 0x000A86u;
        return 0;
    }

    r->d[0] = set_word(r->d[0], 0x1373u);                       /* 0x00AA8E */
    r->d[4] = set_word(r->d[4], 0xFFu);                         /* 0x00AA92 */
    r->d[5] = set_word(r->d[5], 0x340u);                        /* 0x00AA96 */
    push_long(m, r, 0x00AA9Eu);                                 /* 0x00AA9A */
    if (Kk_003E3C(m, r) < 0)
        return -1;
    push_long(m, r, r->d[2]);                                   /* 0x00AA9E */
    r->d[0] = set_word(r->d[0], 0x133Bu);                       /* 0x00AAA2 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[6]);              /* 0x00AAA6 */
    r->d[2] = set_word(r->d[2], r->d[2] - 0x50u);                /* 0x00AAA8 */
    r->d[4] = set_word(r->d[4], 0xFFu);                         /* 0x00AAAC */
    r->d[5] = set_word(r->d[5], 0x340u);                        /* 0x00AAB0 */
    push_long(m, r, 0x00AAB8u);                                 /* 0x00AAB4 */
    if (Kk_003E3C(m, r) < 0)
        return -1;
    r->d[2] = rd32(m, r->a[7]);                                 /* 0x00AAB8 */
    r->a[7] += 4u;
    push_long(m, r, 0x00AAC0u);                                 /* 0x00AABC */
    request = continue_request(m, r);
    if (request != 0)
        return request < 0 ? -1 : 0;
    push_word(m, r, 1u);                                        /* 0x00AAC0 */
    push_long(m, r, 0x00AAC8u);                                 /* 0x00AAC4 */
    r->pc = 0x000A86u;
    return 0;
}
