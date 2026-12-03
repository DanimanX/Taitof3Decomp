/* ROM 0x0AD726: animate the departing overlay and clear it when the
 * position counter underflows. */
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

/* ROM 0x01B416: clear the 0x2000-byte text plane at 0x616000. */
static void clear_text_plane(const f3mem_t *m, f3regs_t *r)
{
    for (uint32_t addr = 0x616000u; addr < 0x618000u; addr += 4u) /* 0x01B41A-0x01B42A */
        wr32(m, addr, 0u);
    r->a[7] += 4u;                                      /* 0x01B416, 0x01B42E saved D0/A0; 0x01B432 RTS */
}

int Bb_0AD726(const f3mem_t *m, f3regs_t *r)
{
    uint16_t position;
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t tick = rd8(m, a4 + 0x27u);

    wr8(m, a4 + 0x27u, (uint8_t)(tick - 1u));            /* 0x0AD726-0x0AD72A */
    if (tick == 0u) {
        wr8(m, a4 + 0x27u, 10u);                        /* 0x0AD72C */
        push_long(m, r, 0x0AD734u);                         /* 0x0AD732 */
        draw_counter_frame(m, r);
    }

    position = rd16(m, a5 - 0x7D64u);                   /* 0x0AD734 */
    wr16(m, a5 - 0x7D64u, (uint16_t)(position - 2u));
    if (position < 2u) {                               /* 0x0AD738 */
        push_long(m, r, 0x0AD740u);                     /* 0x0AD73A */
        clear_text_plane(m, r);
        wr32(m, a5 - 0x7D78u, 0u);                     /* 0x0AD740 */
        wr32(m, a5 - 0x7D64u, 0u);                     /* 0x0AD744 */
        wr32(m, a4, 0u);                                /* 0x0AD748 */
        push_word(m, r, 0x72u);                         /* 0x0AD74A */
        push_long(m, r, 0x0AD754u);                     /* 0x0AD74E */
        if (Bb_0F44B6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                  /* 0x0AD754 */
    }
    r->a[7] += 4u;                                      /* 0x0AD756 */
    return 0;
}
