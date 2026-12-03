/* ROM 0x0AD6A4: animate the overlay, advance its position to 0xEC, and
 * transform the enemies when it reaches 0xEA. */
#include "bb_auto.h"

/* ROM 0x0AD6D4: advance the five-frame overlay and draw its tile block. */
static void draw_counter_frame(const f3mem_t *m, f3regs_t *r)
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
}

int Bb_0AD6A4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t position;
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t tick = rd8(m, a4 + 0x27u);

    wr8(m, a4 + 0x27u, (uint8_t)(tick - 1u));            /* 0x0AD6A4-0x0AD6A8 */
    if (tick == 0u) {
        wr8(m, a4 + 0x27u, 10u);                        /* 0x0AD6AA */
        push_long(m, r, 0x0AD6B4u);                         /* 0x0AD6B0 */
        draw_counter_frame(m, r);
    }

    position = rd16(m, a5 - 0x7D64u);                   /* 0x0AD6B4 */
    if (position == 0xEAu) {                            /* 0x0AD6BA */
        push_word(m, r, 0xB1u);                         /* 0x0AD6C4 */
        push_long(m, r, 0x0AD6CEu);                     /* 0x0AD6C8 */
        if (Bb_01B984(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                  /* 0x0AD6CE-0x0AD6D2 */
    }
    if ((int16_t)position <= 0xEA)                      /* 0x0AD6BC */
        wr16(m, a5 - 0x7D64u, (uint16_t)(rd16(m, a5 - 0x7D64u) + 2u)); /* 0x0AD6BE */
    r->a[7] += 4u;                                      /* 0x0AD6C2 */
    return 0;
}
