/* ROM 0x06FC8E: D0.w = sine * -1 of the 256-step angle D0.b, one block per quadrant, from the 64-word quarter table at 0x06FCE8. */
#include "kk_auto.h"

int Kk_06FC8E(const f3mem_t *m, f3regs_t *r)
{
    if ((uint8_t)r->d[0] >= 0xC0u) goto L_06FCD6;                   /* 0x06FC8E..0x06FC92 cmpi.b #$c0, d0 ; bcc.b $6fcd6 */
    if ((uint8_t)r->d[0] >= 0x80u) goto L_06FCC6;                   /* 0x06FC94..0x06FC98 cmpi.b #$80, d0 ; bcc.b $6fcc6 */
    if ((uint8_t)r->d[0] >= 0x40u) goto L_06FCB2;                   /* 0x06FC9A..0x06FC9E cmpi.b #$40, d0 ; bcc.b $6fcb2 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x003Fu)); /* 0x06FCA0 andi.w #$3f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x06FCA4 add.w d0, d0 */
    r->a[0] = 0x0006FCE8u;                                          /* 0x06FCA6 lea.l $6fce8(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x06FCAA move.w (a0, d0.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0])); /* 0x06FCAE neg.w d0 */
    r->a[7] += 4u; return 0;                                        /* 0x06FCB0 rts */
L_06FCB2:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x003Fu)); /* 0x06FCB2 andi.w #$3f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x06FCB6 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0])); /* 0x06FCB8 neg.w d0 */
    r->a[0] = 0x0006FD68u;                                          /* 0x06FCBA lea.l $6fd68(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x06FCBE move.w (a0, d0.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0])); /* 0x06FCC2 neg.w d0 */
    r->a[7] += 4u; return 0;                                        /* 0x06FCC4 rts */
L_06FCC6:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x003Fu)); /* 0x06FCC6 andi.w #$3f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x06FCCA add.w d0, d0 */
    r->a[0] = 0x0006FCE8u;                                          /* 0x06FCCC lea.l $6fce8(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x06FCD0 move.w (a0, d0.w), d0 */
    r->a[7] += 4u; return 0;                                        /* 0x06FCD4 rts */
L_06FCD6:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x003Fu)); /* 0x06FCD6 andi.w #$3f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x06FCDA add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0])); /* 0x06FCDC neg.w d0 */
    r->a[0] = 0x0006FD68u;                                          /* 0x06FCDE lea.l $6fd68(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x06FCE2 move.w (a0, d0.w), d0 */
    r->a[7] += 4u; return 0;                                        /* 0x06FCE6 rts */
}
