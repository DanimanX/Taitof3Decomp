/* ROM 0x0A7D68: attract-sequence text/overlay task; queues display block 0xC64A0 via 0x02EC78 and yields per frame via 0x0014F2. */
#include "gl_auto.h"

int Gl_0A7D68(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0xFFB4u);                   /* 0x0A7D68 move.w #$ffb4, d0 */
    r->d[1] = set_word(r->d[1], 0x0030u);                   /* 0x0A7D6C move.w #$30, d1 */
    r->d[2] = set_word(r->d[2], 0x01C8u);                   /* 0x0A7D70 move.w #$1c8, d2 */
    r->d[3] = set_word(r->d[3], 0x0120u);                   /* 0x0A7D74 move.w #$120, d3 */
    r->a[0] = 0x000C64A0u;                                  /* 0x0A7D78 lea.l $c64a0.l, a0 */
    r->d[6] = 3u;                                           /* 0x0A7D7E moveq #$3, d6 */
    r->d[7] = 2u;                                           /* 0x0A7D80 moveq #$2, d7 */
    r->d[5] = 3u;                                           /* 0x0A7D82 moveq #$3, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - (uint16_t)r->d[6])); /* 0x0A7D84 sub.w d6, d5 */

    push_long(m, r, 0x000A7D8Cu);                           /* 0x0A7D86 jsr $2ec78.l */
    if (Gl_02EC78(m, r) < 0)
        return -1;

    push_word(m, r, 1u);                                    /* 0x0A7D8C move.w #$1, -(a7) */
    push_long(m, r, 0x000A7D96u);                           /* 0x0A7D90 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A7D96u)                               /* yielded to scheduler */
        return 0;

    /* 0x0A7D96..0x0A7DA4 (no capture reaches it yet, not counted) */
    return -1;
}
