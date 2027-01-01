/* ROM 0x052C70: tail of dead routine 0x052C3E (0x052C70 falls inside 0x052C6C pea.l $612004.l); draw tilemap strips via Pb_005430 based on A5+0x2FA4 and advance A5-0x46C. */
#include "pb_auto.h"

static int draw_tile_052C70(const f3mem_t *m, f3regs_t *r, uint32_t src, uint32_t dst, uint16_t flags, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, 0u);                            /* clr.w -(a7) */
    push_word(m, r, 0u);                            /* clr.w -(a7) */
    push_word(m, r, 0u);                            /* clr.w -(a7) */
    push_word(m, r, flags);                         /* move.w #flags, -(a7) */
    push_long(m, r, dst);                           /* pea.l dst.l */
    push_long(m, r, src);                           /* move.l #src, -(a7) */
    push_long(m, r, ret_pc);                        /* jsr $5430.l */
    rc = Pb_005430(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 0x10u;                               /* lea.l $10(a7), a7 */
    return 0;
}

int Pb_052C70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry_pc = r->pc;
    int rc;

    switch (entry_pc) {
    case 0x00052C62u:
        break;
    case 0x00052C82u:
        goto L_052C82;
    default:
        break;
    }

    /* 0x052C62..0x052C7E (0x052C70 inside 0x052C6C pea.l $612004.l) */
    push_word(m, r, 0u);                            /* 0x052C62 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x052C64 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x052C66 clr.w -(a7) */
    push_word(m, r, 0x01A0u);                       /* 0x052C68 move.w #$1a0, -(a7) */
    push_long(m, r, 0x00612004u);                   /* 0x052C6C pea.l $612004.l (0x052C70 inside pea.l) */
    push_long(m, r, 0x0016F2EEu);                   /* 0x052C72 move.l #$16f2ee, -(a7) */
    push_long(m, r, 0x00052C7Eu);                   /* 0x052C78 jsr $5430.l */
    if ((rc = Pb_005430(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 0x10u;                               /* 0x052C7E lea.l $10(a7), a7 */

L_052C82:
    if (rd16(m, a5 + 0x2FA4u) == 3u) {              /* 0x052C82..0x052C88 cmpi.w #$3, $2fa4(a5) ; bne.b $52ccc */
        /* 0x052C8A..0x052CA6 */
        rc = draw_tile_052C70(m, r, 0x0016F32Au, 0x00611100u, 0x0023u, 0x00052CA6u); /* 0x052C8A..0x052CA6 */
        if (rc < 0) {
            return rc;
        }
        /* 0x052CAA..0x052CC6 */
        rc = draw_tile_052C70(m, r, 0x0016F32Au, 0x00611128u, 0x0023u, 0x00052CC6u); /* 0x052CAA..0x052CC6 */
        if (rc < 0) {
            return rc;
        }
        goto L_052CEC;                              /* 0x052CCA bra.b $52cec */
    }

    /* 0x052CCC..0x052CE8 */
    rc = draw_tile_052C70(m, r, 0x0016F32Au, 0x00611114u, 0x0023u, 0x00052CE8u); /* 0x052CCC..0x052CE8 */
    if (rc < 0) {
        return rc;
    }

L_052CEC:
    wr16(m, a5 - 0x046Cu, (uint16_t)(rd16(m, a5 - 0x046Cu) + 1u)); /* 0x052CEC addq.w #$1, -$46c(a5) */
    if (entry_pc != 0u) {
        r->pc = rd32(m, r->a[7]);
    }
    r->a[7] += 4u;                                  /* 0x052CF0 rts */
    return 0;
}
