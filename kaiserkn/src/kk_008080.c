/* ROM 0x008080: thunk (jmp $9264) into the service-menu task; segment up to its first frame wait. */
#include "kk_auto.h"

/* ROM 0x009264: mask the text layer (0x61C380, 0x640 words) with 0x83FF, then wait one frame. */
static int sKk_009264(const f3mem_t *m, f3regs_t *r)
{
    uint32_t p = 0x0061C380u;
    int i;

    push_long(m, r, r->a[0]);                                   /* 0x009264 move.l a0,-(a7) */
    r->d[1] = set_word(r->d[1], 0x83FFu);                       /* 0x009270 */
    for (i = 0; i < 0x640; i++, p += 2u) {                      /* 0x009266..0x009276 */
        wr16(m, p, (uint16_t)(rd16(m, p) & 0x83FFu));
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                  /* 0x00927A movea.l (a7)+,a0 */
    push_word(m, r, 1u);                                        /* 0x00927C */
    push_long(m, r, 0x00009284u);                               /* 0x009280 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_008080(const f3mem_t *m, f3regs_t *r)
{
    return sKk_009264(m, r);                                    /* 0x008080 jmp $9264(pc) */
}
