/* ROM 0x0462F6: manage secret-code watcher activation on A5-0x3267 -> A5-0x3266
 * edge: on rising edge populate slots from 0x0464A0 via 0x04622A, then while
 * active run 0x046282. */
#include "bb_auto.h"

/* ROM 0x04622A: populate the 16-slot watcher table at A5+0x2203 from (A0) */
static void h_04622A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a4 = r->a[4];
    uint32_t a0 = sv_a0, a4 = a5 + 0x2203u;
    int i;

    r->a[7] = sp - 16u;                        /* 0x04622A */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    wr32(m, r->a[7] + 8u, sv_a1);
    wr32(m, r->a[7] + 12u, sv_a4);
    for (i = 0x0F; i >= 0; i--) {
        uint32_t a1 = rd32(m, a0);
        a0 += 4u;
        if (a1 == 0u) {
            for (; i >= 0; i--) {
                wr8(m, a4, 0u);
                a4 += 8u;
            }
            break;
        }
        wr8(m, a4, 0xFFu);
        wr32(m, a4 + 4u, a1);
        wr16(m, a4 + 2u, 0u);
        a4 += 8u;
    }
    r->d[0] = sv_d0;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[4] = sv_a4;
    r->a[7] = sp + 4u;
}

/* ROM 0x046282: check active secret-code slots */
static int h_046282(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv[8] = { r->d[0], r->d[1], r->d[2], r->d[3], r->d[4], r->d[7], r->a[3], r->a[4] };
    uint32_t a4 = a5 + 0x2203u;
    int i;

    r->a[7] = sp - 32u;
    for (i = 0; i < 8; i++)
        wr32(m, r->a[7] + 4u * (uint32_t)i, sv[i]);

    for (i = 0; i < 16; i++) {
        if (rd8(m, a4) != 0u) {
            uint32_t a3 = rd32(m, a4 + 4u);
            uint16_t d0 = rd16(m, a4 + 2u);
            uint16_t d1 = rd16(m, a3 + 4u + (uint32_t)(int32_t)(int16_t)d0 * 2u);

            if (d1 == 0xFFFFu) {
                return -1;                     /* indirect handler not reached in 0462F6 */
            }
            {
                uint8_t b = (uint8_t)(rd8(m, a5 - 0x791Cu) & 0xBFu);
                if (b != 0u) {
                    int bit = 7;
                    while ((b & (1u << bit)) == 0u)
                        bit--;
                    if ((b & ~(1u << bit)) == 0u) {
                        uint16_t d3 = (uint16_t)bit;
                        if (d3 == d1) {
                            wr16(m, a4 + 2u, (uint16_t)(d0 + 1u));
                        } else if (d0 == 0u || rd16(m, a3 + 2u + (uint32_t)(int32_t)(int16_t)d0 * 2u) == d3) {
                        } else {
                            wr8(m, a4, 0u);
                        }
                    }
                }
            }
        }
        a4 += 8u;
    }

    r->d[0] = sv[0];
    r->d[1] = sv[1];
    r->d[2] = sv[2];
    r->d[3] = sv[3];
    r->d[4] = sv[4];
    r->d[7] = sv[5];
    r->a[3] = sv[6];
    r->a[4] = sv[7];
    r->a[7] = sp + 4u;
    return 0;
}

int Bb_0462F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t prev = rd8(m, a5 - 0x3266u);       /* 0x0462F6 move.b -$3266(a5),d0 */
    uint8_t cur = rd8(m, a5 - 0x3267u);        /* 0x0462FA move.b -$3267(a5),-$3266(a5) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | prev;
    wr8(m, a5 - 0x3266u, cur);
    if (cur == 0u) {                           /* 0x046300 beq $4630e */
        r->a[7] += 4u;                         /* 0x04630E rts */
        return 0;
    }
    if (prev == 0u) {                          /* 0x046302 tst.b d0 ; bne $4632a */
        r->a[0] = 0x000464A0u;                 /* 0x046306 movea.l #$464a0,a0 */
        push_long(m, r, 0x0004632Au);          /* 0x046326 bsr.w $4622a */
        h_04622A(m, r);
    }
    push_long(m, r, 0x0004632Eu);              /* 0x04632A bsr.w $46282 */
    if (h_046282(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x04632E rts */
    return 0;
}
