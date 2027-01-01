/* ROM 0x095E26: draw background grid via Pb_095F7E and UI tilemap panels via Pb_0053A0. */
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

int Pb_095E26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_pc = r->pc;
    int rc;

    switch (entry_pc) {
    case 0x00095E34u:
        goto L_095E34; /* impossible test: 0x001FFFFE is ROM (0x0003 != 1); game never gets here */
    default:
        break;
    }

    push_long(m, r, 0x00095E2Au);                   /* 0x095E26 bsr.w $95f7e */
    if ((rc = Pb_095F7E(m, r)) < 0) return rc;

    if (rd16(m, 0x001FFFFEu) == 1u) {               /* 0x095E2A..0x095E32 cmpi.w #$1, $1ffffe.l ; bne.b $95e74 */
L_095E34:
        if ((rc = draw_tile_block(m, r, 0x00027F26u, 0x00611000u, 0x01A2u, 0x00095E50u)) < 0) return rc; /* 0x095E34..0x095E50 */
        if ((rc = draw_tile_block(m, r, 0x0002804Au, 0x00611780u, 0x01A2u, 0x00095E70u)) < 0) return rc; /* 0x095E54..0x095E70 */
    }

    if ((rc = draw_tile_block(m, r, 0x00028074u, 0x00612984u, 0x0022u, 0x00095E90u)) < 0) return rc; /* 0x095E74..0x095E90 */
    if ((rc = draw_tile_block(m, r, 0x00028074u, 0x0061299Cu, 0x0022u, 0x00095EB0u)) < 0) return rc; /* 0x095E94..0x095EB0 */
    if ((rc = draw_tile_block(m, r, 0x00028074u, 0x006129B4u, 0x0022u, 0x00095ED0u)) < 0) return rc; /* 0x095EB4..0x095ED0 */

    if (rd8(m, r->a[5] - 0x0696u) != 0u) {          /* 0x095ED4..0x095ED8 tst.b -$696(a5) ; beq.b $95f3c */
        if ((rc = draw_tile_block(m, r, 0x00027F48u, 0x00612204u, 0x0021u, 0x00095EF6u)) < 0) return rc; /* 0x095EDA..0x095EF6 */
        if ((rc = draw_tile_block(m, r, 0x00027F48u, 0x0061221Cu, 0x0021u, 0x00095F16u)) < 0) return rc; /* 0x095EFA..0x095F16 */
        if ((rc = draw_tile_block(m, r, 0x00027F48u, 0x00612234u, 0x0021u, 0x00095F36u)) < 0) return rc; /* 0x095F1A..0x095F36 */
    } else {
        if ((rc = draw_tile_block(m, r, 0x00027F48u, 0x00612210u, 0x0021u, 0x00095F58u)) < 0) return rc; /* 0x095F3C..0x095F58 */
        if ((rc = draw_tile_block(m, r, 0x00027F48u, 0x00612228u, 0x0021u, 0x00095F78u)) < 0) return rc; /* 0x095F5C..0x095F78 */
    }

    if (entry_pc != 0u) {
        r->pc = rd32(m, r->a[7]);
    }
    r->a[7] += 4u;                                  /* 0x095F3A / 0x095F7C rts */
    return 0;
}
