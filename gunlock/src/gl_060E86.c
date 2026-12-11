/* ROM 0x060E86: Update timers and availability on the eight child records. */
#include "gl_auto.h"

int Gl_060E86(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = r->a[4] + 0x160u;                          /* 0x060E86 lea */
    r->d[7] = 7u;                                       /* 0x060E8A moveq */
    r->d[6] = 0u;                                       /* 0x060E8C moveq */
    do {
        const uint32_t child = r->a[2];
        if (rd8(m, child + 0x10u) == 0u)                 /* 0x060E8E tst, 0x060E92 beq */
            goto next;
        uint16_t timer = rd16(m, child + 0x1Cu);
        if (timer == 0x3Fu) {                           /* 0x060E94 cmpi, 0x060E9A bne */
            r->d[0] = set_word(r->d[0], rd16(m, child + 8u)); /* 0x060E9C move.w */
            r->a[1] = child + 0x14u;                     /* 0x060EA0 lea */
            r->d[0] = (r->d[0] * 2u) & 6u;              /* 0x060EA4 add.w, 0x060EA6 andi.l */
            r->a[1] += r->d[0];                         /* 0x060EAC adda.l */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[1])); /* 0x060EAE move.w */
            if ((int16_t)r->d[0] >= 0) {               /* 0x060EB0 bmi */
                wr8(m, child + 0x10u, 0u);              /* 0x060EB2 sf */
                goto next;                              /* 0x060EB6 bra */
            }
            const uint8_t count = (uint8_t)(rd8(m, child + 0x11u) + 1u);
            wr8(m, child + 0x11u, count);               /* 0x060EB8 addq.b */
            if (count == 4u) {                         /* 0x060EBC cmpi, 0x060EC2 bne */
                wr8(m, child + 0x11u, 0u);              /* 0x060EC4 sf */
                goto next;                              /* 0x060EC8 bra */
            }
        }
        timer = (uint16_t)(timer - 1u);
        wr16(m, child + 0x1Cu, timer);                  /* 0x060ECA subq.w */
        if (((timer - 0x3Fu) & 0x8000u) != 0u)          /* 0x060ECE cmpi, 0x060ED4 bpl */
            wr16(m, child + 0x1Cu, 0x68u);              /* 0x060ED6 move.w */

    next:
        r->a[2] += 0x20u;                               /* 0x060EDC adda */
        r->d[7] = set_word(r->d[7], r->d[7] - 1u);        /* 0x060EE2 dbra */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    r->a[7] += 4u;                                      /* 0x060EE6 rts */
    return 0;
}
