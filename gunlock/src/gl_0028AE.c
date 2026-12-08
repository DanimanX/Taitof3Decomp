/* ROM 0x0028AE: clear bits 12 and 2 of the six input/status mask words at A5-0x7F24..A5-0x7F18 */
#include "gl_auto.h"

int Gl_0028AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0028AE move.w #$dfff,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xDFFFu;

    /* 0x0028B2 and.w d0,$4000E2(a5) */
    wr16(m, a5 - 0x7F1Eu, (uint16_t)(rd16(m, a5 - 0x7F1Eu) & 0xDFFFu));
    /* 0x0028B6 and.w d0,$4000E4(a5) */
    wr16(m, a5 - 0x7F1Cu, (uint16_t)(rd16(m, a5 - 0x7F1Cu) & 0xDFFFu));
    /* 0x0028BA and.w d0,$4000E6(a5) */
    wr16(m, a5 - 0x7F1Au, (uint16_t)(rd16(m, a5 - 0x7F1Au) & 0xDFFFu));
    /* 0x0028BE and.w d0,$4000E8(a5) */
    wr16(m, a5 - 0x7F18u, (uint16_t)(rd16(m, a5 - 0x7F18u) & 0xDFFFu));
    /* 0x0028C2 and.w d0,$4000DC(a5) */
    wr16(m, a5 - 0x7F24u, (uint16_t)(rd16(m, a5 - 0x7F24u) & 0xDFFFu));

    /* 0x0028C6 move.w #$fdff,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFDFFu;

    /* 0x0028CA and.w d0,$4000DE(a5) */
    wr16(m, a5 - 0x7F22u, (uint16_t)(rd16(m, a5 - 0x7F22u) & 0xFDFFu));

    /* 0x0028CE rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
