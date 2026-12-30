/* ROM 0x0A6E88: select and play music/BGM track from stage/player table based on game mode and round. */
#include "pb_auto.h"

int Pb_0A6E88(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint16_t mode;
    uint32_t a1;

    d0w = (uint16_t)(rd16(m, 0x0041F782u) & 0x0003u); /* 0x0A6E88..0x0A6E8E */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, 0x0041F814u, d0w);                      /* 0x0A6E92 */

    a1 = rd32(m, 0x000A6FBCu + (uint32_t)d0w * 4u); /* 0x0A6E98..0x0A6E9E */
    mode = rd16(m, 0x0041F76Cu);                    /* 0x0A6EA2 */
    if (mode == 1u) {
        if (rd16(m, 0x0041F776u) == 0x001Du) {      /* 0x0A6EAC..0x0A6EB4 (no capture reaches it yet, not counted) */
            a1 = 0x000A6FE8u;                       /* 0x0A6ECC */
        }
    } else if (mode == 3u) {                        /* 0x0A6EB8..0x0A6EC0 (no capture reaches it yet, not counted) */
        if (rd16(m, 0x0041F776u) >= 8u) {           /* 0x0A6EC2..0x0A6ECA */
            a1 = 0x000A6FE8u;                       /* 0x0A6ECC */
        }
    }
    r->a[1] = a1;

    d0w = rd16(m, a1);                              /* 0x0A6ED2 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, 0x0041F7F2u, d0w);                      /* 0x0A6ED4 */
    wr16(m, 0x0041F7F4u, d0w);                      /* 0x0A6EDA */

    push_word(m, r, d0w);                           /* 0x0A6EE0 */
    push_long(m, r, 0x000A6EE8u);                   /* 0x0A6EE2 jsr $3c72.l */
    if (Pb_003C72(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                  /* 0x0A6EE8 lea $2(a7),a7 */
    r->a[7] += 4u;                                  /* 0x0A6EEC rts */
    return 0;
}
