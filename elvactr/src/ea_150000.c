/* ROM 0x150000: arm the A0 panel's exit zone. Three prefix instructions
 * (OR 0x40 into the word at A2 and step A2, OR 0x75 into D1's low byte) then
 * fall into 0x15000C: 0x150266 publishes the A4 object's window at
 * A5+0x3776..0x377C; when the A0+0x816..0x81C box sits inside that window the
 * routine stores the A4+0xBA "flip" test into A0+0x827, 1 into A0+0x826,
 * copies D3 into A0+0x5A and sets bit 0 of D0.W. The second, identical block
 * (0x150052) re-tests and returns untouched when the box is outside. */
#include "ea_auto.h"

/* Low word of a data register: .w/.b operations leave the upper half alone. */
static uint16_t w_of(uint32_t v)
{
    return (uint16_t)v;
}

int Ea_150000(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d1, d2, d4, d5;

    /* 0x150000 ori.b #$0,d0: D0 is unchanged (only the flags move). */
    /* 0x150004 ori.w #$40,(a2)+ */
    wr16(m, r->a[2], (uint16_t)(rd16(m, r->a[2]) | 0x0040u));
    r->a[2] += 2u;
    /* 0x150008 ori.b #$75,d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | ((r->d[1] | 0x75u) & 0xFFu);

    push_long(m, r, 0x150010u);                      /* 0x15000C bsr.w $150266 */
    Ea_150266(m, r);

    /* 0x150010..0x15001C */
    d1 = rd16(m, r->a[0] + 0x816u);
    d2 = rd16(m, r->a[0] + 0x818u);
    d5 = rd16(m, r->a[0] + 0x81Au);
    d4 = rd16(m, r->a[0] + 0x81Cu);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;

    if ((int16_t)d1 > (int16_t)rd16(m, a5 + 0x3778u)) /* 0x150020 cmp.w ; bgt */
        goto L_150052;
    if ((int16_t)d5 > (int16_t)rd16(m, a5 + 0x377Cu)) /* 0x150026 bgt */
        goto L_150052;
    if ((int16_t)d2 < (int16_t)rd16(m, a5 + 0x3776u)) /* 0x15002C blt */
        goto L_150052;
    if ((int16_t)d4 < (int16_t)rd16(m, a5 + 0x377Au)) /* 0x150032 blt */
        goto L_150052;

    /* 0x150038 tst.w $ba(a4) ; 0x15003C seq.b d1 */
    d1 = (uint16_t)((d1 & 0xFF00u) | ((rd16(m, a4 + 0xBAu) == 0u) ? 0x00FFu : 0x0000u));
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    wr8(m, r->a[0] + 0x827u, (uint8_t)d1);           /* 0x15003E move.b d1,$827(a0) */
    wr8(m, r->a[0] + 0x826u, 0x01u);                 /* 0x150042 move.b #$1,$826(a0) */
    wr32(m, r->a[0] + 0x5Au, r->d[3]);               /* 0x150048 move.l d3,$5a(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)(w_of(r->d[0]) | 1u)); /* 0x15004C ori.w #$1 */
    goto done;

L_150052:
    /* 0x150052..0x15005E: the same reads, then the same comparisons whose
     * "outside" target is this block's own rts. */
    d1 = rd16(m, r->a[0] + 0x816u);
    d2 = rd16(m, r->a[0] + 0x818u);
    d5 = rd16(m, r->a[0] + 0x81Au);
    d4 = rd16(m, r->a[0] + 0x81Cu);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
    if ((int16_t)d1 > (int16_t)rd16(m, a5 + 0x3778u)) /* 0x150062 bgt */
        goto done;
    if ((int16_t)d5 > (int16_t)rd16(m, a5 + 0x377Cu)) /* 0x150068 bgt */
        goto done;
    if ((int16_t)d2 < (int16_t)rd16(m, a5 + 0x3776u)) /* 0x15006E blt */
        goto done;
    if ((int16_t)d4 < (int16_t)rd16(m, a5 + 0x377Au)) /* 0x150074 blt */
        goto done;
    /* 0x15007A tst.w $ba(a4) ; 0x15007E seq.b d1 */
    d1 = (uint16_t)((d1 & 0xFF00u) | ((rd16(m, a4 + 0xBAu) == 0u) ? 0x00FFu : 0x0000u));
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    wr8(m, r->a[0] + 0x827u, (uint8_t)d1);           /* 0x150080 */
    wr8(m, r->a[0] + 0x826u, 0xFFu);                 /* 0x150084 move.b #$ff,$826(a0) */
    wr32(m, r->a[0] + 0x5Au, r->d[3]);               /* 0x15008A */
    r->d[0] = set_word(r->d[0], (uint16_t)(w_of(r->d[0]) | 1u)); /* 0x15008E ori.w #$1 */

done:
    r->a[7] += 4u;                                   /* 0x150050/0x150092 rts */
    return 0;
}
