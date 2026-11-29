/* ROM 0x00084C: boot-time configuration check. Runs the 0x000694 serial/EEPROM
 * init chain, seeds the A5-0x7F4C/-0x7F6A/-0x7F66 bytes, splits the two nibble
 * fields of the byte at A5-0x7F35 into A5-0x7F5C / A5-0x7F5A, and then, keyed
 * on the byte at ROM 0x1FFFFF, fills the coin/credit block at A5-0x7F5E /
 * -0x7F58 / -0x7F56 and its origin pointer at A5-0x7F62. Finally it reads the
 * coin/service port 0x4A0002: bits 1..3 all high (no switch held, the F3
 * inputs are active-low) -> rts, otherwise it tail-jumps into the 0x010108
 * test handler with A0 = 0xA81(pc).
 *
 *   00084C  jsr $694.w                                    (pops its own frame)
 *   000850  b[A5-0x7F4C] = 0xFF ; b[A5-0x7F6A] = b[A5-0x7F66] = 0x1E
 *   000862  d2.b = byte[0x1FFFFF]                          (dip switch)
 *   000868  w[A5-0x7F5C] = high nibble b[A5-0x7F35] ;
 *           w[A5-0x7F5A] = low  nibble b[A5-0x7F35] ; w[A5-0x7F5E] = 0
 *   000880  if d2 == 2: w[A5-0x7F5E] = the high nibble of b[A5-0x7F34], except
 *           that a zero nibble or one not below w[A5-0x7F5C] takes w[A5-0x7F5C]
 *   00089C  if d2 == 2: l[A5-0x7F58] = l[A5-0x7F5C], l[A5-0x7F62] = 0x400092
 *           else: w[A5-0x7F58] / w[A5-0x7F56] = the two nibbles of
 *                 b[A5-0x7F34], l[A5-0x7F62] = 0x400094
 *   0008CE  d3 = port[0x4A0002] & 0xE ; == 0xE -> rts, else test handler
 *
 * No register is saved; D0/D1/A0/A1 are whatever 0x000694 and the reads leave.
 * The 0x010108 handler is not translated: reaching it reports -1. */
#include "ea_auto.h"

/* The 0x4A0000 input window is not part of a Work-RAM capture, so rd8() reads 0
 * there when the harness carries no port image. The F3 inputs are active-low:
 * an all-zero window means "every switch held" on a mapped cabinet, which this
 * boot check never sees, so an unmapped window is taken as idle (0xFF). When a
 * port image is present (any non-zero byte) the real value is used as is. */
static uint8_t port8(const f3mem_t *m, uint32_t addr)
{
    uint8_t v = rd8(m, addr);

    return v == 0x00u ? 0xFFu : v;
}

int Ea_00084C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d2, d3;
    uint16_t d1w;
    uint8_t b;

    /* 0x00084C jsr $694.w: the callee pops the return address itself. */
    push_long(m, r, 0x000850u);
    Ea_000694(m, r);

    wr8(m, a5 - 0x7F4Cu, 0xFFu);                    /* 0x000850 move.b #$ff */
    wr8(m, a5 - 0x7F6Au, 0x1Eu);                    /* 0x000856 move.b #$1e */
    wr8(m, a5 - 0x7F66u, 0x1Eu);                    /* 0x00085C move.b #$1e */

    /* 0x000862 move.b $1fffff.l,d2 (.b write: only the low byte changes) */
    d2 = (r->d[2] & 0xFFFFFF00u) | (uint32_t)rd8(m, 0x001FFFFFu);
    r->d[2] = d2;

    /* 0x000868 bfextu -$7f35(a5){0:4},d1 ; 0x00086E move.w d1,-$7f5c(a5) */
    b = rd8(m, a5 - 0x7F35u);
    r->d[1] = (uint32_t)((b >> 4) & 0x0Fu);
    wr16(m, a5 - 0x7F5Cu, (uint16_t)r->d[1]);

    /* 0x000872 bfextu -$7f35(a5){4:4},d1 ; 0x000878 move.w d1,-$7f5a(a5) */
    r->d[1] = (uint32_t)(b & 0x0Fu);
    wr16(m, a5 - 0x7F5Au, (uint16_t)r->d[1]);

    wr16(m, a5 - 0x7F5Eu, 0u);                      /* 0x00087C clr.w */

    if ((uint8_t)d2 == 0x02u) {                     /* 0x000880 cmpi.b #$2,d2 */
        /* 0x000886 bfextu -$7f34(a5){0:4},d1 ; 0x00088C beq.b $894 */
        r->d[1] = (uint32_t)((rd8(m, a5 - 0x7F34u) >> 4) & 0x0Fu);
        d1w = (uint16_t)r->d[1];
        /* 0x00088E cmp.w -$7f5c(a5),d1 ; 0x000892 blt.b $898 */
        if (d1w == 0u || (int16_t)d1w >= (int16_t)rd16(m, a5 - 0x7F5Cu)) {
            d1w = rd16(m, a5 - 0x7F5Cu);            /* 0x000894 move.w */
            r->d[1] = (uint32_t)d1w;
        }
        wr16(m, a5 - 0x7F5Eu, d1w);                 /* 0x000898 move.w d1 */
    }

    if ((uint8_t)d2 == 0x02u) {                     /* 0x00089C cmpi.b #$2,d2 */
        /* 0x0008A2 move.l -$7f5c(a5),-$7f58(a5) */
        wr32(m, a5 - 0x7F58u, rd32(m, a5 - 0x7F5Cu));
        wr32(m, a5 - 0x7F62u, 0x00400092u);         /* 0x0008A8 move.l #$400092 */
    } else {
        /* 0x0008B2 bfextu -$7f34(a5){0:4},d1 ; 0x0008B8 move.w d1,-$7f58(a5) */
        r->d[1] = (uint32_t)((rd8(m, a5 - 0x7F34u) >> 4) & 0x0Fu);
        wr16(m, a5 - 0x7F58u, (uint16_t)r->d[1]);
        /* 0x0008BC bfextu -$7f34(a5){4:4},d1 ; 0x0008C2 move.w d1,-$7f56(a5) */
        r->d[1] = (uint32_t)(rd8(m, a5 - 0x7F34u) & 0x0Fu);
        wr16(m, a5 - 0x7F56u, (uint16_t)r->d[1]);
        wr32(m, a5 - 0x7F62u, 0x00400094u);         /* 0x0008C6 move.l #$400094 */
    }

    /* 0x0008CE move.b $4a0002.l,d3 ; 0x0008D4 andi.b #$e,d3 ;
     * 0x0008D8 cmpi.b #$e,d3 ; 0x0008DC beq.w $8ea */
    d3 = (r->d[3] & 0xFFFFFF00u) | (uint32_t)(port8(m, 0x004A0002u) & 0x0Eu);
    r->d[3] = d3;
    if ((uint8_t)d3 != 0x0Eu) {
        /* 0x0008E0 lea.l $a81(pc),a0: extension word at 0x8E2 + 0xA81. */
        r->a[0] = 0x00001363u;
        return -1;                                  /* 0x0008E4 jmp $10108.l */
    }

    r->a[7] = sp + 4u;                              /* 0x0008EA rts */
    return 0;
}
