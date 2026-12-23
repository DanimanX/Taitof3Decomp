/* ROM 0x03FF6E: deactivate task IDs via 0x000B56 (0x15..0x2A), then continue at 0x03FFD2 (Kk_03FFD2). */
#include "kk_auto.h"

int Kk_03FF6E(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t id;
        uint32_t ret;
    } calls[] = {
        { 0x0015u, 0x0003FF78u },                                  /* 0x03FF6E..0x03FF74 */
        { 0x0014u, 0x0003FF82u },                                  /* 0x03FF78..0x03FF7E */
        { 0x000Fu, 0x0003FF8Cu },                                  /* 0x03FF82..0x03FF88 */
        { 0x0016u, 0x0003FF96u },                                  /* 0x03FF8C..0x03FF92 */
        { 0x0003u, 0x0003FFA0u },                                  /* 0x03FF96..0x03FF9C */
        { 0x002Cu, 0x0003FFAAu },                                  /* 0x03FFA0..0x03FFA6 */
        { 0x0027u, 0x0003FFB4u },                                  /* 0x03FFAA..0x03FFB0 */
        { 0x0017u, 0x0003FFBEu },                                  /* 0x03FFB4..0x03FFBA */
        { 0x0061u, 0x0003FFC8u },                                  /* 0x03FFBE..0x03FFC4 */
        { 0x002Au, 0x0003FFD2u },                                  /* 0x03FFC8..0x03FFCE */
    };
    unsigned i;

    switch (r->pc) {
    case 0x0003FF6Eu:
        goto L_03FF6E;
    default:
        return -1;
    }

L_03FF6E:
    for (i = 0; i < sizeof(calls) / sizeof(calls[0]); i++) {
        r->a[7] += 2u;                                             /* addq.l #$2, a7 */
        push_word(m, r, calls[i].id);                              /* move.w #id, -(a7) */
        push_long(m, r, calls[i].ret);                             /* jsr $b56.w */
        r->pc = 0x000B56u;
        if (Kk_000B56(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    }

    r->pc = 0x0003FFD2u;                                           /* fall through to 0x03FFD2 */
    return Kk_03FFD2(m, r);
}
