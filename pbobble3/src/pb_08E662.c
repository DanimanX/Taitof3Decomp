/* ROM 0x08E662: spawn 8 attract/screen object slots via Pb_08A49C and set state pointer A5-0x3DA to 0x08E6DC. */
#include "pb_auto.h"

int Pb_08E662(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint32_t obj;
        uint32_t ret;
    } spawns[8] = {
        { 0x0008EF90u, 0x0008E66Eu },   /* 0x08E662..0x08E66E */
        { 0x0008EACCu, 0x0008E67Cu },   /* 0x08E670..0x08E67C */
        { 0x0008EA88u, 0x0008E68Au },   /* 0x08E67E..0x08E68A */
        { 0x0008EA04u, 0x0008E698u },   /* 0x08E68C..0x08E698 */
        { 0x0008EA46u, 0x0008E6A6u },   /* 0x08E69A..0x08E6A6 */
        { 0x0008E876u, 0x0008E6B4u },   /* 0x08E6A8..0x08E6B4 */
        { 0x0008E1F4u, 0x0008E6C2u },   /* 0x08E6B6..0x08E6C2 */
        { 0x0008F14Au, 0x0008E6D0u },   /* 0x08E6C4..0x08E6D0 */
    };
    int i;

    for (i = 0; i < 8; i++) {
        push_long(m, r, spawns[i].obj);
        push_long(m, r, spawns[i].ret);
        if (Pb_08A49C(m, r) < 0) {
            return -1;
        }
        r->a[7] += 4u;
    }

    wr32(m, r->a[5] - 0x03DAu, 0x0008E6DCu);    /* 0x08E6D2 move.l #$8e6dc, -$3da(a5) */
    r->a[7] += 4u;                              /* 0x08E6DA rts */
    return 0;
}
