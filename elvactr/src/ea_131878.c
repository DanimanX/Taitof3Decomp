/* ROM 0x131878: take the word at A5+0x34EC, arithmetic-shift it right by 3 and
 * clamp it to 0x10, then use it as a word index into the ROM table at 0x1318C8:
 * the entry replaces D2.w and is stored to sprite RAM at 0x626230 (or, when the
 * flag word at A5-0x7EC2 is set, to 0x6263D0 without advancing A0).  The D1.w
 * counter is then spun 65536 times by a dbra that branches to itself, so it
 * always ends at 0xFFFF.
 *
 *   131878  D0.w = word A5+0x34EC (=0x40B4EC) ; asr.w #3,D0
 *   13187E  if (D0.w > 0x10 unsigned) D0.w = 0x10
 *   13188A  tst.w A5-0x7EC2 (=0x40013E) ; bne 0x1318AE
 *   131892  A0 = 0x626230 ; D1.w = 0
 *   13189C  D2.w = word (0x2A,PC,D0.w*2) = table[0x1318C8 + D0.w*2]
 *   1318A0  nop ; nop
 *   1318A4  move.w D2,(A0)+
 *   1318A6  dbra D1,0x1318A6
 *   1318AA  bra 0x1318C6 (rts)
 *   1318AE  A0 = 0x6263D0 ; D1.w = 0
 *   1318B8  D2.w = word (0x0E,PC,D0.w*2) = same table entry
 *   1318BC  nop ; nop
 *   1318C0  move.w D2,(A0)      (no post-increment)
 *   1318C2  dbra D1,0x1318C2
 *   1318C6  rts
 *
 * Only D0/D1/D2/A0 change (plus the stack pop of the rts). */
#include "ea_auto.h"

int Ea_131878(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0;
    uint16_t idx, v;

    /* 0x131878..0x131884: D0.w = (A5+0x34EC) >> 3, clamped to 0x10.
     * bls is unsigned, so a negative shifted value also clamps. */
    v = (uint16_t)(uint16_t)((int16_t)rd16(m, a5 + 0x34ECu) >> 3);
    d0 = (d0 & 0xFFFF0000u) | v;
    if ((uint16_t)d0 > 0x10u)
        d0 = (d0 & 0xFFFF0000u) | 0x10u;
    idx = (uint16_t)d0;                        /* brief ext word: D0.w index, x2 */

    if (rd16(m, a5 - 0x7EC2u) != 0u) {         /* 0x13188A tst.w ; 0x13188E bne */
        /* 0x1318AE..0x1318C2: store the table word without advancing A0 */
        a0 = 0x006263D0u;                      /* 0x1318AE lea */
        d1 &= 0xFFFF0000u;                     /* 0x1318B4 move.w #0,D1 */
        v = rd16(m, 0x1318C8u + (uint32_t)idx * 2u); /* 0x1318B8 ext 0x020E */
        d2 = (d2 & 0xFFFF0000u) | v;           /* 0x1318B8 */
        /* 0x1318BC nop ; 0x1318BE nop */
        wr16(m, a0, v);                        /* 0x1318C0 move.w D2,(A0) */
        d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;     /* 0x1318C2 dbra D1,self (65536) */
    } else {
        /* 0x131892..0x1318AA: store the table word and advance A0 past it */
        a0 = 0x00626230u;                      /* 0x131892 lea */
        d1 &= 0xFFFF0000u;                     /* 0x131898 move.w #0,D1 */
        v = rd16(m, 0x1318C8u + (uint32_t)idx * 2u); /* 0x13189C ext 0x022A */
        d2 = (d2 & 0xFFFF0000u) | v;           /* 0x13189C */
        /* 0x1318A0 nop ; 0x1318A2 nop */
        wr16(m, a0, v);                        /* 0x1318A4 move.w D2,(A0)+ */
        a0 += 2u;
        d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;     /* 0x1318A6 dbra D1,self (65536) */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x1318C6 rts: pops the return PC */
    return 0;
}
