/* ROM 0x013048: clear a group of driver/status Work RAM fields around A5-0x7F48 and
 * A5-0x42EC, then set the flag bytes/words at A5-0x7F2F (0x80) and A5-0x42EE (0x0080). */
#include "gl_auto.h"

int Gl_013048(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    r->d[0] = 0u;                                   /* 0x013048 moveq #$0,D0 */

    wr32(m, a5 - 0x7F44u, 0u);                      /* 0x01304A move.l D0,$4000BC */
    wr32(m, a5 - 0x7F48u, 0u);                      /* 0x01304E move.l D0,$4000B8 */
    wr8(m,  a5 - 0x7F30u, 0u);                      /* 0x013052 move.b D0,$4000D0 */
    wr8(m,  a5 - 0x7F2Fu, 0x80u);                   /* 0x013056 move.b #$80,$4000D1 */

    wr32(m, a5 - 0x42ECu, 0u);                      /* 0x01305C move.l D0,$403D14 */
    wr32(m, a5 - 0x42E8u, 0u);                      /* 0x013060 move.l D0,$403D18 */
    wr16(m, a5 - 0x42EEu, 0x0080u);                 /* 0x013064 move.w #$80,$403D12 */

    r->a[7] = sp + 4u;                              /* 0x01306A rts */
    return 0;
}
