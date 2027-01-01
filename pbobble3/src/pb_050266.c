/* ROM 0x050266: draw 3 RLE tilemap strips (routine starts at 0x050258..0x0502B8; 0x050266 falls inside 0x050262 pea.l $612000.l) into 0x612000, 0x613000, 0x613480 via Pb_005430. */
#include "pb_auto.h"

int Pb_050266(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t width;
        uint32_t dst;
        uint32_t src;
        uint32_t ret_pc;
    } k_strips[3] = {
        { 0x0020u, 0x00612000u, 0x0016B6C2u, 0x00050274u }, /* 0x050258..0x050277 (0x050266 inside 0x050262 pea.l) */
        { 0x0024u, 0x00613000u, 0x0016B792u, 0x00050294u }, /* 0x050278..0x050297 */
        { 0x0028u, 0x00613480u, 0x0016B842u, 0x000502B4u }  /* 0x050298..0x0502B7 */
    };
    uint32_t i;
    int rc;

    for (i = 0u; i < sizeof(k_strips) / sizeof(k_strips[0]); i++) {
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, k_strips[i].width);         /* move.w #width, -(a7) */
        push_long(m, r, k_strips[i].dst);           /* pea.l dst.l */
        push_long(m, r, k_strips[i].src);           /* move.l #src, -(a7) */
        push_long(m, r, k_strips[i].ret_pc);        /* jsr $5430.l */
        if ((rc = Pb_005430(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 0x10u;                           /* lea.l $10(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x0502B8 rts */
    return 0;
}
