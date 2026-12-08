/* ROM 0x0A62E0: set D1=$1E, D2 low word=8 (high word preserved), then call 0x2D44
 * four times with D0 = $2084, $4904, $4A04, $4A84, then rts. */
#include "gl_auto.h"

int Gl_0A62E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->d[1] = 0x0000001Eu;                              /* 0x0A62E0 moveq #$1e,d1 (full 32-bit) */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0008u;       /* 0x0A62E2 move.w #$8,d2 (low word only) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x2084u;       /* 0x0A62E6 move.w #$2084,d0 */
    push_long(m, r, 0x0A62F0u);                         /* 0x0A62EA jsr $2d44.l */
    Gl_002D44(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4904u;       /* 0x0A62F0 move.w #$4904,d0 */
    push_long(m, r, 0x0A62FAu);                         /* 0x0A62F4 jsr $2d44.l */
    Gl_002D44(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4A04u;       /* 0x0A62FA move.w #$4a04,d0 */
    push_long(m, r, 0x0A6304u);                         /* 0x0A62FE jsr $2d44.l */
    Gl_002D44(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4A84u;       /* 0x0A6304 move.w #$4a84,d0 */
    push_long(m, r, 0x0A630Eu);                         /* 0x0A6308 jsr $2d44.l */
    Gl_002D44(m, r);

    r->a[7] = sp + 4u;                                  /* 0x0A630E rts */
    return 0;
}
