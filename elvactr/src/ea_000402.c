/* ROM 0x000402: serialise the 16-bit argument at SP+4 onto the sound latch
 * (A5-0x7F36 shadow byte -> 0x4A0013, three bytes per bit: clear bit0 / set
 * bit0 / clear bit1 / set bit1 pairs), 10 bits, MSB-first-ish via 10x lsr.w.
 *
 *   000402  lea.l  -$7F36(A5),A0      ; A0 = 0x4000CA (sound shadow byte)
 *   000406  lea.l  0x4A0013.l,A1      ; A1 = sound latch
 *   00040C  move.w 4(A7),D0           ; low word = arg
 *   000410  moveq  #9,D1              ; full 32-bit D1 = 0x00000009
 *   000412  lsr.w  #1,D0              ; carry = old bit0
 *   000414  bcs.b  00041E             ; bit set -> bset.b, else bclr.b
 *   000416  bclr.b #0,(A0) ; 00041A move.b (A0),(A1) ; bra 000424
 *   00041E  bset.b #0,(A0) ; 000422 move.b (A0),(A1)
 *   000424  bclr.b #1,(A0) ; 000428 move.b (A0),(A1)
 *   00042A  bset.b #1,(A0) ; 00042E move.b (A0),(A1)
 *   000430  dbra   D1,000412          ; 10 iterations, D1 ends 0xFFFF
 *   000434  rts
 *
 * D0 keeps its high word; A0/A1 are left as loaded; D1 winds down to 0xFFFF. */
#include "ea_auto.h"

int Ea_000402(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t a0, a1;
    uint16_t w;
    int i;

    a0 = r->a[5] - 0x7F36u;                         /* 0x000402 lea.l -$7F36(A5),A0 */
    a1 = 0x004A0013u;                               /* 0x000406 lea.l 0x4A0013.l,A1 */
    w  = rd16(m, sp + 4u);                          /* 0x00040C move.w 4(A7),D0 */

    for (i = 0; i < 10; i++) {                      /* 0x000410 moveq #9,D1 / 0x000430 dbra */
        uint8_t b;
        int carry = (w & 0x0001u) != 0u;

        w = (uint16_t)(w >> 1);                     /* 0x000412 lsr.w #1,D0 */
        b = rd8(m, a0);
        if (carry) {
            wr8(m, a0, (uint8_t)(b | 0x01u));       /* 0x00041E bset.b #0,(A0) */
        } else {
            wr8(m, a0, (uint8_t)(b & ~0x01u));      /* 0x000416 bclr.b #0,(A0) */
        }
        wr8(m, a1, rd8(m, a0));                     /* 0x000422 / 0x00041A move.b (A0),(A1) */

        wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x02u)); /* 0x000424 bclr.b #1,(A0) */
        wr8(m, a1, rd8(m, a0));                     /* 0x000428 move.b (A0),(A1) */

        wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x02u));  /* 0x00042A bset.b #1,(A0) */
        wr8(m, a1, rd8(m, a0));                     /* 0x00042E move.b (A0),(A1) */
    }

    r->d[0] = (d0 & 0xFFFF0000u) | (uint32_t)w;     /* low word only, .w ops */
    r->d[1] = 0x0000FFFFu;                          /* dbra leaves low word -1 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                              /* 0x000434 rts pops the PC */
    return 0;
}
