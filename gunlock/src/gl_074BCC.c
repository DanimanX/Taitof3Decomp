/* ROM 0x074BCC: advance the two animation counters and queue the current overlays. */
#include "gl_auto.h"

int Gl_074BCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t anim = r->a[3], a5 = r->a[5];
    /* 0x074BCC tst.w; 0x074BD0 bmi; 0x074BD2–0x074BDC: test whether animation is enabled. */
    uint16_t cycle = rd16(m, anim + 2u);
    if ((int16_t)cycle < 0) {
        r->a[7] += 4u; /* 0x074C48 rts */
        return 0;
    }
    if (rd8(m, a5 - 0x34EFu) == 0u || rd8(m, a5 - 0x5CE4u) != 0u) {
        /* 0x074C42 move.w #$ffff; 0x074C48 rts */
        wr16(m, anim + 2u, 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }
    /* 0x074BDE–0x074BE4: decrement the optional overlay timer. */
    uint16_t timer = rd16(m, anim);
    if ((int16_t)timer >= 0) {
        --timer;
        wr16(m, anim, timer);
        if ((int16_t)timer >= 0) {
            /* 0x074BE6–0x074C06: map the timer into the overlay frame table. */
            r->d[3] = set_word(r->d[3], 0xE0u);
            unsigned index = timer;
            if (index > 0x17u)
                index = ((index - 0x17u) & 7u) + 0x10u;
            uint16_t frame = (uint16_t)(rd16(m, 0x074C4Au + 2u * index) - 1u);
            r->d[5] = set_word(r->d[5], frame);
            if ((int16_t)frame >= 0) {
                /* 0x074C08–0x074C18: queue the overlay and restore its input coordinates. */
                r->a[0] = 0x0C3AA4u;
                push_long(m, r, r->d[1]);
                push_long(m, r, r->d[0]);
                push_long(m, r, 0x074C18u);
                if (Gl_02D244(m, r) != 0)
                    return -1;
                r->d[0] = rd32(m, r->a[7]);
                r->d[1] = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
            }
        }
    }
    /* 0x074C1C–0x074C28: advance the three-frame base animation. */
    cycle = (uint16_t)(rd16(m, anim + 2u) + 1u);
    wr16(m, anim + 2u, cycle);
    if (cycle > 2u) {
        cycle = 0u;
        wr16(m, anim + 2u, cycle);
    }
    /* 0x074C2C–0x074C3C: tail-call the overlay renderer for the base frame. */
    r->d[3] = set_word(r->d[3], 0xE0u);
    r->d[5] = set_word(r->d[5], cycle + 2u);
    r->a[0] = 0x0C3AA4u;
    return Gl_02D244(m, r);
}
