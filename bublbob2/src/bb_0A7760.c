/* ROM 0x0A7760: pick which player the camera/target logic follows: bits 0/1
 * of A5+0x6A2F say whether player 1/2 is in play (state byte 2), A5+0x6A30 /
 * A5+0x6A34 get the matching player objects (0x404948 / 0x4049C8). When the
 * mask changes or the same mask has held for 600 frames (A5+0x6A42) the
 * toggle A5+0x6A40 flips and A5+0x6A38/0x6A3C take the two pointers in that
 * order. d0/a3 are saved and restored. */
#include "bb_auto.h"

int Bb_0A7760(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t f;

    /* 0x0A7760 movem.l d0/a3,-(a7): restored at the end */
    wr32(m, r->a[7] - 8u, r->d[0]);
    wr32(m, r->a[7] - 4u, r->a[3]);
    f = rd8(m, a5 + 0x6A2Fu);
    if (rd8(m, a5 - 0x3280u) != 2u) {          /* 0x0A7764 */
        f &= (uint8_t)~0x01u;                  /* 0x0A776C */
        wr32(m, a5 + 0x6A30u, 0x004049C8u);    /* 0x0A7772 */
    } else {
        f |= 0x01u;                            /* 0x0A777E */
        wr32(m, a5 + 0x6A30u, 0x00404948u);    /* 0x0A7784 */
    }
    if (rd8(m, a5 - 0x327Fu) != 2u) {          /* 0x0A778E */
        f &= (uint8_t)~0x02u;                  /* 0x0A7796 */
        wr32(m, a5 + 0x6A34u, 0x00404948u);    /* 0x0A779C */
    } else {
        f |= 0x02u;                            /* 0x0A77A8 */
        wr32(m, a5 + 0x6A34u, 0x004049C8u);    /* 0x0A77AE */
    }
    wr8(m, a5 + 0x6A2Fu, f);
    if (rd8(m, a5 + 0x6A41u) == f) {           /* 0x0A77B8-0x0A77C0 */
        wr16(m, a5 + 0x6A42u, (uint16_t)(rd16(m, a5 + 0x6A42u) + 1u)); /* 0x0A77C2 */
        if ((int16_t)rd16(m, a5 + 0x6A42u) < 0x258) /* 0x0A77C6 */
            goto keep;
    }
    wr8(m, a5 + 0x6A40u, (uint8_t)(rd8(m, a5 + 0x6A40u) ^ 1u)); /* 0x0A77CE bchg #0 */
    wr16(m, a5 + 0x6A42u, 0u);                 /* 0x0A77DA / 0x0A77F6 */
    if (rd8(m, a5 + 0x6A40u) != 0u) {          /* 0x0A77D4 */
        wr32(m, a5 + 0x6A38u, rd32(m, a5 + 0x6A30u)); /* 0x0A77DE */
        wr32(m, a5 + 0x6A3Cu, rd32(m, a5 + 0x6A34u));
    } else {
        wr32(m, a5 + 0x6A38u, rd32(m, a5 + 0x6A34u)); /* 0x0A77FA */
        wr32(m, a5 + 0x6A3Cu, rd32(m, a5 + 0x6A30u));
    }
keep:
    wr8(m, a5 + 0x6A41u, f);                   /* 0x0A7812 */
    r->a[7] += 4u;                             /* movem.l (a7)+,d0/a3 ; rts */
    return 0;
}
