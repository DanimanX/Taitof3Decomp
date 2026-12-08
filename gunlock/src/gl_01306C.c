/* ROM 0x01306C: clear a block of driver state words/bytes around A5-0x7F40 and A5-0x40EC
 * (zero two longs + one byte at 0x4000C0/0x4000C4/0x4000D2, set 0x4000CF to $80,
 *  zero two longs at 0x403F14/0x403F18 and store word $0080 at 0x403F12). */
#include "gl_auto.h"

int Gl_01306C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = 0u;                                  /* 0x01306C moveq #$0,d0 */

    wr32(m, a5 - 0x7F3Cu, 0u);                     /* 0x01306E -> 0x4000C4 */
    wr32(m, a5 - 0x7F40u, 0u);                     /* 0x013072 -> 0x4000C0 */
    wr8(m,  a5 - 0x7F2Eu, 0u);                     /* 0x013076 -> 0x4000D2 */
    wr8(m,  a5 - 0x7F31u, 0x80u);                  /* 0x01307A -> 0x4000CF */

    wr32(m, a5 - 0x40ECu, 0u);                     /* 0x013080 -> 0x403F14 */
    wr32(m, a5 - 0x40E8u, 0u);                     /* 0x013084 -> 0x403F18 */
    wr16(m, a5 - 0x40EEu, 0x0080u);                /* 0x013088 -> 0x403F12 */

    r->a[7] = r->a[7] + 4u;                        /* 0x01308E rts */
    return 0;
}
