/* ROM 0x00B34A: start a round's "second half" setup: release the box list at
 * A5+0x6A6A, print the text at ROM 0x00B2C4, clear the counters/state bytes,
 * rebuild the object pools (0x0A999E/0x0A99E0/0x0B2C24), reload the stage
 * handler at A5+0x154 through 0x01B4F0 and arm the 0x708-frame timer. Ends by
 * pushing the yield argument; the Line-A 0xA010 at 0x00B3EC is outside the
 * captured function. */
#include "bb_auto.h"

int Bb_00B34A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, a5 + 0x6A6Au);             /* 0x00B34A pea.l $6a6a(a5) */
    push_long(m, r, 0x0000B354u);              /* 0x00B34E jsr 0x005FA6 */
    if (Bb_005FA6(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x00B354 adda.w #$4,a7 */
    wr8(m, a5 + 0x1F8u, 0u);                   /* 0x00B358 move.b #$0,$1f8(a5) */
    push_long(m, r, 0x0000B2C4u);              /* 0x00B35E pea.l $b2c4(pc) */
    push_long(m, r, 0x0000B368u);              /* 0x00B362 jsr 0x017578 */
    if (Bb_017578(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x00B368 adda.w #$4,a7 */
    wr16(m, a5 + 0x35Au, 0u);                  /* 0x00B36C */
    wr16(m, a5 + 0x36Cu, 0u);                  /* 0x00B372 */
    wr32(m, a5 + 0x35Cu, 0u);                  /* 0x00B378 */
    wr32(m, a5 + 0x360u, 0u);                  /* 0x00B380 */
    wr32(m, a5 + 0x364u, 0u);                  /* 0x00B388 */
    wr32(m, a5 + 0x368u, 0u);                  /* 0x00B390 */
    push_long(m, r, 0x0000B39Eu);              /* 0x00B398 jsr 0x0A999E */
    if (Bb_0A999E(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000B3A4u);              /* 0x00B39E jsr 0x0A99E0 */
    if (Bb_0A99E0(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000B3AAu);              /* 0x00B3A4 jsr 0x0B2C24 */
    if (Bb_0B2C24(m, r) < 0)
        return -1;
    wr8(m, a5 + 0x1FDu, 0u);                   /* 0x00B3AA move.b #$0,$1fd(a5) */
    wr32(m, a5 + 0x26Eu, 0u);                  /* 0x00B3B0 */
    wr32(m, a5 + 0x1A4u, 0u);                  /* 0x00B3B8 */
    push_long(m, r, 0x0000B3C4u);              /* 0x00B3C0 bsr.w 0x00EDB8 */
    if (Bb_00EDB8(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000B3CAu);              /* 0x00B3C4 jsr 0x01BC5A */
    if (Bb_01BC5A(m, r) < 0)
        return -1;
    r->a[0] = rd32(m, a5 + 0x154u);            /* 0x00B3CA movea.l $154(a5),a0 */
    push_long(m, r, rd32(m, r->a[0] + 4u));    /* 0x00B3CE move.l $4(a0),-(a7) */
    push_long(m, r, 0x0000B3D8u);              /* 0x00B3D2 jsr 0x01B4F0 */
    if (Bb_01B4F0(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x00B3D8 adda.w #$4,a7 */
    wr16(m, a5 + 0x49Cu, 0x0708u);             /* 0x00B3DC */
    wr16(m, a5 + 0x49Eu, 0x0708u);             /* 0x00B3E2 */
    push_word(m, r, 0x0001u);                  /* 0x00B3E8 move.w #$1,-(a7) */
    return 0;                                  /* capture post = 0x00B3EC */
}
