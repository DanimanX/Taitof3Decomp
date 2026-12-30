/* partial 0x095E26: draw background grid via 0x095F7E and UI tilemap panels via Pb_0053A0. */
#include "pb_auto.h"

static int draw_tile_block(const f3mem_t *m, f3regs_t *r, uint32_t src,
                           uint32_t dst, uint16_t pal_w, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, pal_w);
    push_long(m, r, dst);
    push_long(m, r, src);
    push_long(m, r, ret_pc);
    rc = Pb_0053A0(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 16u;
    return 0;
}

/* ROM 0x095F7E: fill 8x8 meta-tile grid at 0x613000 with 4 sub-blocks per cell via Pb_0053A0. */
static int sub_095F7E(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t srcs[4] = { 0x00027F16u, 0x00027F0Eu, 0x00027F1Eu, 0x00027F0Eu };
    static const uint32_t rets[4] = { 0x00095FB8u, 0x00095FECu, 0x00096020u, 0x00096056u };
    uint16_t d7w = 7u;                              /* 0x095F7E */

    for (;;) {
        uint16_t d4w = (uint16_t)(d7w << 2);        /* 0x095F82..0x095F84 */
        uint16_t d6w = 7u;                          /* 0x095F86 */

        for (;;) {
            uint16_t d5w = (uint16_t)(d6w << 2);    /* 0x095F8A..0x095F8C */
            int i;

            for (i = 0; i < 4; i++) {
                uint32_t dst;
                int16_t off;
                int rc;

                if (i == 1) {
                    d4w = (uint16_t)(d4w + 2u);     /* 0x095FC0 */
                } else if (i == 2) {
                    d5w = (uint16_t)(d5w + 2u);     /* 0x095FF4 */
                } else if (i == 3) {
                    d4w = (uint16_t)(d4w - 2u);     /* 0x096028 */
                }

                r->d[4] = set_word(r->d[4], d4w);
                r->d[5] = set_word(r->d[5], d5w);
                r->a[7] -= 8u;                      /* movem.l d4-d5,-(a7) */
                wr32(m, r->a[7] + 0u, r->d[4]);
                wr32(m, r->a[7] + 4u, r->d[5]);

                off = (int16_t)((int16_t)(d4w << 2) + (int16_t)(d5w << 7));
                dst = (uint32_t)(0x00613000 + (int32_t)off);
                r->d[4] = dst;
                r->d[5] = set_word(r->d[5], (uint16_t)(d5w << 7));
                rc = draw_tile_block(m, r, srcs[i], dst, 0x0020u, rets[i]);
                if (rc < 0) {
                    return rc;
                }

                r->d[4] = rd32(m, r->a[7] + 0u);    /* movem.l (a7)+,d4-d5 */
                r->d[5] = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                d4w = (uint16_t)r->d[4];
                d5w = (uint16_t)r->d[5];
            }

            d6w = (uint16_t)(d6w - 1u);             /* 0x09605E dbra d6,$95f8a */
            r->d[6] = set_word(r->d[6], d6w);
            if (d6w == 0xFFFFu) {
                break;
            }
        }

        d7w = (uint16_t)(d7w - 1u);                 /* 0x096062 dbra d7,$95f82 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                  /* 0x096066 rts */
    return 0;
}

int Pb_095E26(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00095E2Au);                   /* 0x095E26 bsr.w $95f7e */
    if ((rc = sub_095F7E(m, r)) < 0) return rc;

    if (rd16(m, 0x001FFFFEu) == 1u) {               /* 0x095E2A..0x095E32 (no capture reaches it yet, not counted) */
        if ((rc = draw_tile_block(m, r, 0x00027F26u, 0x00611000u, 0x01A2u, 0x00095E50u)) < 0) return rc;
        if ((rc = draw_tile_block(m, r, 0x0002804Au, 0x00611780u, 0x01A2u, 0x00095E70u)) < 0) return rc;
    }

    if ((rc = draw_tile_block(m, r, 0x00028074u, 0x00612984u, 0x0022u, 0x00095E90u)) < 0) return rc; /* 0x095E74 */
    if ((rc = draw_tile_block(m, r, 0x00028074u, 0x0061299Cu, 0x0022u, 0x00095EB0u)) < 0) return rc; /* 0x095E94 */
    if ((rc = draw_tile_block(m, r, 0x00028074u, 0x006129B4u, 0x0022u, 0x00095ED0u)) < 0) return rc; /* 0x095EB4 */

    if (rd8(m, r->a[5] - 0x0696u) != 0u) {          /* 0x095ED4..0x095ED8 */
        if ((rc = draw_tile_block(m, r, 0x00027F48u, 0x00612204u, 0x0021u, 0x00095EF6u)) < 0) return rc; /* 0x095EDA */
        if ((rc = draw_tile_block(m, r, 0x00027F48u, 0x0061221Cu, 0x0021u, 0x00095F16u)) < 0) return rc; /* 0x095EFA */
        if ((rc = draw_tile_block(m, r, 0x00027F48u, 0x00612234u, 0x0021u, 0x00095F36u)) < 0) return rc; /* 0x095F1A */
    } else {
        if ((rc = draw_tile_block(m, r, 0x00027F48u, 0x00612210u, 0x0021u, 0x00095F58u)) < 0) return rc; /* 0x095F3C */
        if ((rc = draw_tile_block(m, r, 0x00027F48u, 0x00612228u, 0x0021u, 0x00095F78u)) < 0) return rc; /* 0x095F5C */
    }

    r->a[7] += 4u;                                  /* 0x095F3A / 0x095F7C rts */
    return 0;
}
