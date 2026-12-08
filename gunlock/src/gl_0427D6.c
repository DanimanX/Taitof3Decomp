/* ROM 0x0427D6: emit the trail/shadow segments of an object: D7+1 points at
   A4+0x90/A4+0x94 steps from the projected origin, plus one for the drift at A4+0x88. */
#include "gl_auto.h"

int Gl_0427D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0427D6 move.l $8(a4),d0 ; 0x0427DA move.l $c(a4),d1 ; 0x0427DE jsr $258d8.l */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    push_long(m, r, 0x000427E4u);
    Gl_0258D8(m, r);
    /* 0x0427E4 move.w $72(a4),d7 ; 0x0427E8 bmi.b $42844 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | rd16(m, a4 + 0x72u);
    if ((int16_t)(uint16_t)r->d[7] < 0) {
        r->a[7] += 4u;                                          /* 0x042844 rts */
        return 0;
    }
    /* 0x0427EA move.l d0,d4 ; 0x0427EC move.l d1,d5 */
    r->d[4] = r->d[0];
    r->d[5] = r->d[1];
    /* 0x0427EE move.l $80(a4),d2 ; 0x0427F2 move.l $84(a4),d3 */
    r->d[2] = rd32(m, a4 + 0x80u);
    r->d[3] = rd32(m, a4 + 0x84u);
    /* 0x0427F6 clr.l $90(a4) ; 0x0427FA clr.l $94(a4) */
    wr32(m, a4 + 0x90u, 0u);
    wr32(m, a4 + 0x94u, 0u);

    for (;;) {
        /* 0x0427FE add.l d2,$90(a4) ; 0x042802 add.l d3,$94(a4) */
        wr32(m, a4 + 0x90u, rd32(m, a4 + 0x90u) + r->d[2]);
        wr32(m, a4 + 0x94u, rd32(m, a4 + 0x94u) + r->d[3]);
        /* 0x042806 move.l $90(a4),d0 ; 0x04280A move.l $94(a4),d1 */
        r->d[0] = rd32(m, a4 + 0x90u);
        r->d[1] = rd32(m, a4 + 0x94u);
        /* 0x04280E clr.b d0 ; 0x042810 clr.b d1 */
        r->d[0] &= 0xFFFFFF00u;
        r->d[1] &= 0xFFFFFF00u;
        /* 0x042812 add.l d4,d0 ; 0x042814 add.l d5,d1 */
        r->d[0] += r->d[4];
        r->d[1] += r->d[5];
        /* 0x042816 jsr $258d8.l */
        push_long(m, r, 0x0004281Cu);
        Gl_0258D8(m, r);
        /* 0x04281C dbra d7,$427fe */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 1u);
        if ((uint16_t)r->d[7] == 0xFFFFu) {
            break;
        }
    }

    /* 0x042820 tst.w $9a(a4) ; 0x042824 beq.b $42844 */
    if (rd16(m, a4 + 0x9Au) == 0u) {
        r->a[7] += 4u;                                          /* 0x042844 rts */
        return 0;
    }
    /* 0x042826 move.l $88(a4),d0 ; 0x04282A move.l $8c(a4),d1 */
    r->d[0] = rd32(m, a4 + 0x88u);
    r->d[1] = rd32(m, a4 + 0x8Cu);
    /* 0x04282E add.l $90(a4),d0 ; 0x042832 add.l $94(a4),d1 */
    r->d[0] += rd32(m, a4 + 0x90u);
    r->d[1] += rd32(m, a4 + 0x94u);
    /* 0x042836 clr.b d0 ; 0x042838 clr.b d1 */
    r->d[0] &= 0xFFFFFF00u;
    r->d[1] &= 0xFFFFFF00u;
    /* 0x04283A add.l d4,d0 ; 0x04283C add.l d5,d1 */
    r->d[0] += r->d[4];
    r->d[1] += r->d[5];
    /* 0x04283E jsr $258d8.l */
    push_long(m, r, 0x00042844u);
    Gl_0258D8(m, r);

    r->a[7] += 4u;                                              /* 0x042844 rts */
    return 0;
}
