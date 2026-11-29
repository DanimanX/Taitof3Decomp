/* ROM 0x164404: seed the camera/scroll step word at A5+0x1C10 (0x409C10) with
 * 4. One of the small constant-setter thunks 0x164404..0x16444A
 * (+4/+3/+2/+1/-4/-3/-2/-1/0) that install a fixed value into that word:
 *
 *   164404  move.w  #$4, $1c10(a5)
 *   16440A  rts
 *
 * It is never the target of a jsr/bsr: 0x00164404 occurs exactly once in
 * maincpu.bin, as the +6 long of the first 16-byte command record in the
 * table 0x164830..0x1648CF (rows carry 0x164404, 0x164424, 0x16440C,
 * 0x16442C, 0x164414, 0x164434, 0x16441C, 0x16443C, 0x16441C, 0x164444), and
 * the follower code installs only 0x164350/0x16438A/0x1643C4/0x1643D0 as an
 * object's A4+0x1C -- so gameplay never runs this record.
 *
 * Reads no register and sets no condition codes: the whole effect is the
 * single 16-bit store (0x409C10 is read back by 0x0C6590 / 0x0C668A /
 * 0x14F1F0). */
#include "ea_auto.h"

int Ea_164404(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr16(m, r->a[5] + 0x1C10u, 4u);                /* 0x164404 move.w #$4,$1c10(a5) */

    r->a[7] = sp + 4u;                              /* 0x16440A rts pops the return PC */
    return 0;
}
