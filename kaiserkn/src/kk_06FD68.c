/* ROM 0x06FD68: compare two directions (0-7): D0.b = -D0.b - X - D1.b ; return 0 if equal, 0xFFFF if the low 3 bits are < 4, else 1 */
#include "kk_auto.h"

int Kk_06FD68(const f3mem_t *m, f3regs_t *r)
{
    uint8_t v = (uint8_t)(0u - (uint8_t)r->d[0] - ((r->sr >> 4) & 1u)); /* 0x06FD68 negx.b d0 */

    (void)m;
    v = (uint8_t)(v - (uint8_t)r->d[1]);                           /* 0x06FD6A sub.b d1, d0 */
    r->a[7] += 4u;
    if (v == 0u) {                                                 /* 0x06FD6C bne.b $6fd72 */
        r->d[0] = 0u;                                              /* 0x06FD6E moveq #$0, d0 */
        return 0;                                                  /* 0x06FD70 rts */
    }
    if ((v & 7u) < 4u) {                                           /* 0x06FD72 andi.b #$7, d0 ; 0x06FD76 cmpi.b #$4, d0 ; 0x06FD7A bcc.b $6fd82 */
        r->d[0] = set_word(r->d[0], 0xFFFFu);                      /* 0x06FD7C move.w #$ffff, d0 */
        return 0;                                                  /* 0x06FD80 rts */
    }
    r->d[0] = 1u;                                                  /* 0x06FD82 moveq #$1, d0 */
    return 0;                                                      /* 0x06FD84 rts */
}
