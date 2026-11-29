/* ROM 0x167C6C: spawn "explosion/effect" variant 7 of an object.
 * The stubs 0x167C42..0x167CA8 each load D2 with a variant number and share
 * the tail at 0x167CAC; this entry hardcodes variant 7:
 *
 *   167C6C  move.w #$7,d2 ; bra.b 0x167CAC
 *   167CAC  word d2 -> +0xD4
 *   167CB0  d2.w = tbl[0x167CEC + d2.w*8]      (8-byte records: id, ?, ptr;
 *                                                 variant 7 -> 0x0024)
 *   167CB8  d0.w = +0x46 ; d1.w = +0x4A
 *   167CC0  word d0 -> A5-0x60C6 (0x401F3A) ; word d1 -> A5-0x60C4
 *   167CC8  word d2 -> A5-0x60C2 (0x401F3E) ; jsr 0x3E90
 *   167CD2  handler 0x167DBC -> +0x1C ; A0 = A4+0x34 -> +0x20 ; +0x44 = 0
 *   167CE6  jmp $3A4A.l (the object's next-state arming tail, which rts's)
 *
 * 0x3E90 (already translated) spawns the effect at the three staged words. */
#include "ea_auto.h"

int Ea_167C6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d2;

    r->d[2] = set_word(r->d[2], 7u);                   /* 0x167C6C move.w #$7,d2 */
    d2 = r->d[2];                                      /* 0x167C70 bra.b 0x167Cac */
    wr16(m, a4 + 0xD4u, (uint16_t)d2);                 /* 0x167CAC move.w d2,$d4(a4) */
    d2 = set_word(d2, rd16(m, 0x00167CECu + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 * 8u));
    r->d[2] = d2;                                      /* 0x167CB0 move.w tbl(pc,d2.w*8),d2 */

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));  /* 0x167CB8 move.w $46(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));  /* 0x167CBC move.w $4a(a4),d1 */
    wr16(m, 0x00401F3Au, (uint16_t)r->d[0]);           /* 0x167CC0 move.w d0,-$60c6(a5) */
    wr16(m, 0x00401F3Cu, (uint16_t)r->d[1]);           /* 0x167CC4 move.w d1,-$60c4(a5) */
    wr16(m, 0x00401F3Eu, (uint16_t)r->d[2]);           /* 0x167CC8 move.w d2,-$60c2(a5) */

    push_long(m, r, 0x00167CD2u);                      /* 0x167CCC jsr $3e90.l */
    if (Ea_003E90(m, r) < 0)
        return -1;

    wr32(m, a4 + 0x1Cu, 0x00167DBCu);                  /* 0x167CD2 */
    r->a[0] = a4 + 0x34u;                              /* 0x167CDA lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                      /* 0x167CDE */
    wr16(m, a4 + 0x44u, 0u);                           /* 0x167CE2 clr.w $44(a4) */

    /* 0x167CE6 jmp $3A4A.l: the object's arming tail, which ends with rts
     * (3A4A sets the four state handlers, the current state and A6 = 0x3A7A). */
    wr32(m, a4 + 0x0Cu, 0x00003A9Au);                  /* 0x003A4A */
    wr32(m, a4 + 0x10u, 0x00003AA0u);                  /* 0x003A52 */
    wr32(m, a4 + 0x14u, 0x00003AA6u);                  /* 0x003A5A */
    wr32(m, a4 + 0x18u, 0x00003AACu);                  /* 0x003A62 */
    r->a[0] = a4 + 0x34u;                              /* 0x003A6A lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                      /* 0x003A6E move.l a0,$20(a4) */
    r->a[6] = 0x00003A7Au;                             /* 0x003A72 lea $3a7a(pc),a6 */
    wr32(m, a4 + 0x00u, r->a[6]);                      /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                                     /* 0x003A78 rts */
    return 0;
}
