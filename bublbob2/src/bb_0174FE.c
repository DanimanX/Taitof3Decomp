/* ROM 0x0174FE: find and clear the first inactive record in a backward scan. */
#include "bb_auto.h"

int Bb_0174FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7]; /* 0x0174FE movem */
    uint32_t record = rd32(m, sp + 0xCu); /* 0x017502 */
    uint16_t count = rd16(m, sp + 8u); /* 0x017506 */
    uint16_t stride = rd16(m, sp + 0xAu); /* 0x01750A */
    record += (int16_t)((uint32_t)stride * count - stride); /* 0x01750E-0x017514 */

    do {
        if (!(rd8(m, record) & 0x80u)) { /* 0x017518-0x01751C */
            wr8(m, record, 0u); /* 0x01751E */
            wr8(m, record + 1u, 0u); /* 0x017522 */
            wr8(m, record + 2u, 0u); /* 0x017528 */
            wr8(m, record + 3u, 0u); /* 0x01752E */
            wr8(m, record + 0xFu, 0u); /* 0x017534 */
            wr32(m, sp + 4u, record); /* 0x01753A-0x01753E */
            break;
        }
        record -= (int16_t)stride; /* 0x017540 */
    } while (count-- != 0); /* 0x017542 */
    r->a[7] = sp + 4u; /* 0x017546-0x01754A */
    return 0;
}
