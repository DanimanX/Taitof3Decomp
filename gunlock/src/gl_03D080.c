/* ROM 0x03D080: walks the eight 0x20-byte effect slots at A4+0x80 and, for the
 * first occupied slot whose record is behind the limit A1 = [0x40E204]+0xA0,
 * advances it: reads the record pointer (A4)+, builds the frame index from the
 * 0x2EE74 byte table, adds the slot velocity to its position, and finally
 * jumps through the 0x3D0F0 long table indexed by the signed byte in the record.
 * A6 is saved on the stack; when no slot qualifies it is popped and it returns. */
#include "gl_auto.h"

int Gl_03D080(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t a1, a2, a3;
    uint32_t d0 = r->d[0], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint32_t d6, d7;

    wr32(m, sp - 4u, r->a[6]);                    /* 0x03D080 move.l a6,-(a7) */
    a1 = rd32(m, 0x0040E204u) + 0x00A0u;          /* 0x03D082..0x03D086 */
    a2 = 0x0002EE74u;                             /* 0x03D08A lea.l $2ee74.l,a2 */
    /* 0x03D090 lea.l $35050.l,a6 — scratch base used only by the body below
     * the memory-indirect jump, so it is restored from the stack untouched. */
    d6 = rd32(m, 0x00405698u);                    /* 0x03D096 move.l -$2968(a5),d6 */
    a4 += 0x80u;                                  /* 0x03D09A lea.l $80(a4),a4 */
    d7 = 0x00000007u;                             /* 0x03D09E moveq #$7,d7 */

    for (;;) {
        if (rd32(m, a4) != 0)                     /* 0x03D0A0 tst.l (a4) ; bne */
            break;
    next:
        a4 += 0x20u;                              /* 0x03D0A4 lea.l $20(a4),a4 */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
        if ((d7 & 0xFFFFu) == 0xFFFFu) {          /* 0x03D0A8 dbra */
            r->a[4] = a4;
            r->a[1] = a1;
            r->a[2] = a2;
            r->d[6] = d6;
            r->d[7] = d7;
            r->a[6] = rd32(m, sp - 4u);           /* 0x03D0AC movea.l (a7)+,a6 */
            r->a[7] = sp + 4u;                    /* 0x03D0AE rts */
            return 0;
        }
    }

    /* 0x03D0B0 cmpa.l a1,a0 ; bls.b $3d0a4 */
    if (a0 <= a1)
        goto next;

    /* 0x03D0B4 movea.l (a4)+,a3 ; 0x03D0B6 andi.w #$c0,d5 ; 0x03D0BA add.b (a3)+,d5 */
    a3 = rd32(m, a4);
    a4 += 4u;
    d5 = (d5 & 0xFFFF0000u) | ((d5 & 0xFFFFu) & 0x00C0u);
    d5 = (d5 & 0xFFFFFF00u) | ((d5 + rd8(m, a3)) & 0xFFu);
    a3 += 1u;
    /* 0x03D0BC moveq #$0,d4 ; 0x03D0BE move.b (a3)+,d4 ; 0x03D0C0 add.w (a4)+,d4 */
    d4 = 0x00000000u;
    d4 = (d4 & 0xFFFFFF00u) | rd8(m, a3);
    a3 += 1u;
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((d4 & 0xFFFFu) + rd16(m, a4));
    a4 += 2u;
    a4 += 2u;                                     /* 0x03D0C2 addq.l #$2,a4 */
    /* 0x03D0C4 move.l (a4)+,d2 ; 0x03D0C6 add.l (a4),d2 ; 0x03D0C8 move.l d2,(a4)+ */
    d2 = rd32(m, a4);
    a4 += 4u;
    d2 += rd32(m, a4);
    wr32(m, a4, d2);
    a4 += 4u;
    /* 0x03D0CA asr.l #$8,d2 ; 0x03D0CC addi.w #$100,d2 */
    d2 = (uint32_t)((int32_t)d2 >> 8);
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) + 0x0100u);
    /* 0x03D0D0 move.b (a2,d2.w),d3 */
    d3 = (d3 & 0xFFFFFF00u) |
         rd8(m, a2 + (uint32_t)(int32_t)(int16_t)(d2 & 0xFFFFu));
    /* 0x03D0D4 move.b (a3)+,d0 ; 0x03D0D6 ext.w d0 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a3);
    a3 += 1u;
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(d0 & 0xFFu);
    /* 0x03D0D8 tst.b (a3) ; bpl.b $3d0e2 */
    if (rd8(m, a3) & 0x80u)
        wr32(m, a4 - 0x10u, 0u);                  /* 0x03D0DC clr.l -$10(a4) */
    else
        wr32(m, a4 - 0x10u, a3);                  /* 0x03D0E2 move.l a3,-$10(a4) */

    r->d[0] = d0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[4] = a4;
    /* 0x03D0E6 jmp ([$3d0f0,pc,d0.w*4]) — the 68020 memory-indirect jump reads
     * the state pointer from 0x3D0F0 + D0.w*4: 0x03D114, 0x03D156, 0x03D1D0 or
     * 0x03D23E. None of those four is translated, so stop here. */
    return -1;
}
