/* ROM 0x0C9CC0: the parameter table Ghidra takes for the entry of the second
 * "bubble burst" init 0x0C9CEC (word/count pairs ending 0x0000/0xFFFF).
 * Executed as code it only READS memory (BTST with D0 as the bit number,
 * D0 = 0xFF after each ORI.B) and falls through into 0x0C9CEC, which does the
 * real work (palette 2, animation fields, 0x0C95AA, hand-off to 0x01BE54).
 * The capture returns normally (this prefix leaves the stack alone, but the
 * 0x0C9CEC movem.l d0 and 0x018554's omitted d0/a0 save are written). */
#include "bb_auto.h"

int Bb_0C9CC0(const f3mem_t *m, f3regs_t *r)
{
    (void)rd32(m, r->a[0] + 8u);                        /* 0x0C9CC0 btst.l d0,$8(a0) */
    (void)rd32(m, r->a[1] + 8u);                        /* 0x0C9CC4 btst.l d0,$8(a1) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x000000FFu;    /* 0x0C9CC8 ori.b #$ff,d0 */
    (void)rd32(m, r->a[0] + 8u);                        /* 0x0C9CCC */
    (void)rd32(m, r->a[1] + 8u);                        /* 0x0C9CD0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x000000FFu;    /* 0x0C9CD4 */
    /* 0x0C9CD8..0x0C9CE4: btst.l d0,$a(An,D0.w), index = D0.w sign-extended */
    {
        uint32_t idx = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] + 0x0Au;

        (void)rd32(m, r->a[0] + idx);
        (void)rd32(m, r->a[1] + idx);
        (void)rd32(m, r->a[2] + idx);
        (void)rd32(m, r->a[3] + idx);
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x000000FFu;    /* 0x0C9CE8 ori.b #$ff,d0 */

    {
        uint32_t a6 = r->a[6];
        int rc;

        wr32(m, r->a[7] - 4u, r->d[0]);    /* 0x0C9CEC movem.l d0,-(a7) */
        rc = Bb_0C9CEC(m, r);              /* 0x0C9CEC: the real init */
        if (rc < 0)
            return rc;
        /* 0x018554's movem.l d0/a0,-(a7) save is not written by its translation:
         * D0 = the action word handed to 0x01B308, A0 = *(+0x22) it loads. */
        {
            uint32_t tbl = rd32(m, a6 + 0x22u);
            uint32_t scr = rd32(m, tbl + 4u);     /* action 1, pushed by 0x0C9DE8 */

            if (scr == 0x0001A260u || scr == 0x0001A378u) {
                wr32(m, r->a[7] - 0x40u, rd16(m, 0x0001BE98u + 2u));
                wr32(m, r->a[7] - 0x3Cu, tbl);
            }
        }
        return rc;
    }
}
