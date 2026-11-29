/* ROM 0x0C2416: one frame of the actor at A4 -- runs the 0x0C25A6 pass, clears
 * the A4+0x846 word, counts the A4+0x70 timer down, and while the A4+0x80 state
 * word and the script-record flags allow, reloads 0x82C/0x82E from the record,
 * picks the frame word out of the record's long table and emits it through
 * 0x0BDE8C/0x002F3A (plus the 0x0034A0 variant when the +0x30 flag is set);
 * finally copies A4+0x80 into A4+0x830. */
#include "ea_auto.h"

/* bftst {offset:1}: one bit, counted from the MSB of the first byte. */
static int s_bit1(const f3mem_t *m, uint32_t address, int32_t offset)
{
    unsigned bit = (unsigned)offset & 7u;
    uint8_t b = rd8(m, address + (uint32_t)((offset - (int32_t)bit) / 8));

    return (int)((b >> (7u - bit)) & 1u);
}

int Ea_0C2416(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t d0, d1, d2, a1, v;
    int32_t idx;

    /* 0x0C2416 bsr.w 0x0C25A6 */
    push_long(m, r, 0x0C241Au);
    Ea_0C25A6(m, r);

    /* 0x0C241A clr.w 0x846(a4) */
    wr16(m, r->a[4] + 0x846u, 0u);

    /* 0x0C241E tst.w 0x70(a4) ; bmi 0x0C2428 ; 0x0C2424 subq.w #1,0x70(a4) */
    v = rd16(m, r->a[4] + 0x70u);
    if ((int16_t)v >= 0)
        wr16(m, r->a[4] + 0x70u, (uint16_t)(v - 1u));

    /* 0x0C2428 tst.w 0x80(a4) ; beq.w 0x0C24CC */
    if ((int16_t)rd16(m, r->a[4] + 0x80u) == 0)
        goto L_24CC;

    /* 0x0C2430 bftst ([[0x9C,a4]],0x20){9:1} ; beq.w 0x0C24CC */
    if (s_bit1(m, rd32(m, r->a[4] + 0x9Cu) + 0x20u, 9) == 0)
        goto L_24CC;

    /* 0x0C243E tst.w ([[0x9C,a4]],0x2E) ; bpl.b 0x0C2462 */
    if ((int16_t)rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x2Eu) >= 0)
        goto L_2462;

    /* 0x0C2448 tst.w 0x70(a4) ; bmi.w 0x0C24CC */
    if ((int16_t)rd16(m, r->a[4] + 0x70u) < 0)
        goto L_24CC;

    /* 0x0C2450 move.w 0xBA(a4),0x82C(a4) */
    wr16(m, r->a[4] + 0x82Cu, rd16(m, r->a[4] + 0xBAu));
    /* 0x0C2456 move.w 0xBE(a4),0x82E(a4) */
    wr16(m, r->a[4] + 0x82Eu, rd16(m, r->a[4] + 0xBEu));
    /* 0x0C245C move.w #0xFFFF,0x70(a4) */
    wr16(m, r->a[4] + 0x70u, 0xFFFFu);

L_2462:
    /* 0x0C2462 movea.l ([[0x9C,a4]],0x2A),a1 */
    a1 = rd32(m, rd32(m, r->a[4] + 0x9Cu) + 0x2Au);
    /* 0x0C246A move.w (a1)+,d1 */
    d1 = set_word(r->d[1], rd16(m, a1));
    r->d[1] = d1;
    a1 += 2u;
    r->a[1] = a1;
    /* 0x0C246C beq.b 0x0C2484 */
    if ((d1 & 0xFFFFu) == 0u)
        goto L_2484;

    /* 0x0C246E move.w -0x785E(a5),d0 */
    d0 = set_word(r->d[0], rd16(m, F3_A5 - 0x785Eu));
    /* 0x0C2472 rol.w #8,d0 */
    v = d0 & 0xFFFFu;
    d0 = set_word(d0, (uint16_t)((v << 8) | (v >> 8)));
    /* 0x0C2474 mulu.w d1,d0 */
    d0 = (uint32_t)(d0 & 0xFFFFu) * (uint32_t)(d1 & 0xFFFFu);
    /* 0x0C2476 swap d0 */
    d0 = (d0 << 16) | (d0 >> 16);
    /* 0x0C2478 lsl.w #3,d0 */
    d0 = set_word(d0, (uint16_t)((d0 & 0xFFFFu) << 3));
    r->d[0] = d0;

    /* 0x0C247A tst.l (a1,d0.w) ; 0x0C247E ble.w 0x0C24CC */
    idx = (int32_t)(int16_t)(d0 & 0xFFFFu);
    v = rd32(m, a1 + (uint32_t)idx);
    if ((int32_t)v <= 0)
        goto L_24CC;

    /* 0x0C2482 adda.w d0,a1 */
    a1 += (uint32_t)idx;
    r->a[1] = a1;

L_2484:
    /* 0x0C2484 move.w 0x4(a4),d0 */
    d0 = set_word(r->d[0], rd16(m, r->a[4] + 0x4u));
    r->d[0] = d0;
    /* 0x0C2488 movea.l (a1,d0.w*4),a1 */
    idx = (int32_t)(int16_t)(d0 & 0xFFFFu);
    a1 = rd32(m, r->a[1] + (uint32_t)(idx * 4));
    r->a[1] = a1;
    /* 0x0C248C move.w 0x82E(a4),d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x82Eu));
    /* 0x0C2490 move.w 0x82C(a4),d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x82Cu));

    /* 0x0C2494 jsr 0x0BDE8C */
    push_long(m, r, 0x0C249Au);
    Ea_0BDE8C(m, r);

    /* 0x0C249A move.w (a1,d0.w*2),d3 */
    idx = (int32_t)(int16_t)(r->d[0] & 0xFFFFu);
    r->d[3] = set_word(r->d[3], rd16(m, r->a[1] + (uint32_t)(idx * 2)));

    /* 0x0C249E move.w 0x82C(a4),d2 */
    d2 = set_word(r->d[2], rd16(m, r->a[4] + 0x82Cu));
    /* 0x0C24A2 sub.w 0x1BC8(a5),d2 */
    d2 = set_word(d2, (uint16_t)((d2 & 0xFFFFu) - rd16(m, F3_A5 + 0x1BC8u)));
    /* 0x0C24A6 subi.w #0xA0,d2 */
    d2 = set_word(d2, (uint16_t)((d2 & 0xFFFFu) - 0xA0u));
    /* 0x0C24AA asr.w #1,d2 */
    d2 = set_word(d2, (uint16_t)((int16_t)(d2 & 0xFFFFu) >> 1));
    r->d[2] = d2;

    /* 0x0C24AC move.w d3,-(a7) ; 0x0C24AE jsr 0x002F3A ; 0x0C24B4 addq.l #2,a7 */
    push_word(m, r, (uint16_t)(r->d[3] & 0xFFFFu));
    push_long(m, r, 0x0C24B4u);
    Ea_002F3A(m, r);
    r->a[7] += 2u;

    /* 0x0C24B6 tst.w ([[0x9C,a4]],0x30) ; bpl.b 0x0C24CC */
    if ((int16_t)rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x30u) >= 0)
        goto L_24CC;

    /* 0x0C24C0 move.w d2,-(a7) ; 0x0C24C2 move.w d3,-(a7) */
    push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu));
    push_word(m, r, (uint16_t)(r->d[3] & 0xFFFFu));
    /* 0x0C24C4 jsr 0x0034A0 ; 0x0C24CA addq.l #4,a7 */
    push_long(m, r, 0x0C24CAu);
    Ea_0034A0(m, r);
    r->a[7] += 4u;

L_24CC:
    /* 0x0C24CC move.w 0x80(a4),0x830(a4) */
    wr16(m, r->a[4] + 0x830u, rd16(m, r->a[4] + 0x80u));

    /* 0x0C24D2 rts */
    r->a[7] = sp + 4u;
    return 0;
}
