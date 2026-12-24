/* ROM 0x007C2E: enqueue two sound-stop commands via 0x096ED4 based on D0.w == 6. */
#include "kk_auto.h"

int Kk_007C2E(const f3mem_t *m, f3regs_t *r)
{
    if ((uint16_t)r->d[0] == 6u) {                                 /* 0x007C2E..0x007C32 */
        push_word(m, r, 0x0001u);                                  /* 0x007C34 move.w #$1,-(a7) */
        push_long(m, r, 0x00007C3Eu);                              /* 0x007C38 jsr $96ed4.l */
        if (Kk_096ED4(m, r) < 0) return -1;
        r->a[7] += 2u;                                             /* 0x007C3E addq.l #$2,a7 */

        push_word(m, r, 0x008Du);                                  /* 0x007C40 move.w #$8d,-(a7) */
        push_long(m, r, 0x00007C4Au);                              /* 0x007C44 jsr $96ed4.l */
        if (Kk_096ED4(m, r) < 0) return -1;
        r->a[7] += 2u;                                             /* 0x007C4A addq.l #$2,a7 */
    } else {
        push_word(m, r, 0x00F1u);                                  /* 0x007C4E move.w #$f1,-(a7) */
        push_long(m, r, 0x00007C58u);                              /* 0x007C52 jsr $96ed4.l */
        if (Kk_096ED4(m, r) < 0) return -1;
        r->a[7] += 2u;                                             /* 0x007C58 addq.l #$2,a7 */

        push_word(m, r, 0x017Du);                                  /* 0x007C5A move.w #$17d,-(a7) */
        push_long(m, r, 0x00007C64u);                              /* 0x007C5E jsr $96ed4.l */
        if (Kk_096ED4(m, r) < 0) return -1;
        r->a[7] += 2u;                                             /* 0x007C64 addq.l #$2,a7 */
    }
    r->a[7] += 4u;                                                 /* 0x007C4C / 0x007C66 rts */
    return 0;
}
