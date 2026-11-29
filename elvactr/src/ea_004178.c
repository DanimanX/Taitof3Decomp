/* ROM 0x004178: object script-opcode handler. It takes three words from the
 * script stream at A3 and stores them in the object's $86/$88/$8A fields,
 * then jumps into the shared epilogue at 0x41FE, which records the advanced
 * script pointer in $1C(A4) and, when bit-field {13:1} at $5E(A4) is set,
 * reloads D0 with the signed word $44(A4) and adds it to the word $B6(A4)
 * if that value is positive.
 *
 *   004178  move.w (A3)+,$86(A4)
 *   00417C  move.w (A3)+,$88(A4)
 *   004180  move.w (A3)+,$8A(A4)
 *   004184  bra.w  0x41FE
 *   0041FE  move.l A3,$1C(A4)
 *   004202  bftst  $5E(A4){13:1}
 *   004208  beq.b  0x4214
 *   00420A  move.w $44(A4),D0
 *   00420E  ble.b  0x4214
 *   004210  add.w  D0,$B6(A4)
 *   004214  rts
 *
 * A3 is left 6 bytes past its entry value, the low word of D0 holds $44(A4)
 * only on the bit-set path, and SP pops the return address; nothing else is
 * touched. */
#include "ea_auto.h"

int Ea_004178(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t v;

    /* 0x004178..0x004180: three script words into the object's $86/$88/$8A */
    wr16(m, a4 + 0x086u, rd16(m, a3));
    a3 += 2u;
    wr16(m, a4 + 0x088u, rd16(m, a3));
    a3 += 2u;
    wr16(m, a4 + 0x08Au, rd16(m, a3));
    a3 += 2u;

    /* 0x004184 bra.w 0x41FE: shared epilogue */
    /* 0x0041FE: save the script pointer just past the three consumed words */
    wr32(m, a4 + 0x01Cu, a3);

    /* 0x004202 bftst $5E(A4){13:1}. Memory bit fields are numbered from the
     * MSB of the first byte, so offset 13 is bit 2 of the byte at $5F(A4). */
    if (rd8(m, a4 + 0x05Fu) & 0x04u) {
        /* 0x00420A: a .w load keeps D0's high half */
        v = rd16(m, a4 + 0x044u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | v;
        /* 0x00420E ble.b 0x4214: signed D0 <= 0 skips the add */
        if ((int16_t)v > 0) {
            /* 0x004210 add.w D0,$B6(A4) */
            wr16(m, a4 + 0x0B6u, (uint16_t)(rd16(m, a4 + 0x0B6u) + v));
        }
    }

    r->a[3] = a3;
    r->a[7] = sp + 4u;                              /* 0x004214 rts pops the PC */
    return 0;
}
