/* ROM 0x09DF98: queue 42 border/background sprites across three row strips via Pb_08A5E2. */
#include "pb_auto.h"

static inline void set_w(uint32_t *reg, uint16_t v)
{
    *reg = (*reg & 0xFFFF0000u) | v;
}

static int queue_sprite(const f3mem_t *m, f3regs_t *r,
                        uint16_t w6, uint16_t w5, uint16_t w4, uint16_t w3,
                        uint16_t w2, uint16_t w1, uint32_t l0, uint32_t ret)
{
    int rc;

    push_word(m, r, w6);
    push_word(m, r, w5);
    push_word(m, r, w4);
    push_word(m, r, w3);
    push_word(m, r, w2);
    push_word(m, r, w1);
    push_long(m, r, l0);
    push_long(m, r, ret);
    rc = Pb_08A5E2(m, r);
    r->a[7] += 16u;
    return rc;
}

int Pb_09DF98(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7;

    set_w(&r->d[0], 0x0030u);                       /* 0x09DF98 move.w #$30, d0 */
    set_w(&r->d[7], 0x000Cu);                       /* 0x09DF9C move.w #$c, d7 */
    d7 = (uint16_t)r->d[7];
    do {
        if (queue_sprite(m, r, 0x0001u, 0x01D0u, 0x0000u, 0x0000u, 0x0008u,
                         (uint16_t)r->d[0], 0x00017DAEu, 0x0009DFC2u) < 0) /* 0x09DFA0..0x09DFC2 */
            return -1;
        set_w(&r->d[0], (uint16_t)(r->d[0] + 0x0014u)); /* 0x09DFC6 addi.w #$14, d0 */
    } while (d7-- != 0u);                           /* 0x09DFCA dbra d7, $9dfa0 */
    set_w(&r->d[7], d7);

    r->a[0] = 0x0009E066u;                          /* 0x09DFCE lea.l $9e066.l, a0 */
    set_w(&r->d[0], 0x0014u);                       /* 0x09DFD4 move.w #$14, d0 */
    set_w(&r->d[7], 0x000Cu);                       /* 0x09DFD8 move.w #$c, d7 */
    d7 = (uint16_t)r->d[7];
    do {
        uint32_t ptr = rd32(m, r->a[0]);
        r->a[0] += 4u;
        if (queue_sprite(m, r, 0x0001u, 0x01D0u, 0x0000u, 0x0000u, 0x00C0u,
                         (uint16_t)r->d[0], ptr, 0x0009DFFAu) < 0) /* 0x09DFDC..0x09DFFA */
            return -1;
        set_w(&r->d[0], (uint16_t)(r->d[0] + 0x0014u)); /* 0x09DFFE addi.w #$14, d0 */
    } while (d7-- != 0u);                           /* 0x09E002 dbra d7, $9dfdc */
    set_w(&r->d[7], d7);

    r->a[0] = 0x0009E09Eu;                          /* 0x09E006 lea.l $9e09e.l, a0 */
    set_w(&r->d[0], 0xFFF0u);                       /* 0x09E00C move.w #$fff0, d0 */
    set_w(&r->d[7], 0x0007u);                       /* 0x09E010 move.w #$7, d7 */
    d7 = (uint16_t)r->d[7];
    do {
        uint32_t ptr = rd32(m, r->a[0]);
        r->a[0] += 4u;
        if (queue_sprite(m, r, 0x0001u, 0x01D0u, 0x0000u, 0x0000u, 0x0060u,
                         (uint16_t)r->d[0], ptr, 0x0009E032u) < 0) /* 0x09E014..0x09E032 */
            return -1;
        if (queue_sprite(m, r, 0x0000u, 0x01D0u, 0x0000u, 0x0000u, 0x0068u,
                         (uint16_t)r->d[0], 0x00017CD6u, 0x0009E058u) < 0) /* 0x09E036..0x09E058 */
            return -1;
        set_w(&r->d[0], (uint16_t)(r->d[0] + 0x0014u)); /* 0x09E05C addi.w #$14, d0 */
    } while (d7-- != 0u);                           /* 0x09E060 dbra d7, $9e014 */
    set_w(&r->d[7], d7);

    r->a[7] += 4u;                                  /* 0x09E064 rts */
    return 0;
}
