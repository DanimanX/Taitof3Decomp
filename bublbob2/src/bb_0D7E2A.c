/* ROM 0x0D7E2A: advance the attack timer when the target is in front and in range. */
#include "bb_auto.h"

int Bb_0D7E2A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t actor = r->a[6];
    if (rd8(m, actor + 0x6Du) == 3u)                             /* 0x0D7E2A */
        goto done;

    r->a[0] = rd32(m, actor + 0x7Cu);                            /* 0x0D7E32 */
    uint16_t dx = (uint16_t)(rd16(m, r->a[0] + 6u) -
                              rd16(m, actor + 6u));               /* 0x0D7E36-0x0D7E3A */
    r->d[0] = set_word(r->d[0], dx);
    if (rd8(m, actor + 0x66u) == 0u) {                           /* 0x0D7E3E-0x0D7E48 */
        if (dx & 0x8000u)
            goto done;
    } else {
        if (!(dx & 0x8000u))                                     /* 0x0D7E4A-0x0D7E4C */
            goto done;
        dx = (uint16_t)(0u - dx);                                /* 0x0D7E4E */
        r->d[0] = set_word(r->d[0], dx);
    }
    uint16_t dy = (uint16_t)(rd16(m, r->a[0] + 0xAu) -
                              rd16(m, actor + 0xAu));             /* 0x0D7E50-0x0D7E54 */
    r->d[1] = set_word(r->d[1], dy);
    if (dy == 0u ? (int16_t)dx <= 0x50 : (int16_t)dy < 0 || dy > 0x28u) /* 0x0D7E58-0x0D7E68 */
        goto done;

    uint16_t cooldown = (uint16_t)(rd16(m, actor + 0x72u) - 4u);  /* 0x0D7E6A */
    wr16(m, actor + 0x72u, cooldown);
    if (cooldown & 0x8000u) {                                     /* 0x0D7E6E */
        wr16(m, actor + 0x72u, rd16(m, actor + 0x78u));            /* 0x0D7E70 */
        wr8(m, actor + 0x6Du, 3u);                               /* 0x0D7E76 */
        wr8(m, actor + 0x6Eu, 0u);                               /* 0x0D7E7C */
        wr8(m, actor + 0x64u, 0u);                               /* 0x0D7E80 */
    }
done:
    r->a[7] += 4u;                                               /* 0x0D7E84 */
    return 0;
}
