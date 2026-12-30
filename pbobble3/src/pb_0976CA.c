/* ROM 0x0976CA: draw 8 RLE-compressed tilemap strips from ROM 0x26F4C..0x27092 into tile RAM 0x613000..0x613700 via Pb_0053A0. */
#include "pb_auto.h"

int Pb_0976CA(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint32_t src;
        uint32_t dst;
        uint32_t ret_pc;
    } strips[8] = {
        { 0x00026F4Cu, 0x00613000u, 0x000976E6u }, /* 0x0976CA..0x0976E6 */
        { 0x00026F8Au, 0x00613100u, 0x00097706u }, /* 0x0976EA..0x097706 */
        { 0x00026FBCu, 0x00613200u, 0x00097726u }, /* 0x09770A..0x097726 */
        { 0x00026FEEu, 0x00613300u, 0x00097746u }, /* 0x09772A..0x097746 */
        { 0x0002701Au, 0x00613400u, 0x00097766u }, /* 0x09774A..0x097766 */
        { 0x00027034u, 0x00613500u, 0x00097786u }, /* 0x09776A..0x097786 */
        { 0x00027060u, 0x00613600u, 0x000977A6u }, /* 0x09778A..0x0977A6 */
        { 0x00027092u, 0x00613700u, 0x000977C6u }  /* 0x0977AA..0x0977C6 */
    };

    for (int i = 0; i < 8; i++) {
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0x0020u);
        push_long(m, r, strips[i].dst);
        push_long(m, r, strips[i].src);
        push_long(m, r, strips[i].ret_pc);
        if (Pb_0053A0(m, r) < 0) {
            return -1;
        }
        r->a[7] += 0x10u;
    }

    r->a[7] += 4u;                                  /* 0x0977CA rts */
    return 0;
}
