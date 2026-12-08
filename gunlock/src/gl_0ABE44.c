/* ROM 0x0ABE44: register two object animation tables (0xAC3CC and 0xAC40A) with the registrar at 0x002CCA. */
#include "gl_auto.h"

int Gl_0ABE44(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0ABE44 move.w #$2484,d0 : word op, only the LOW word changes;
     * the high word (0x000A at entry) survives into the call. */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x2484u;

    /* 0x0ABE48 moveq #$1e,d1 : sign-extended byte, positive here */
    r->d[1] = 0x0000001Eu;

    /* 0x0ABE4A moveq #$4,d2 */
    r->d[2] = 0x00000004u;

    /* 0x0ABE4C lea.l $ac3cc.l,a0 */
    r->a[0] = 0x000AC3CCu;

    /* 0x0ABE52 jsr $2cca.l : push the return address, callee pops it */
    push_long(m, r, 0x0ABE58u);
    Gl_002CCA(m, r);

    /* 0x0ABE58 move.w #$404,d0 : word op again, high word (0x000A, left by the
     * first call) survives -> D0 = 0x000A0404 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0404u;

    /* 0x0ABE5C moveq #$e,d1 */
    r->d[1] = 0x0000000Eu;

    /* 0x0ABE5E moveq #$4,d2 */
    r->d[2] = 0x00000004u;

    /* 0x0ABE60 lea.l $ac40a.l,a0 */
    r->a[0] = 0x000AC40Au;

    /* 0x0ABE66 jsr $2cca.l : push the return address, callee pops it */
    push_long(m, r, 0x0ABE6Cu);
    Gl_002CCA(m, r);

    /* 0x0ABE6C rts : pop the caller's return address */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
