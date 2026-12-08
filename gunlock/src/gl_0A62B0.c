/* ROM 0x0A62B0: queue four sprite/DPRAM transfer commands by calling the
 * transfer helper Gl_002D44 (D0 = command word, D1 = $1E, D2 = 8) four times. */
#include "gl_auto.h"

int Gl_0A62B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    /* 0x0A62B0  moveq #$1e,d1  -> moveq sets the WHOLE 32-bit register
     * (sign-extended byte); positive here so D1 = 0x0000001E. */
    r->d[1] = 0x0000001Eu;

    /* 0x0A62B2  move.w #$8,d2  -> only the low word of D2 changes */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0008u;

    /* 0x0A62B6  move.w #$4804,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4804u;

    /* 0x0A62BA  jsr $2d44.l */
    push_long(m, r, 0x0A62C0u);
    Gl_002D44(m, r);

    /* 0x0A62C0  move.w #$4884,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4884u;

    /* 0x0A62C4  jsr $2d44.l */
    push_long(m, r, 0x0A62CAu);
    Gl_002D44(m, r);

    /* 0x0A62CA  move.w #$2004,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x2004u;

    /* 0x0A62CE  jsr $2d44.l */
    push_long(m, r, 0x0A62D4u);
    Gl_002D44(m, r);

    /* 0x0A62D4  move.w #$4b04,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4B04u;

    /* 0x0A62D8  jsr $2d44.l */
    push_long(m, r, 0x0A62DEu);
    Gl_002D44(m, r);

    /* 0x0A62DE  rts */
    r->a[7] = sp + 4u;                              /* the rts pops the caller's PC */
    return 0;
}
