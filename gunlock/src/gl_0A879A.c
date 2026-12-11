/* ROM 0x0A879A: second phase of attract-sequence explosion task (0x0A86F4); uploads palette via 0x0A9772, queues dual radial sprite bursts via 0x02EA64/0x02ECCE, and yields per frame via 0x0014F2. */
#include "gl_auto.h"

int Gl_0A879A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 6u, (uint16_t)(rd16(m, a2 + 6u) + 5u));   /* 0x0A879A addq.w #$5, $6(a2) */
    wr16(m, a2 + 8u, 0u);                                   /* 0x0A879E move.w #$0, $8(a2) */
    wr16(m, a2 + 0x0Au, 0x0030u);                           /* 0x0A87A4 move.w #$30, $a(a2) */

    push_long(m, r, 0x000A87B0u);                           /* 0x0A87AA jsr $a9772.l */
    if (Gl_0A9772(m, r) < 0)
        return -1;

    wr16(m, a2 + 0x0Cu, rd16(m, a2 + 0x0Au));               /* 0x0A87B0 move.w $a(a2), $c(a2) */
    r->d[5] = 0u;                                           /* 0x0A87B6 moveq #$0, d5 */

    for (;;) {
        r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x0Cu));   /* 0x0A87B8 move.w $c(a2), d0 */
        r->d[1] = set_word(r->d[1], 0x0010u);               /* 0x0A87BC move.w #$10, d1 */
        r->d[4] = set_word(r->d[4], rd16(m, a2 + 4u));      /* 0x0A87C0 move.w $4(a2), d4 */
        push_long(m, r, 0x000A87CAu);                       /* 0x0A87C4 jsr $2ea64.l */
        if (Gl_02EA64(m, r) < 0)
            return -1;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, a2 + 0u))); /* 0x0A87CA */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + rd16(m, a2 + 2u))); /* 0x0A87CC */
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 6u));      /* 0x0A87D0 */
        r->d[3] = set_word(r->d[3], 0x0126u);               /* 0x0A87D4 */
        r->a[0] = 0x000C6652u;                              /* 0x0A87D8 */
        push_long(m, r, 0x000A87E4u);                       /* 0x0A87DE jsr $2ecce.l */
        if (Gl_02ECCE(m, r) < 0)
            return -1;

        r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x0Cu));   /* 0x0A87E4 move.w $c(a2), d0 */
        r->d[1] = set_word(r->d[1], 0xFFFCu);               /* 0x0A87E8 move.w #$fffc, d1 */
        r->d[4] = set_word(r->d[4], rd16(m, a2 + 4u));      /* 0x0A87EC move.w $4(a2), d4 */
        push_long(m, r, 0x000A87F6u);                       /* 0x0A87F0 jsr $2ea64.l */
        if (Gl_02EA64(m, r) < 0)
            return -1;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, a2 + 0u))); /* 0x0A87F6 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + rd16(m, a2 + 2u))); /* 0x0A87F8 */
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 6u));      /* 0x0A87FC */
        r->d[3] = set_word(r->d[3], 0x0126u);               /* 0x0A8800 */
        r->a[0] = 0x000C6652u;                              /* 0x0A8804 */
        push_long(m, r, 0x000A8810u);                       /* 0x0A880A jsr $2ecce.l */
        if (Gl_02ECCE(m, r) < 0)
            return -1;

        r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + 1u)); /* 0x0A8810 addq.w #$1, d5 */
        wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) - 0x0010u)); /* 0x0A8812 */
        if ((uint16_t)r->d[5] > rd16(m, a2 + 8u))           /* 0x0A8818..0x0A881C cmp.w $8(a2), d5 ; bls */
            break;
    }

    push_word(m, r, 1u);                                    /* 0x0A881E move.w #$1, -(a7) */
    push_long(m, r, 0x000A8828u);                           /* 0x0A8822 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A8828u)                               /* yielded to scheduler */
        return 0;

    /* 0x0A8828..0x0A884C (no capture reaches it yet, not counted) */
    return -1;
}
