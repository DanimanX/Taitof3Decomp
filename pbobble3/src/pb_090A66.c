/* ROM 0x090A66: draw 20 RLE tilemap columns into VRAM 0x613000..0x61304C using palette 0x0024 via Pb_0053A0. */
#include "pb_auto.h"

int Pb_090A66(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint32_t src;
        uint32_t dst;
        uint32_t ret;
    } cols[20] = {
        { 0x00024AC4u, 0x00613000u, 0x00090A82u },  /* 0x090A66..0x090A82 */
        { 0x00024ACCu, 0x00613004u, 0x00090AA2u },  /* 0x090A86..0x090AA2 */
        { 0x00024AE6u, 0x00613008u, 0x00090AC2u },  /* 0x090AA6..0x090AC2 */
        { 0x00024B00u, 0x0061300Cu, 0x00090AE2u },  /* 0x090AC6..0x090AE2 */
        { 0x00024B2Cu, 0x00613010u, 0x00090B02u },  /* 0x090AE6..0x090B02 */
        { 0x00024B58u, 0x00613014u, 0x00090B22u },  /* 0x090B06..0x090B22 */
        { 0x00024B84u, 0x00613018u, 0x00090B42u },  /* 0x090B26..0x090B42 */
        { 0x00024BB0u, 0x0061301Cu, 0x00090B62u },  /* 0x090B46..0x090B62 */
        { 0x00024BD6u, 0x00613020u, 0x00090B82u },  /* 0x090B66..0x090B82 */
        { 0x00024C08u, 0x00613024u, 0x00090BA2u },  /* 0x090B86..0x090BA2 */
        { 0x00024C34u, 0x00613028u, 0x00090BC2u },  /* 0x090BA6..0x090BC2 */
        { 0x00024C5Au, 0x0061302Cu, 0x00090BE2u },  /* 0x090BC6..0x090BE2 */
        { 0x00024C80u, 0x00613030u, 0x00090C02u },  /* 0x090BE6..0x090C02 */
        { 0x00024CA6u, 0x00613034u, 0x00090C22u },  /* 0x090C06..0x090C22 */
        { 0x00024CC6u, 0x00613038u, 0x00090C42u },  /* 0x090C26..0x090C42 */
        { 0x00024CE6u, 0x0061303Cu, 0x00090C62u },  /* 0x090C46..0x090C62 */
        { 0x00024D06u, 0x00613040u, 0x00090C82u },  /* 0x090C66..0x090C82 */
        { 0x00024D26u, 0x00613044u, 0x00090CA2u },  /* 0x090C86..0x090CA2 */
        { 0x00024D4Cu, 0x00613048u, 0x00090CC2u },  /* 0x090CA6..0x090CC2 */
        { 0x00024D66u, 0x0061304Cu, 0x00090CE2u }   /* 0x090CC6..0x090CE2 */
    };

    for (unsigned i = 0; i < 20u; i++) {
        int rc;
        push_word(m, r, 0x0000u);                   /* clr.w -(a7) */
        push_word(m, r, 0x0000u);                   /* clr.w -(a7) */
        push_word(m, r, 0x0000u);                   /* clr.w -(a7) */
        push_word(m, r, 0x0024u);                   /* move.w #$24, -(a7) */
        push_long(m, r, cols[i].dst);               /* pea.l dst */
        push_long(m, r, cols[i].src);               /* move.l src, -(a7) */
        push_long(m, r, cols[i].ret);               /* jsr $53a0.l */
        rc = Pb_0053A0(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 16u;                             /* lea.l $10(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x090CE6 rts */
    return 0;
}
