/* ROM 0x0CF0CE: start boss sub-part attack script 0x0CDE78, aim angle toward *(A0+0x7C) into A5+0x6F08, and play sound 0x4E. */
#include "bb_auto.h"

int Bb_0CF0CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a0 = r->a[0], a1;
    uint16_t d0;

    if (rd32(m, a6 + 0x66u) != 0x000CDE78u) {  /* 0x0CF0CE-0x0CF0D6 */
        wr32(m, a6 + 0x26u, 0x000CDE78u);      /* 0x0CF0D8 */
        wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u)); /* 0x0CF0E0 */
        wr16(m, a6 + 0x2Eu, 0u);               /* 0x0CF0E6 */
        wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u)); /* 0x0CF0EA */
    }

    a1 = rd32(m, a0 + 0x7Cu);                  /* 0x0CF0F0 */
    r->a[1] = a1;
    push_long(m, r, rd32(m, a1 + 6u));         /* 0x0CF0F4 */
    push_long(m, r, rd32(m, a1 + 0x0Au));      /* 0x0CF0F8 */
    push_long(m, r, rd32(m, a6 + 6u));         /* 0x0CF0FC */
    push_long(m, r, rd32(m, a6 + 0x0Au));      /* 0x0CF100 */
    push_word(m, r, 0u);                       /* 0x0CF104 */
    push_long(m, r, 0u);                       /* 0x0CF108 */
    push_long(m, r, 0x000CF114u);              /* 0x0CF10E jsr 0x0BDC16 */
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    d0 = rd16(m, r->a[7] + 4u);                /* 0x0CF114 */
    r->d[1] = rd32(m, r->a[7]);                /* 0x0CF118 */
    r->a[7] += 0x16u;                          /* 0x0CF11A */
    d0 >>= 8;                                  /* 0x0CF11E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr8(m, a5 + 0x6F08u, (uint8_t)d0);         /* 0x0CF120 */

    /* 0x0CF124-0x0CF144: 0x004E != 0x008B, so sound only plays on the bypass branch. */
    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) {
        wr16(m, a5 - 0x32B4u, 0x004Eu);        /* 0x0CF146 */
        push_word(m, r, 0x004Eu);              /* 0x0CF14C */
        push_long(m, r, 0x000CF156u);          /* 0x0CF150 jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0CF156 */
    }
    r->a[7] += 4u;                             /* 0x0CF158 rts */
    return 0;
}
