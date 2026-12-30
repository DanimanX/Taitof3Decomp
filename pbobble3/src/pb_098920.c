/* ROM 0x098920: build 2-bit player confirmation flags at A5+0x30CF from active-player mask 0x41F85E and start-button bits. */
#include "pb_auto.h"

int Pb_098920(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t mask = rd8(m, 0x0041F85Eu);
    uint8_t d0b = 0u;

    push_long(m, r, r->d[0]);                       /* 0x098920 movem.l d0, -(a7) */

    if ((mask & 0x01u) != 0u && (rd8(m, a5 - 0x06ABu) & 0x10u) != 0u) /* 0x098926-0x098936 */
        d0b |= 0x01u;                               /* 0x098938 bset.b #0, d0 */
    if ((mask & 0x02u) != 0u && (rd8(m, a5 - 0x06A7u) & 0x10u) != 0u) /* 0x09893C-0x09894C */
        d0b |= 0x02u;                               /* 0x09894E (no capture reaches it yet, not counted) */

    wr8(m, a5 + 0x30CFu, d0b);                      /* 0x098952 move.b d0, $30cf(a5) */

    r->d[0] = rd32(m, r->a[7]);                     /* 0x098956 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x09895A rts */
    return 0;
}
