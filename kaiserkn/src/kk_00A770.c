/* ROM 0x00A770: region 1 only: hidden notice under the attract overlay. Both start inputs (0x1000 without 0x0010)
 * held for 3 calls turn it on ($30C2(A5)); then draw 0x13F1 / 0x13F2 alternately, 120 calls each. D5 = counter. */
#include "kk_auto.h"

int Kk_00A770(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t saved;

    switch (r->pc) {
    case 0x00A77Au: goto L_A77A;
    default: break;
    }

    if (rd16(m, 0x1FFFFEu) != 1u)                               /* 0x00A770..0x00A778 */
        goto done;
L_A77A:
    if (rd8(m, a5 + 0x30C3u) == 0u)                             /* 0x00A77A..0x00A77E */
        goto done;
    if (rd8(m, a5 + 0x30C2u) != 0u) {                           /* 0x00A782..0x00A786 */
        r->d[5] = set_word(r->d[5], r->d[5] + 1u);              /* 0x00A788 */
        if ((int16_t)r->d[5] > 0xF0)                            /* 0x00A78A..0x00A78E */
            r->d[5] = 0u;                                       /* 0x00A790 */
        r->d[0] = 0u;                                           /* 0x00A792 */
        if ((int16_t)r->d[5] > 0x78)                            /* 0x00A794..0x00A798 */
            r->d[0] = 1u;                                       /* 0x00A79A */
        r->d[0] += 0x13F1u;                                     /* 0x00A79C */
        r->d[2] = set_word(r->d[2], 0x100u);                    /* 0x00A7A0 */
        r->d[3] = set_word(r->d[3], 0x20u);                     /* 0x00A7A4 */
        r->d[4] = 0x7Fu;                                        /* 0x00A7A8..0x00A7AA */
        saved = r->d[5];
        push_long(m, r, saved);                                 /* 0x00A7AE */
        r->d[5] = set_word(r->d[5], 0x308u);                    /* 0x00A7B2 */
        push_long(m, r, 0x00A7BAu);                             /* 0x00A7B6 */
        if (Kk_003E3C(m, r) < 0)
            return -1;
        r->d[5] = rd32(m, r->a[7]);                             /* 0x00A7BA..0x00A7BE */
        r->a[7] += 4u;
        goto done;
    }
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x138Au) & 0x1010u); /* 0x00A7C0..0x00A7C4 */
    if ((uint16_t)r->d[0] == 0x1000u) {                         /* 0x00A7C8..0x00A7CC */
        r->d[5] = set_word(r->d[5], r->d[5] + 1u);              /* 0x00A7CE */
        if ((int16_t)r->d[5] >= 3) {                            /* 0x00A7D0..0x00A7D4 */
            wr8(m, a5 + 0x30C2u, 0xFFu);                        /* 0x00A7D6 */
            r->d[0] = 0x1080001Fu;                              /* 0x00A7DA */
            r->a[0] = 0x00A7ECu;                                /* 0x00A7E0: its palette */
            push_long(m, r, 0x00A7E8u);                         /* 0x00A7E4 */
            if (Kk_0027FA(m, r) < 0)
                return -1;
            r->d[5] = 0u;                                       /* 0x00A7E8 */
        }
    }
done:
    r->pc = rd32(m, r->a[7]);                                   /* 0x00A7EA */
    r->a[7] += 4u;
    return 0;
}
