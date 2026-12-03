/* ROM 0x0AD6D4: advance the five-frame overlay and draw its tile block. */
#include "bb_auto.h"

int Bb_0AD6D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t frame = (uint8_t)(rd8(m, a4 + 0x26u) + 1u); /* 0x0AD6D4 */
    wr8(m, a4 + 0x26u, frame);
    if ((int8_t)frame >= 5) {                           /* 0x0AD6D8-0x0AD6DE */
        frame = 0u;
        wr8(m, a4 + 0x26u, frame);                      /* 0x0AD6E0 */
    }
    r->d[0] = set_word(r->d[0], frame);                 /* 0x0AD6E4-0x0AD6E6 */
    push_long(m, r, rd32(m, 0x0AD706u + frame * 4u));    /* 0x0AD6EA */
    push_word(m, r, 0x78u);                             /* 0x0AD6F0 */
    push_long(m, r, 0x617000u);                         /* 0x0AD6F4 */
    push_long(m, r, 0x0AD700u);                         /* 0x0AD6FA */
    Bb_01B434_copy(m, r);
    r->a[7] += 10u;                                     /* 0x0AD700 */
    r->a[7] += 4u;                                      /* 0x0AD704 */
    return 0;
}
