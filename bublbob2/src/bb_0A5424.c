/* ROM 0x0A5424: reset the tile-slot map and place the two intro text lists.
 *
 *   0A5424  jsr $9b918.l                         (clear A5+0x23BC / A5+0x22BC)
 *   0A542A  pea.l $a5908(pc) ; pea.l $0.w ; move.w #$2,-(a7) ; jsr $9b942.l
 *   0A543C  adda.w #$a,a7
 *   0A5440  lea.l $23bc(a5),a4
 *   0A5444  move.b $11(a4),$6978(a5) ; move.b $15(a4),$6979(a5)
 *   0A5450  move.b $0(a4),$697a(a5)  ; move.b $16(a4),$697b(a5)
 *   0A545C  jsr $9b918.l ; pea.l $a5912(pc) ; pea.l $0.w ; move.w #$3,-(a7)
 *   0A546E  jsr $9b942.l
 *   0A5474  adda.w #$a,a7
 *   0A5478  move.w #$1,-(a7) ; dc.w $a010      (task yield, one frame)
 *   0A5480  adda.w #$2,a7 ; lea.l -$6b38(a5),a2 ; lea.l $23bc(a5),a4
 *   0A548A  move.b $17(a4),$e(a2) ; move.b $18(a4),$2e(a2)
 *   0A5496  move.b $18(a4),$4e(a2) ; move.b $17(a4),$6e(a2)
 *   0A54A2  rts
 *
 * PREFIX ONLY: the first 0x09B942 call (0x0A5436) ends at the Line-A 0xA010
 * yield inside 0x09B97E (ROM 0x09B9F0), which is where the capture's post
 * state is taken; the code after 0x0A543C has no capture yet. */
#include "bb_auto.h"

int Bb_0A5424(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000A542Au);              /* 0x0A5424 jsr $9b918.l */
    if (Bb_09B918(m, r) < 0)
        return -1;

    push_long(m, r, 0x000A5908u);              /* 0x0A542A pea.l $a5908(pc) */
    push_long(m, r, 0x00000000u);              /* 0x0A542E pea.l $0.w */
    push_word(m, r, 0x0002u);                  /* 0x0A5432 move.w #$2,-(a7) */
    push_long(m, r, 0x000A543Cu);              /* 0x0A5436 jsr $9b942.l */
    if (Bb_09B942(m, r) < 0)
        return -1;

    /* 0x0A543C adda.w #$a,a7: on the captured path the 0x09B942 call is
     * suspended at its 0xA010 yield (0x09B9F0) and the post state is taken
     * there. 0x0A543C..0x0A54A2 (no capture reaches it yet, not counted). */
    return 0;
}
