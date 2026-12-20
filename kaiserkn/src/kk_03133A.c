/* ROM 0x03133A: fighter AI task step: clear A2+0x138 and dispatch on the opponent state and the distance D2. */
#include "kk_auto.h"

int Kk_03133A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)r->d[2];

    if (r->pc != 0x03133Au)
        return -1;

    wr16(m, r->a[2] + 0x138u, 0u);                                 /* 0x03133A */
    if (rd16(m, r->a[3] + 0x58u) == 6u) {                          /* 0x03133E ; beq.w $330de */
        r->pc = 0x0330DEu;
    } else if (d2 > 0xC0u) {                                       /* 0x031348 ; bhi.b $3136a */
        if (rd32(m, r->a[3] + 0x34u) == 0u) {                      /* 0x03136A ; beq.w $330de */
            r->pc = 0x0330DEu;
        } else {
            r->a[0] = 0x0003137Au;                                 /* 0x031372 lea.l $3137a(pc),a0 */
            r->pc = 0x031B64u;                                     /* 0x031376 bra.w $31b64 */
        }
    } else if (d2 > 0xA0u) {                                       /* 0x03134E ; bhi.w $3199a */
        r->pc = 0x03199Au;
    } else if (d2 > 0x80u) {                                       /* 0x031356 ; bhi.w $31476 */
        r->pc = 0x031476u;
    } else if (d2 > 0x60u) {                                       /* 0x03135E ; bhi.w $3161a */
        r->pc = 0x03161Au;
    } else {
        r->pc = 0x03179Cu;                                         /* 0x031366 bra.w $3179c */
    }
    return 0;
}
