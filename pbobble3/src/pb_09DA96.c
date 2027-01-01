/* ROM 0x09DA96: queue border frame sprites via Pb_08A5E2 (plus task init tail at 0x09DC3A). */
#include "pb_auto.h"

/* Queue a single sprite entry via Pb_08A5E2 and pop the 16-byte stack frame. */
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

int Pb_09DA96(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0009DC3Au) {
        goto L_09DC3A;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0058u;    /* 0x09DA96 move.w #$58, d0 */
    r->d[7] = 8u;                                   /* 0x09DA9A moveq #$8, d7 */
    do {
        if (queue_sprite(m, r, 5u, 0x01A3u, 2u, 0u, 0x0038u, (uint16_t)r->d[0], 0x0001FE6Cu, 0x0009DABE) < 0) /* 0x09DA9C..0x09DABE */
            return -1;
        if (queue_sprite(m, r, 5u, 0x01A3u, 0u, 0u, 0x0098u, (uint16_t)r->d[0], 0x0001FE6Cu, 0x0009DAE4) < 0) /* 0x09DAC2..0x09DAE4 */
            return -1;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x0010u); /* 0x09DAE8 addi.w #$10, d0 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x09DAEC dbra d7, $9da9c */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0040u;    /* 0x09DAF0 move.w #$40, d0 */
    r->d[7] = 4u;                                   /* 0x09DAF4 moveq #$4, d7 */
    do {
        if (queue_sprite(m, r, 5u, 0x01A3u, 0u, 0u, (uint16_t)r->d[0], 0x0048u, 0x0001FE72u, 0x0009DB18) < 0) /* 0x09DAF6..0x09DB18 */
            return -1;
        if (queue_sprite(m, r, 5u, 0x01A3u, 1u, 0u, (uint16_t)r->d[0], 0x00E8u, 0x0001FE72u, 0x0009DB3E) < 0) /* 0x09DB1C..0x09DB3E */
            return -1;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x0010u); /* 0x09DB42 addi.w #$10, d0 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x09DB46 dbra d7, $9daf6 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - 8u); /* 0x09DB4A subq.w #$8, d0 */
    if (queue_sprite(m, r, 5u, 0x01A3u, 0u, 0u, (uint16_t)r->d[0], 0x0048u, 0x0001FE72u, 0x0009DB6E) < 0) /* 0x09DB4C..0x09DB6E */
        return -1;
    if (queue_sprite(m, r, 5u, 0x01A3u, 1u, 0u, (uint16_t)r->d[0], 0x00E8u, 0x0001FE72u, 0x0009DB94) < 0) /* 0x09DB72..0x09DB94 */
        return -1;

    if (queue_sprite(m, r, 5u, 0x01A3u, 2u, 0u, 0x0038u, 0x0048u, 0x0001FE66u, 0x0009DBBC) < 0) /* 0x09DB98..0x09DBBC */
        return -1;
    if (queue_sprite(m, r, 5u, 0x01A3u, 0u, 0u, 0x0098u, 0x0048u, 0x0001FE66u, 0x0009DBE4) < 0) /* 0x09DBC0..0x09DBE4 */
        return -1;
    if (queue_sprite(m, r, 5u, 0x01A3u, 3u, 0u, 0x0038u, 0x00E8u, 0x0001FE66u, 0x0009DC0C) < 0) /* 0x09DBE8..0x09DC0C */
        return -1;
    if (queue_sprite(m, r, 5u, 0x01A3u, 1u, 0u, 0x0098u, 0x00E8u, 0x0001FE66u, 0x0009DC34) < 0) /* 0x09DC10..0x09DC34 */
        return -1;

    r->a[7] += 4u;                                  /* 0x09DC38 rts */
    return 0;

L_09DC3A:
    wr32(m, r->a[6], 0x0009DC42u);                  /* 0x09DC3A move.l #$9dc42, (a6) */
    r->pc = 0x0009DC40u;                            /* 0x09DC40 rts */
    return 0;
}
