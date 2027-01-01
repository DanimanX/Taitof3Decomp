/* ROM 0x08E068: title/attract loop yielding with trap #5, running objects (Pb_08A4E2), drawing 4 logo/copyright sprites (Pb_002A70), and polling secret input (Pb_08E274) when D6.b == 0 for D7+1 frames. */
#include "pb_auto.h"

int Pb_08E068(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x08E068u: goto L_08E068;
    case 0x08E06Au: goto L_08E06A;
    default: return -1;
    }

L_08E068:
    {
        uint32_t sp = r->a[7];                      /* 0x08E068 trap #$5 */
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x0008E06Au);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    }

L_08E06A:
    push_long(m, r, 0x0008E070u);                   /* 0x08E06A jsr $8a4e2.l */
    if (Pb_08A4E2(m, r) < 0) return -1;

    r->a[0] = 0x00021438u;                          /* 0x08E070 lea.l $21438.l, a0 */
    if (rd16(m, 0x001FFFFEu) != 1u) {               /* 0x08E076..0x08E07E cmpi.w #$1, $1ffffe.l ; beq.w $8e088 */
        r->a[0] = 0x0002160Eu;                      /* 0x08E082 lea.l $2160e.l, a0 */
    }

    push_word(m, r, 0x0000u);                       /* 0x08E088 move.w #$0, -(a7) */
    push_word(m, r, 0x01A1u);                       /* 0x08E08C move.w #$1a1, -(a7) */
    push_word(m, r, 0x0010u);                       /* 0x08E090 move.w #$10, -(a7) */
    push_word(m, r, 0x0030u);                       /* 0x08E094 move.w #$30, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08E098 move.w #$0, -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x08E09C move.l a0, -(a7) */
    push_long(m, r, 0x0008E0A4u);                   /* 0x08E09E jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;                                 /* 0x08E0A4 lea.l $e(a7), a7 */

    push_word(m, r, 0x0000u);                       /* 0x08E0A8 move.w #$0, -(a7) */
    push_word(m, r, 0x01A2u);                       /* 0x08E0AC move.w #$1a2, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x08E0B0 move.w #$20, -(a7) */
    push_word(m, r, 0x00B0u);                       /* 0x08E0B4 move.w #$b0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08E0B8 move.w #$0, -(a7) */
    push_long(m, r, 0x00021372u);                   /* 0x08E0BC move.l #$21372, -(a7) */
    push_long(m, r, 0x0008E0C8u);                   /* 0x08E0C2 jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;                                 /* 0x08E0C8 lea.l $e(a7), a7 */

    push_word(m, r, 0x0000u);                       /* 0x08E0CC move.w #$0, -(a7) */
    push_word(m, r, 0x01A2u);                       /* 0x08E0D0 move.w #$1a2, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x08E0D4 move.w #$20, -(a7) */
    push_word(m, r, 0x0030u);                       /* 0x08E0D8 move.w #$30, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08E0DC move.w #$0, -(a7) */
    push_long(m, r, 0x00021274u);                   /* 0x08E0E0 move.l #$21274, -(a7) */
    push_long(m, r, 0x0008E0ECu);                   /* 0x08E0E6 jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;                                 /* 0x08E0EC lea.l $e(a7), a7 */

    push_word(m, r, 0x0000u);                       /* 0x08E0F0 move.w #$0, -(a7) */
    push_word(m, r, 0x01A3u);                       /* 0x08E0F4 move.w #$1a3, -(a7) */
    push_word(m, r, 0x00A8u);                       /* 0x08E0F8 move.w #$a8, -(a7) */
    push_word(m, r, 0x0068u);                       /* 0x08E0FC move.w #$68, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08E100 move.w #$0, -(a7) */
    push_long(m, r, 0x00017E24u);                   /* 0x08E104 move.l #$17e24, -(a7) */
    push_long(m, r, 0x0008E110u);                   /* 0x08E10A jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;                                 /* 0x08E110 lea.l $e(a7), a7 */

    if ((uint8_t)r->d[6] == 0u) {                   /* 0x08E114..0x08E116 tst.b d6 ; bne.b $8e124 */
        push_long(m, r, r->d[7]);                   /* 0x08E118 movem.l d6-d7, -(a7) */
        push_long(m, r, r->d[6]);
        push_long(m, r, 0x0008E120u);               /* 0x08E11C bsr.w $8e274 */
        if (Pb_08E274(m, r) < 0) return -1;
        r->d[6] = rd32(m, r->a[7]);                 /* 0x08E120 movem.l (a7)+, d6-d7 */
        r->d[7] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
    }

    {
        uint16_t d7w = (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x08E124 dbra d7, $8e068 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w != 0xFFFFu) {
            r->pc = 0x08E068u;
            return 0;
        }
    }

    r->pc = 0x08E128u;                                /* 0x08E128 rts */
    return 0;
}
