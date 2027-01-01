/* ROM 0x050F74: draw 10 consecutive 0x24-row RLE tilemap strips (routine starts at 0x050F66..0x0510AC; 0x050F74 falls inside 0x050F70 pea.l $610700.l) into 0x610700..0x610748 via Pb_005430 and set next script pointer (A6)=0x132A3E. */
#include "pb_auto.h"

int Pb_050F74(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint32_t dst;
        uint32_t ret_pc;
    } k_strips[10] = {
        { 0x00610700u, 0x00050F82u }, /* 0x050F66..0x050F85 (0x050F74 inside 0x050F70 pea.l) */
        { 0x00610708u, 0x00050FA2u }, /* 0x050F86..0x050FA5 */
        { 0x00610710u, 0x00050FC2u }, /* 0x050FA6..0x050FC5 */
        { 0x00610718u, 0x00050FE2u }, /* 0x050FC6..0x050FE5 */
        { 0x00610720u, 0x00051002u }, /* 0x050FE6..0x051005 */
        { 0x00610728u, 0x00051022u }, /* 0x051006..0x051025 */
        { 0x00610730u, 0x00051042u }, /* 0x051026..0x051045 */
        { 0x00610738u, 0x00051062u }, /* 0x051046..0x051065 */
        { 0x00610740u, 0x00051082u }, /* 0x051066..0x051085 */
        { 0x00610748u, 0x000510A2u }  /* 0x051086..0x0510A5 */
    };
    uint32_t i;
    int rc;

    for (i = 0u; i < sizeof(k_strips) / sizeof(k_strips[0]); i++) {
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0x0024u);                   /* move.w #$24, -(a7) */
        push_long(m, r, k_strips[i].dst);           /* pea.l dst.l */
        push_long(m, r, 0x0017773Cu);               /* move.l #$17773c, -(a7) */
        push_long(m, r, k_strips[i].ret_pc);        /* jsr $5430.l */
        if ((rc = Pb_005430(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 0x10u;                           /* lea.l $10(a7), a7 */
    }

    wr32(m, r->a[6], 0x00132A3Eu);                  /* 0x0510A6 move.l #$132a3e, (a6) */
    r->a[7] += 4u;                                  /* 0x0510AC rts */
    return 0;
}
