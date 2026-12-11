/* ROM 0x0B0C68: Upload palette rows for ending scene sprites via 0x002C50. */
#include "gl_auto.h"

int Gl_0B0C68(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t dst;
        uint32_t src;
        uint32_t ret;
    } rows[] = {
        { 0x7004u, 0x000B13BCu, 0x000B0CAAu }, /* 0x0B0C98 */
        { 0x7104u, 0x000B1438u, 0x000B0CBCu }, /* 0x0B0CAA */
        { 0x7184u, 0x000B1476u, 0x000B0CCEu }, /* 0x0B0CBC */
        { 0x4984u, 0x000B14F2u, 0x000B0CE0u }, /* 0x0B0CCE */
        { 0x5004u, 0x000B14F2u, 0x000B0CF2u }, /* 0x0B0CE0 */
        { 0x4884u, 0x000B14F2u, 0x000B0D04u }, /* 0x0B0CF2 */
        { 0x5084u, 0x000B14F2u, 0x000B0D16u }, /* 0x0B0D04 */
        { 0x5104u, 0x000B152Eu, 0x000B0D28u }, /* 0x0B0D16 */
        { 0x5184u, 0x000B156Cu, 0x000B0D3Au }, /* 0x0B0D28 */
        { 0x5204u, 0x000B15AAu, 0x000B0D4Cu }, /* 0x0B0D3A */
        { 0x5284u, 0x000B15E8u, 0x000B0D5Eu }, /* 0x0B0D4C */
        { 0x5304u, 0x000B1626u, 0x000B0D70u }, /* 0x0B0D5E */
        { 0x5384u, 0x000B1664u, 0x000B0D82u }, /* 0x0B0D70 */
        { 0x5404u, 0x000B16A2u, 0x000B0D94u }, /* 0x0B0D82 */
        { 0x5484u, 0x000B16E0u, 0x000B0DA6u }, /* 0x0B0D94 */
        { 0x5504u, 0x000B171Eu, 0x000B0DB8u }, /* 0x0B0DA6 */
        { 0x7204u, 0x000B13BCu, 0x000B0DCAu }, /* 0x0B0DB8 */
        { 0x4904u, 0x000B1A06u, 0x000B0DDCu }, /* 0x0B0DCA */
        { 0x5584u, 0x000B1A06u, 0x000B0DEEu }, /* 0x0B0DDC */
    };

    if (rd16(m, 0x00402302u) == 8u) {                      /* 0x0B0C68..0x0B0C70 */
        r->d[0] = set_word(r->d[0], 0x4804u);               /* 0x0B0C72 */
        r->d[1] = 0x1Eu;                                    /* 0x0B0C76 */
        r->a[0] = 0x000B1302u;                              /* 0x0B0C78 */
        push_long(m, r, 0x000B0C84u);                       /* 0x0B0C7E jsr $2c50.l */
        if (Gl_002C50(m, r) < 0)
            return -1;
    } else {
        /* 0x0B0C86..0x0B0C98 (no capture reaches it yet, not counted) */
        return -1;
    }

    for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); ++i) {
        r->d[0] = set_word(r->d[0], rows[i].dst);
        r->d[1] = 0x1Eu;
        r->a[0] = rows[i].src;
        push_long(m, r, rows[i].ret);
        if (Gl_002C50(m, r) < 0)
            return -1;
    }

    r->a[7] += 4u;                                          /* 0x0B0DEE rts */
    return 0;
}
