/* ROM 0x0A57A4: Queue a palette copy for mode 0x40 or a palette fade for other modes. */
#include "gl_auto.h"

int Gl_0A57A4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[2]);                       /* 0x0A57A4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] << 6)); /* 0x0A57A8 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 4u)); /* 0x0A57AA */
    if ((uint8_t)r->d[0] == 0x40u) {                /* 0x0A57AC..0x0A57B0 */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x0A57C8 */
        r->d[1] = 0xEu;                            /* 0x0A57CA */
        r->a[0] = 0x0A4E52u;                       /* 0x0A57CC */
        push_long(m, r, 0x0A57D8u);                 /* 0x0A57D2 */
        if (Gl_002C50(m, r) != 0)
            return -1;
    } else {
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x0A57B2 */
        r->d[1] = 0xEu;                            /* 0x0A57B4 */
        r->d[2] = set_word(r->d[2], 4u);            /* 0x0A57B6 */
        r->a[0] = 0x0A4D44u;                       /* 0x0A57BA */
        push_long(m, r, 0x0A57C6u);                 /* 0x0A57C0 */
        if (Gl_002CCA(m, r) != 0)
            return -1;
        /* 0x0A57C6: join the copy path. */
    }
    r->d[2] = rd32(m, r->a[7]);                     /* 0x0A57D8 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x0A57DC */
    return 0;
}
