/* ROM 0x0E90D2: discard the preceding setup arguments and initialize
 * scroll control. The caller return address is at entry SP+0x10. */
#include "bb_auto.h"

/* ROM 0x0EDB76: clear the scroll state and set the mode-dependent video
 * register values. The memory model compares the Work RAM writes. */
static void init_scroll(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x7D74u, 0u);               /* 0x0EDB76 */
    wr32(m, a5 - 0x7D60u, 0u);               /* 0x0EDB7A */
    wr32(m, a5 - 0x7D84u, 0u);               /* 0x0EDB7E */
    wr32(m, a5 - 0x7D70u, 0u);               /* 0x0EDB82 */
    wr32(m, a5 - 0x7D80u, 0u);               /* 0x0EDB86 */
    wr32(m, a5 - 0x7D6Cu, 0u);               /* 0x0EDB8A */
    wr32(m, a5 - 0x7D7Cu, 0u);               /* 0x0EDB8E */
    wr32(m, a5 - 0x7D68u, 0u);               /* 0x0EDB92 */
    wr32(m, a5 - 0x7D78u, 0u);               /* 0x0EDB96 */
    wr32(m, a5 - 0x7D64u, 0u);               /* 0x0EDB9A */

    if (rd16(m, a5 - 0x8000u) == 0u) {       /* 0x0EDB9E-0x0EDBA2 */
        wr16(m, 0x660018u, 0x0029u);          /* 0x0EDBA6 */
        wr16(m, 0x66001Au, 0x001Fu);          /* 0x0EDBAE */
        wr16(m, 0x660000u, 0xF600u);          /* 0x0EDBB6 */
        wr16(m, 0x660008u, 0xFF80u);          /* 0x0EDBBE */
        wr16(m, 0x660002u, 0xF700u);          /* 0x0EDBC6 */
        wr16(m, 0x66000Au, 0xFF80u);          /* 0x0EDBCE */
        wr16(m, 0x660004u, 0xF800u);          /* 0x0EDBD6 */
        wr16(m, 0x66000Cu, 0xFF80u);          /* 0x0EDBDE */
        wr16(m, 0x660006u, 0xF900u);          /* 0x0EDBE6 */
        wr16(m, 0x66000Eu, 0xFF80u);          /* 0x0EDBEE */
    } else {
        wr16(m, 0x660018u, 0x009Eu);          /* 0x0EDBF8 */
        wr16(m, 0x66001Au, 0x0101u);          /* 0x0EDC00 */
        wr16(m, 0x660000u, 0x5A00u);          /* 0x0EDC08 */
        wr16(m, 0x660008u, 0x7080u);          /* 0x0EDC10 */
        wr16(m, 0x660002u, 0x5900u);          /* 0x0EDC18 */
        wr16(m, 0x66000Au, 0x7080u);          /* 0x0EDC20 */
        wr16(m, 0x660004u, 0x5800u);          /* 0x0EDC28 */
        wr16(m, 0x66000Cu, 0x7080u);          /* 0x0EDC30 */
        wr16(m, 0x660006u, 0x5700u);          /* 0x0EDC38 */
        wr16(m, 0x66000Eu, 0x7080u);          /* 0x0EDC40 */
    }
    r->a[7] += 4u;                           /* 0x0EDBF6 / 0x0EDC48: rts */
}

int Bb_0E90D2(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 0x10u;                        /* 0x0E90D2 */
    wr16(m, 0x66001Eu, 0x0080u);              /* 0x0E90D6 */
    push_long(m, r, 0x0E90E4u);               /* 0x0E90DE: jsr */
    init_scroll(m, r);
    r->a[7] += 4u;                           /* 0x0E90E4: rts */
    return 0;
}
