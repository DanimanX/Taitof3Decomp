/* partial 0x05F07C: check P1/P2 input bits and state flags at 0x41F826..0x41F830, clearing bit 1 on 0x41F82F/0x41F830 when both are set. */
#include "pb_auto.h"

int Pb_05F07C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;

    r->a[7] = save_sp;                              /* 0x05F07C movem.l a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);

    if ((rd8(m, 0x00407954u) & 0x40u) != 0u &&      /* 0x05F080..0x05F092 */
        (rd8(m, 0x00407958u) & 0x40u) != 0u) {
        /* 0x05F094 (no capture reaches it yet, not counted) */
        if (rd8(m, 0x0041F84Eu) == 1u) {
            wr8(m, 0x0041F829u, (uint8_t)(rd8(m, 0x0041F829u) | 0x40u));
            wr8(m, 0x0041F827u, (uint8_t)(rd8(m, 0x0041F827u) | 0x01u));
        } else {
            wr8(m, 0x0041F82Au, (uint8_t)(rd8(m, 0x0041F82Au) | 0x40u));
            wr8(m, 0x0041F826u, (uint8_t)(rd8(m, 0x0041F826u) | 0x01u));
        }
        return -1;                                  /* 0x05F174 bsr.w $5f20a (undecompiled/data) */
    }

    if (rd16(m, 0x0041F76Cu) == 3u &&               /* 0x05F0C6..0x05F0E2 */
        (rd8(m, 0x00407954u) & 0x20u) != 0u &&
        (rd8(m, 0x00407958u) & 0x20u) != 0u) {
        /* 0x05F0E4 (no capture reaches it yet, not counted) */
        return -1;                                  /* 0x05F0E4 jsr $12df52.l (undecompiled/data) */
    }

    if ((rd8(m, 0x0041F830u) & 0x02u) != 0u &&      /* 0x05F108..0x05F11A */
        (rd8(m, 0x0041F82Fu) & 0x02u) != 0u) {
        wr8(m, 0x0041F82Fu, (uint8_t)(rd8(m, 0x0041F82Fu) & ~0x02u)); /* 0x05F11C bclr #$1, $41f82f.l */
        wr8(m, 0x0041F830u, (uint8_t)(rd8(m, 0x0041F830u) & ~0x02u)); /* 0x05F124 bclr #$1, $41f830.l */
    }

    if ((rd8(m, 0x0041F82Au) & 0x40u) != 0u) {      /* 0x05F12C..0x05F13E */
        /* 0x05F136 (no capture reaches it yet, not counted) */
        wr8(m, 0x0041F826u, (uint8_t)(rd8(m, 0x0041F826u) | 0x01u));
        return -1;                                  /* 0x05F174 bsr.w $5f20a (undecompiled/data) */
    }
    if ((rd8(m, 0x0041F829u) & 0x40u) != 0u) {      /* 0x05F140..0x05F152 */
        /* 0x05F14A (no capture reaches it yet, not counted) */
        wr8(m, 0x0041F827u, (uint8_t)(rd8(m, 0x0041F827u) | 0x01u));
        return -1;                                  /* 0x05F174 bsr.w $5f20a (undecompiled/data) */
    }
    if ((rd8(m, 0x0041F826u) & 0x01u) != 0u) {      /* 0x05F154..0x05F174 */
        /* 0x05F16C (no capture reaches it yet, not counted) */
        wr8(m, 0x0041F827u, (uint8_t)(rd8(m, 0x0041F827u) & ~0x01u));
        return -1;                                  /* 0x05F174 bsr.w $5f20a (undecompiled/data) */
    }
    if ((rd8(m, 0x0041F827u) & 0x01u) != 0u) {      /* 0x05F15E..0x05F166 */
        /* 0x05F174 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[0] = rd32(m, save_sp + 0u);                /* 0x05F1F8 movem.l (a7)+, a0-a1 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;                              /* 0x05F1FC rts */
    return 0;
}
