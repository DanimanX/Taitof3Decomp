/* ROM 0x0555BC: draw 8 consecutive 0x20-row RLE tilemap strips (routine starts at 0x0555AE..0x0556AE; 0x0555BC falls inside 0x0555B8 pea.l $613000.l) into 0x613000..0x613700 via Pb_005430. */
#include "pb_auto.h"

int Pb_0555BC(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint32_t dst;
        uint32_t src;
        uint32_t ret_pc;
    } k_strips[8] = {
        { 0x00613000u, 0x0016E2BEu, 0x000555CAu }, /* 0x0555AE..0x0555CD (0x0555BC inside 0x0555B8 pea.l) */
        { 0x00613100u, 0x0016E2FCu, 0x000555EAu }, /* 0x0555CE..0x0555ED */
        { 0x00613200u, 0x0016E32Eu, 0x0005560Au }, /* 0x0555EE..0x05560D */
        { 0x00613300u, 0x0016E360u, 0x0005562Au }, /* 0x05560E..0x05562D */
        { 0x00613400u, 0x0016E38Cu, 0x0005564Au }, /* 0x05562E..0x05564D */
        { 0x00613500u, 0x0016E3A6u, 0x0005566Au }, /* 0x05564E..0x05566D */
        { 0x00613600u, 0x0016E3D2u, 0x0005568Au }, /* 0x05566E..0x05568D */
        { 0x00613700u, 0x0016E404u, 0x000556AAu }  /* 0x05568E..0x0556AD */
    };
    uint32_t i;
    int rc;

    for (i = 0u; i < sizeof(k_strips) / sizeof(k_strips[0]); i++) {
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0x0020u);                   /* move.w #$20, -(a7) */
        push_long(m, r, k_strips[i].dst);           /* pea.l dst.l */
        push_long(m, r, k_strips[i].src);           /* move.l #src, -(a7) */
        push_long(m, r, k_strips[i].ret_pc);        /* jsr $5430.l */
        if ((rc = Pb_005430(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 0x10u;                           /* lea.l $10(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x0556AE rts */
    return 0;
}
