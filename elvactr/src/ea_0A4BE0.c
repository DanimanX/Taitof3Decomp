/* ROM 0x0A4BE0: the hour/half-hour chime of the "REST TIME" countdown. The
 * tick word at A5-0x60F6 is compared against the seven hour marks (0x118,
 * 0x244, 0x370, 0x49C, 0x5C8, 0x6F4, 0xDFC) and the six half-hour marks
 * (0xF0, 0x21C, 0x348, 0x474, 0x5A0, 0x6CC); a match on the hours queues
 * sound id 0x63, a match on the halves (or a 32-bit counter at A5-0x60F8 of
 * exactly 0xDD4) queues sound id 0xA3 through 0x002F3A. Every register is
 * preserved (0x2F3A saves D0-D2/A0-A2 itself).
 *
 *   0A4BE0  cmpi.w #$118/$244/$370/$49c/$5c8/$6f4/$dfc, A5-0x60F6 -> 0x0A4C18
 *   0A4C18  move.w #$63,-(SP) ; jsr 0x2F3A ; lea 2(SP),SP
 *   0A4C26  cmpi.w #$f0/$21c/$348/$474/$5a0/$6cc, A5-0x60F6 -> 0x0A4C60
 *   0A4C56  cmpi.l #$dd4, A5-0x60F8 -> 0x0A4C60
 *   0A4C60  move.w #$a3,-(SP) ; jsr 0x2F3A ; lea 2(SP),SP
 *   0A4C6E  rts */
#include "ea_auto.h"

int Ea_0A4BE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t v;
    int hit;

    v = rd16(m, a5 - 0x60F6u);                     /* 0x0A4BE0..0x0A4C16 */
    hit = v == 0x0118u || v == 0x0244u || v == 0x0370u || v == 0x049Cu ||
          v == 0x05C8u || v == 0x06F4u || v == 0x0DFCu;
    if (hit) {
        push_word(m, r, 0x0063u);                  /* 0x0A4C18 move.w #$63,-(SP) */
        push_long(m, r, 0x000A4C22u);              /* 0x0A4C1C jsr $2f3a.l */
        (void)Ea_002F3A(m, r);
        r->a[7] += 2u;                             /* 0x0A4C22 lea 2(a7),a7 */
    }

    v = rd16(m, a5 - 0x60F6u);                     /* 0x0A4C26..0x0A4C54 */
    hit = v == 0x00F0u || v == 0x021Cu || v == 0x0348u || v == 0x0474u ||
          v == 0x05A0u || v == 0x06CCu;
    if (!hit)
        hit = rd32(m, a5 - 0x60F8u) == 0x00000DD4u; /* 0x0A4C56 cmpi.l */
    if (hit) {
        push_word(m, r, 0x00A3u);                  /* 0x0A4C60 move.w #$a3,-(SP) */
        push_long(m, r, 0x000A4C6Au);              /* 0x0A4C64 jsr $2f3a.l */
        (void)Ea_002F3A(m, r);
        r->a[7] += 2u;                             /* 0x0A4C6A lea 2(a7),a7 */
    }

    r->a[7] += 4u;                                 /* 0x0A4C6E rts */
    return 0;
}
