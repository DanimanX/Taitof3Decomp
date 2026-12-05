/* ROM 0x0A4EA0: init task body: reset the bubble block tables (0x0A4F2C),
 * place the intro text lists (0x0A5424), build the three line windows
 * (0x0A5380), clear the text row through 0x01C87E and then yield for six
 * frames (Line-A 0xA010 with argument 6, 0x0A4EB6).
 *
 *   0A4EA0  bsr.w $a4f2c
 *   0A4EA4  bsr.w $a5424
 *   0A4EA8  bsr.w $a5380
 *   0A4EAC  jsr $1c87e.l
 *   0A4EB2  move.w #$6,-(a7)
 *   0A4EB6  dc.w $a010
 *   0A4EBA  addq.l #$2,a7
 *   0A4EBC  move.w #$4b0,d7 ; bsr.w $a4fee ... (the 0x4B0-frame main loop)
 *
 * PREFIX ONLY: the 0x0A5424 body stops at the Line-A 0xA010 yield inside
 * 0x09B97E (ROM 0x09B9F0), which is where the capture's post state is taken;
 * everything from 0x0A4EA8 (the 0x0A5380 line windows and the 0x0A4EBC main
 * loop) has no capture yet. */
#include "bb_auto.h"

/* ROM 0x0A5424: reset the tile-slot map and place the two intro text lists
 * (see bb_0A5424.c; stops at the 0xA010 yield inside 0x09B97E). */
static int sub_0A5424(const f3mem_t *m, f3regs_t *r)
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
     * there. */
    return 0;
}

int Bb_0A4EA0(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000A4EA4u);              /* 0x0A4EA0 bsr.w $a4f2c */
    if (Bb_0A4F2C(m, r) < 0)
        return -1;

    push_long(m, r, 0x000A4EA8u);              /* 0x0A4EA4 bsr.w $a5424 */
    if (sub_0A5424(m, r) < 0)
        return -1;

    /* 0x0A4EA8 bsr.w $a5380 .. 0x0A4EBA (no capture reaches it yet, not
     * counted): on the captured path the 0x0A5424 call above is suspended at
     * its 0xA010 yield and the post state is taken there. */
    return 0;
}
