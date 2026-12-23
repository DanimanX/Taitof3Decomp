/* ROM 0x031FFC: also translated in this file (lines with its addresses) */
/* ROM 0x031FF4, 0x031FFC: CPU AI helper (called from 0x031D6E / 0x031DCA with A0 = command script, A1 = range
   pair): remember A0/A1 in A2+0x134/0x12E, then each frame (0x02A8A2) refresh the status byte (0x02A770) and
   return D0.b = 0 when the fighter state forbids it (0x03124A) or the opponent is grounded (D6 bit 31 clear);
   while the distance D2 is above the range limit keep waiting, else start the script via 0x02AA50 and
   return D0.b = 0xFF. Task segments: entry 0x031FF4 and the resume points 0x032006 (after 0x02A8A2) and
   0x03203C (after 0x02AA50). 0x031FFC is Ghidra's bogus entry on the loop head (covered here). */
#include "kk_auto.h"

int Kk_031FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x031FF4u: goto L_031FF4;
    case 0x032006u: goto L_032006;
    case 0x03203Cu: goto L_03203C;
    default: return -1;
    }

L_031FF4:
    wr32(m, a2 + 0x134u, r->a[0]);                                 /* 0x031FF4 move.l a0,$134(a2) */
    wr32(m, a2 + 0x12Eu, r->a[1]);                                 /* 0x031FF8 move.l a1,$12e(a2) */
L_031FFC:
    wr16(m, a2 + 0x58u, 0u);                                       /* 0x031FFC clr.w $58(a2) */
    push_long(m, r, 0x00032006u);                                  /* 0x032000 jsr $2a8a2.l */
    push_word(m, r, 0x0001u);                                      /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_032006:                                                          /* resumes here when 0x02A8A2 returns */
    push_long(m, r, 0x0003200Cu);                                  /* 0x032006 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0)
        return -1;
    push_long(m, r, 0x00032012u);                                  /* 0x03200C jsr $3124a.l */
    if (Kk_03124A(m, r) < 0)
        return -1;
    if ((uint8_t)r->d[0] == 0u ||                                  /* 0x032012 tst.b d0 ; 0x032014 beq.b $32040 */
        (r->d[6] & 0x80000000u) == 0u)                             /* 0x032016 btst.b #$1f,d6 ; 0x03201A beq.b $32040 */
        goto L_rts;
    r->a[1] = rd32(m, a2 + 0x12Eu);                                /* 0x03201C movea.l $12e(a2),a1 */
    if ((uint16_t)r->d[2] > rd16(m, r->a[1] + 2u))                 /* 0x032020 cmp.w $2(a1),d2 ; 0x032024 bhi.b $31ffc */
        goto L_031FFC;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[1]);          /* 0x032026 clr.w d0 ; 0x032028 move.w (a1),d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x03202A swap d0 */
    r->a[0] = rd32(m, a2 + 0x134u);                                /* 0x03202C movea.l $134(a2),a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                 /* 0x032030 move.w (a0),d0 */
    r->d[1] = rd32(m, r->a[0] + 2u);                               /* 0x032032 move.l $2(a0),d1 */
    push_long(m, r, 0x0003203Cu);                                  /* 0x032036 jsr $2aa50.l (yields) */
    return Kk_02AA50(m, r);

L_03203C:                                                          /* resumes here when 0x02AA50 returns */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFFu;                     /* 0x03203C move.b #$ff,d0 */
L_rts:
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x032040 rts */
    return 0;
}
