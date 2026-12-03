/* ROM 0x0CD2C0: boss phase-3 init step: set +0x71 = 1 if target player X
 * (*(A6+0x7C)+6) < boss X (+6), spawn effect 0x0103 at (0xA0, 0) via 0x0AFC24,
 * play sound 0x79 via 0x0F42E6, and advance +0x70. */
#include "bb_auto.h"

int Bb_0CD2C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t a0 = rd32(m, a6 + 0x7Cu);                 /* 0x0CD2C4 */
    uint16_t d0 = rd16(m, a0 + 6u);                    /* 0x0CD2C8 */

    wr8(m, a6 + 0x71u, 0u);                            /* 0x0CD2C0 */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0);
    if (d0 < rd16(m, a6 + 6u))                         /* 0x0CD2CC-0x0CD2D0 bcc */
        wr8(m, a6 + 0x71u, 1u);                        /* 0x0CD2D2 */

    push_word(m, r, 0x0103u);                          /* 0x0CD2D8 */
    push_word(m, r, 0x00A0u);                          /* 0x0CD2DC */
    push_word(m, r, 0u);                               /* 0x0CD2E0 */
    push_long(m, r, 0x000CD2EAu);                      /* 0x0CD2E4 jsr 0x0AFC24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                     /* 0x0CD2EA */

    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {                  /* 0x0CD2EE-0x0CD30E */
        wr16(m, a5 - 0x32B4u, 0x0079u);                /* 0x0CD310 */
        push_word(m, r, 0x0079u);                      /* 0x0CD316 */
        push_long(m, r, 0x000CD320u);                  /* 0x0CD31A jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                 /* 0x0CD320 */
    }
    wr8(m, a6 + 0x70u, (uint8_t)(rd8(m, a6 + 0x70u) + 1u)); /* 0x0CD322 */
    r->a[7] += 4u;                                     /* 0x0CD326 rts */
    return 0;
}
