/* ROM 0x0A4C70: object "timer tick" helper: loads three 16-bit fields of the
 * object at A1 (-0x10/-0x0E/-0x0C) into D2/D1/D0, then calls 0x002CCA with
 * either the static handler at 0x0A4E52 (when the object's mode byte at
 * -0x09(A1) is non-zero) or the pointer stored at -0x14(A1) (mode zero),
 * decrements the byte countdown at -0x0A(A1) and, when it reaches 0, re-arms
 * it to $40 and flips the mode byte between 0 and 1. */
#include "gl_auto.h"

int Gl_0A4C70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], a0 = r->a[0];
    uint32_t a1;
    uint8_t  cnt;

    /* 0A4C70  movem.l d0-d2/a0,-(a7) : d0,d1,d2,a0 pushed in that order */
    r->a[7] = sp - 16u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, a0);

    a1 = r->a[1];
    r->d[0] = (uint32_t)rd16(m, a1 - 0x000Cu);      /* 0A4C74 move.w -$c(a1),d0  */
    r->d[1] = (uint32_t)rd16(m, a1 - 0x000Eu);      /* 0A4C78 move.w -$e(a1),d1  */
    r->d[2] = (uint32_t)rd16(m, a1 - 0x0010u);      /* 0A4C7C move.w -$10(a1),d2 */

    if (rd8(m, a1 - 0x0009u) == 0u) {               /* 0A4C80 cmpi.b #0,-$9(a1)  */
        /* --- 0A4CB2 branch (mode byte == 0) --- */
        r->a[0] = rd32(m, a1 - 0x0014u);            /* 0A4CB2 movea.l -$14(a1),a0 */
        push_long(m, r, 0x0A4CBCu);                 /* 0A4CB6 jsr $2cca.l        */
        Gl_002CCA(m, r);

        a1 = r->a[1];                               /* 0A4CBC subq.b #1,-$a(a1)  */
        cnt = (uint8_t)(rd8(m, a1 - 0x000Au) - 1u);
        wr8(m, a1 - 0x000Au, cnt);
        if (cnt == 0u) {                            /* 0A4CC0 beq.w $a4cc8       */
            wr8(m, a1 - 0x0009u, 1u);               /* 0A4CC8 move.b #1,-$9(a1)  */
            wr8(m, a1 - 0x000Au, 0x40u);            /* 0A4CCE move.b #$40,-$a(a1)*/
        }
        /* 0A4CC4 bra.w $a4cd4 -> epilogue */
    } else {
        /* --- 0A4C8A fall-through (mode byte != 0) --- */
        r->a[0] = 0x0A4E52u;                        /* 0A4C8A lea.l $a4e52.l,a0  */
        push_long(m, r, 0x0A4C96u);                 /* 0A4C90 jsr $2cca.l        */
        Gl_002CCA(m, r);

        a1 = r->a[1];                               /* 0A4C96 subq.b #1,-$a(a1)  */
        cnt = (uint8_t)(rd8(m, a1 - 0x000Au) - 1u);
        wr8(m, a1 - 0x000Au, cnt);
        if (cnt == 0u) {                            /* 0A4C9A beq.w $a4ca2       */
            wr8(m, a1 - 0x0009u, 0u);               /* 0A4CA2 move.b #0,-$9(a1)  */
            wr8(m, a1 - 0x000Au, 0x40u);            /* 0A4CA8 move.b #$40,-$a(a1)*/
        }
        /* 0A4CAE bra.w $a4cd4 -> epilogue */
    }

    /* 0A4CD4  movem.l (a7)+,d0-d2/a0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                              /* 0A4CD8 rts pops the PC    */
    return 0;
}
