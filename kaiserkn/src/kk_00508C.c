/* ROM 0x00508C: tail of the display-task stop chain (entered after jsr $b56 for slot 8): stop slots
 * 0x0A..0x6C, then jsr $276a; the segment ends on reaching the rts at 0x005224. */
#include "kk_auto.h"

typedef int (*routine_t)(const f3mem_t *, f3regs_t *);

int Kk_00508C(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t slot;
        uint32_t next;
        routine_t routine;
    } cmd[] = {
        {0x0Au, 0x005096u, Kk_000B56}, {0x0Bu, 0x0050A0u, Kk_000B56}, /* 0x00508E, 0x005098 */
        {0x0Cu, 0x0050AAu, Kk_000B98}, {0x0Du, 0x0050B4u, Kk_000B98}, /* 0x0050A2, 0x0050AC */
        {0x0Eu, 0x0050BEu, Kk_000B56}, {0x10u, 0x0050C8u, Kk_000B56}, /* 0x0050B6, 0x0050C0 */
        {0x1Du, 0x0050D2u, Kk_000B56}, {0x1Eu, 0x0050DCu, Kk_000B56}, /* 0x0050CA, 0x0050D4 */
        {0x28u, 0x0050E6u, Kk_000B56}, {0x29u, 0x0050F0u, Kk_000B56}, /* 0x0050DE, 0x0050E8 */
        {0x2Du, 0x0050FAu, Kk_000B56}, {0x2Eu, 0x005104u, Kk_000B56}, /* 0x0050F2, 0x0050FC */
        {0x2Fu, 0x00510Eu, Kk_000B56}, {0x30u, 0x005118u, Kk_000B56}, /* 0x005106, 0x005110 */
        {0x31u, 0x005122u, Kk_000B56}, {0x32u, 0x00512Cu, Kk_000B56}, /* 0x00511A, 0x005124 */
        {0x33u, 0x005136u, Kk_000B56}, {0x34u, 0x005140u, Kk_000B56}, /* 0x00512E, 0x005138 */
        {0x35u, 0x00514Au, Kk_000B56}, {0x36u, 0x005154u, Kk_000B56}, /* 0x005142, 0x00514C */
        {0x37u, 0x00515Eu, Kk_000B56}, {0x38u, 0x005168u, Kk_000B56}, /* 0x005156, 0x005160 */
        {0x3Eu, 0x005172u, Kk_000B56}, {0x4Au, 0x00517Cu, Kk_000B56}, /* 0x00516A, 0x005174 */
        {0x4Eu, 0x005186u, Kk_000B98}, {0x4Bu, 0x005190u, Kk_000B98}, /* 0x00517E, 0x005188 */
        {0x52u, 0x00519Au, Kk_000B98}, {0x53u, 0x0051A4u, Kk_000B98}, /* 0x005192, 0x00519C */
        {0x54u, 0x0051AEu, Kk_000B98}, {0x57u, 0x0051B8u, Kk_000B98}, /* 0x0051A6, 0x0051B0 */
        {0x58u, 0x0051C2u, Kk_000B56}, {0x59u, 0x0051CCu, Kk_000B56}, /* 0x0051BA, 0x0051C4 */
        {0x5Au, 0x0051D6u, Kk_000B98}, {0x5Du, 0x0051E0u, Kk_000B56}, /* 0x0051CE, 0x0051D8 */
        {0x5Eu, 0x0051EAu, Kk_000B56}, {0x60u, 0x0051F4u, Kk_000B56}, /* 0x0051E2, 0x0051EC */
        {0x65u, 0x0051FEu, Kk_000B56}, {0x6Au, 0x005208u, Kk_000B56}, /* 0x0051F6, 0x005200 */
        {0x6Bu, 0x005212u, Kk_000B56}, {0x6Cu, 0x00521Cu, Kk_000B56}, /* 0x00520A, 0x005214 */
    };

    unsigned i = r->pc == 0x0050FAu ? 11u : 0u;                       /* 0x0050FA: after the call for slot 0x2D */

    if (r->pc == 0x005082u) {
        r->a[7] += 2u;                                                /* 0x005082 addq.l #$2, a7 */
        push_word(m, r, 8u);                                          /* 0x005084 move.w #$8, -(a7) */
        push_long(m, r, 0x00508Cu);                                   /* 0x005088 jsr $b56.w */
        r->pc = 0x000B56u;
        if (Kk_000B56(m, r) != 0) return -1;
        if (r->pc == 0x000A86u) return 0;                             /* this task stopped its own group */
    }
    r->a[7] += 2u;                                                    /* 0x00508C ; 0x0050FA addq.l #$2, a7 */
    for (; i < sizeof(cmd) / sizeof(cmd[0]); ++i) {
        push_word(m, r, cmd[i].slot);
        push_long(m, r, cmd[i].next);
        if (cmd[i].routine(m, r) != 0) return -1;
        r->a[7] += 2u;
    }
    push_long(m, r, 0x005224u);                                       /* 0x00521E */
    if (Kk_00276A(m, r) != 0) return -1;
    r->pc = rd32(m, r->a[7]);                                      /* 0x005224 rts */
    r->a[7] += 4u;
    return 0;
}
