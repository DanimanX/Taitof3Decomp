/* ROM 0x009248: test menu: colour cycle at 0x440104 for ever. */
#include "kk_auto.h"

int Kk_009248(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00924Cu: goto L_00924C;          /* turn of the loop */
    case 0x009258u: goto L_009258;          /* turn of the loop */
    case 0x009260u: goto L_009260;
    default: break;
    }
    r->d[0] = 4u;                                                    /* 0x009248 moveq #$4, d0 */
    r->d[1] = 0u;                                                    /* 0x00924A moveq #$0, d1 */
L_00924C:
    r->a[1] = 0x440104u;                                             /* 0x00924C lea.l $440104.l, a1 */
    r->d[0] = 5u;                                                    /* 0x009252 moveq #$5, d0 */
    push_long(m, r, 0x009258u);                                      /* 0x009254 jsr $2d2c.w */
    r->pc = 0x002D2Cu;
    return 0;
L_009258:
    push_word(m, r, 1u);                                             /* 0x009258 move.w #$1, -(a7) */
    push_long(m, r, 0x009260u);                                      /* 0x00925C jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_009260:
    r->a[7] += 2u;                                                   /* 0x009260 addq.l #$2, a7 */
    goto L_00924C;                                                   /* 0x009262 bra.b $924c */
}
