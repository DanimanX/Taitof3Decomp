/* ROM 0x09B37C: queue border frame and overlay sprites via Pb_08A5E2 (plus task init tail at 0x09B4FA). */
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

int Pb_09B37C(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0009B4FAu) {
        goto L_09B4FA;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0020u;    /* 0x09B37C move.w #$20, d0 */
    r->d[7] = 15u;                                  /* 0x09B380 moveq #$f, d7 */
    do {
        if (queue_sprite(m, r, 5u, 0x01A5u, 2u, 0u, 0x0030u, (uint16_t)r->d[0], 0x0001FE6Cu, 0x0009B3A4u) < 0) /* 0x09B382..0x09B3A4 */
            return -1;
        if (queue_sprite(m, r, 5u, 0x01A5u, 0u, 0u, 0x00A0u, (uint16_t)r->d[0], 0x0001FE6Cu, 0x0009B3CAu) < 0) /* 0x09B3A8..0x09B3CA */
            return -1;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x0010u); /* 0x09B3CE addi.w #$10, d0 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x09B3D2 dbra d7, $9b382 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0040u;    /* 0x09B3D6 move.w #$40, d0 */
    r->d[7] = 5u;                                   /* 0x09B3DA moveq #$5, d7 */
    do {
        if (queue_sprite(m, r, 5u, 0x01A5u, 0u, 0u, (uint16_t)r->d[0], 0x0010u, 0x0001FE72u, 0x0009B3FEu) < 0) /* 0x09B3DC..0x09B3FE */
            return -1;
        if (queue_sprite(m, r, 5u, 0x01A5u, 1u, 0u, (uint16_t)r->d[0], 0x0120u, 0x0001FE72u, 0x0009B424u) < 0) /* 0x09B402..0x09B424 */
            return -1;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x0010u); /* 0x09B428 addi.w #$10, d0 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x09B42C dbra d7, $9b3dc */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    if (queue_sprite(m, r, 5u, 0x01A5u, 2u, 0u, 0x0030u, 0x0010u, 0x0001FE66u, 0x0009B454u) < 0) /* 0x09B430..0x09B454 */
        return -1;
    if (queue_sprite(m, r, 5u, 0x01A5u, 0u, 0u, 0x00A0u, 0x0010u, 0x0001FE66u, 0x0009B47Cu) < 0) /* 0x09B458..0x09B47C */
        return -1;
    if (queue_sprite(m, r, 5u, 0x01A5u, 3u, 0u, 0x0030u, 0x0120u, 0x0001FE66u, 0x0009B4A4u) < 0) /* 0x09B480..0x09B4A4 */
        return -1;
    if (queue_sprite(m, r, 5u, 0x01A5u, 1u, 0u, 0x00A0u, 0x0120u, 0x0001FE66u, 0x0009B4CCu) < 0) /* 0x09B4A8..0x09B4CC */
        return -1;
    if (queue_sprite(m, r, 3u, 0x01A6u, 0u, 0u, 0x0030u, 0x0010u, 0x0001F7B2u, 0x0009B4F4u) < 0) /* 0x09B4D0..0x09B4F4 */
        return -1;

    r->a[7] += 4u;                                  /* 0x09B4F8 rts */
    return 0;

L_09B4FA:
    wr32(m, r->a[6], 0x0009B502u);                  /* 0x09B4FA move.l #$9b502, (a6) */
    r->pc = 0x0009B500u;                            /* 0x09B500 rts */
    return 0;
}
