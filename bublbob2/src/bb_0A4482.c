/* ROM 0x0A4482: pop one queued text item and draw it. D3 counts the items of
 * this frame: while the pending count A5+0x68E8 is zero, take the blob at the
 * cursor A5+0x68EC (a 0 head long means "skip +4"), draw its first long as a
 * 0x98-byte text block at 0x616B24 through 0x01B434, and store the item's
 * second long back into the count; otherwise just decrement the count. Then
 * yield one frame (Line-A 0xA010) and loop on DBRA D3. The captured segment
 * stops at that yield; the movem restore after the DBRA loop (0x0A44D0) is
 * never reached by a capture. */
#include "bb_auto.h"

int Bb_0A4482(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], a4 = r->a[4];
    uint32_t d;

    r->a[7] = sp - 20u;                        /* 0x0A4482 movem.l d0-d3/a4,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d3);
    wr32(m, r->a[7] + 16u, a4);

    if (rd32(m, a5 + 0x68E8u) == 0u) {         /* 0x0A4486 tst.l ; 0x0A448A bne */
        a4 = rd32(m, a5 + 0x68ECu);            /* 0x0A448C movea.l $68ec(a5),a4 */
        if (rd32(m, a4) == 0u) {               /* 0x0A4490 tst.l (a4) ; bne */
            d0 = rd32(m, a4 + 4u);             /* 0x0A4494 move.l $4(a4),d0 */
            a4 += d0;                          /* 0x0A4498 adda.l d0,a4 */
        }
        d = rd32(m, a4);                       /* 0x0A449A move.l (a4)+,d0 */
        a4 += 4u;
        r->d[0] = d;
        wr32(m, a5 + 0x68E8u, rd32(m, a4));    /* 0x0A449C move.l (a4)+,$68e8(a5) */
        a4 += 4u;
        wr32(m, a5 + 0x68ECu, a4);             /* 0x0A44A0 move.l a4,$68ec(a5) */
        r->a[4] = a4;
        push_long(m, r, d);                    /* 0x0A44A4 move.l d0,-(a7) */
        push_word(m, r, 0x0098u);              /* 0x0A44A6 move.w #$98,-(a7) */
        push_long(m, r, 0x00616B24u);          /* 0x0A44AA move.l #$616b24,-(a7) */
        push_long(m, r, 0x000A44B6u);          /* 0x0A44B0 jsr 0x01B434 */
        Bb_01B434_copy(m, r);
        r->a[7] += 10u;                        /* 0x0A44B6 lea.l $a(a7),a7 */
    }
    wr32(m, a5 + 0x68E8u, rd32(m, a5 + 0x68E8u) - 1u); /* 0x0A44BA subi.l #1,$68e8(a5) */
    push_word(m, r, 1u);                       /* 0x0A44C2 move.w #$1,-(a7) */
    /* 0x0A44C6 dc.w $a010 -> 0x0E9716: the task yields for one frame; the
     * capture's post state is taken at this instruction, so the draft stops
     * here with A7 as the ROM has it (0x0A44CC DBRA D3 is reached on the
     * next frame only). */
    r->a[7] += 0u;
    return 0;
}
