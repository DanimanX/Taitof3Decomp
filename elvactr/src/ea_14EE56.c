/* ROM 0x14EE56: camera/HUD mode switch driven by two bits of the input byte
 * at A5-0x6105. Bit 0 set (and the stage word A5+0x373E non-zero) forces the
 * scroll target A5-0x842/-0x840 to 0xFFFF and stores the 4-entry word table
 * value at 0x14EEB8[A5+0x373C & 3] into A5-0x7F4. Bit 1 set (and A5+0x3748
 * non-zero) does the same for A5+0x9A/+0x9C and A5+0xE8 from A5+0x3746.
 *
 *   14EE56  btst.b #0,A5-0x6105 ; beq 0x14EE86
 *   14EE60  tst.w A5+0x373E ; beq 0x14EE86
 *   14EE68  word 0xFFFF -> A5-0x842 ; word 0xFFFF -> A5-0x840
 *   14EE74  D0.w = word A5+0x373C & 3 ; A5-0x7F4 = word [0x14EEB8 + D0.w*2]
 *   14EE86  btst.b #1,A5-0x6105 ; beq 0x14EEB6
 *   14EE90  tst.w A5+0x3748 ; beq 0x14EEB6
 *   14EE98  word 0xFFFF -> A5+0x9A ; word 0xFFFF -> A5+0x9C
 *   14EEA4  D0.w = word A5+0x3746 & 3 ; A5+0xE8 = word [0x14EEB8 + D0.w*2]
 *   14EEB6  rts */
#include "ea_auto.h"

int Ea_14EE56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0u             /* 0x14EE56 btst.b #$0 */
        && rd16(m, a5 + 0x373Eu) != 0u) {                /* 0x14EE60 tst.w ; beq */
        wr16(m, a5 - 0x842u, 0xFFFFu);                   /* 0x14EE68 */
        wr16(m, a5 - 0x840u, 0xFFFFu);                   /* 0x14EE6E */
        d0 = set_word(r->d[0], rd16(m, a5 + 0x373Cu));   /* 0x14EE74 move.w $373c(a5),d0 */
        r->d[0] = d0;
        d0 = set_word(d0, (uint16_t)(d0 & 0x0003u));     /* 0x14EE78 andi.w #$3,d0 */
        r->d[0] = d0;
        wr16(m, a5 - 0x7F4u,                             /* 0x14EE7C move.w (d,PC,D0.w*2) */
             rd16(m, 0x0014EEB8u + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2)));
    }

    if ((rd8(m, a5 - 0x6105u) & 0x02u) != 0u             /* 0x14EE86 btst.b #$1 */
        && rd16(m, a5 + 0x3748u) != 0u) {                /* 0x14EE90 tst.w ; beq */
        wr16(m, a5 + 0x009Au, 0xFFFFu);                  /* 0x14EE98 */
        wr16(m, a5 + 0x009Cu, 0xFFFFu);                  /* 0x14EE9E */
        d0 = set_word(r->d[0], rd16(m, a5 + 0x3746u));   /* 0x14EEA4 */
        r->d[0] = d0;
        d0 = set_word(d0, (uint16_t)(d0 & 0x0003u));     /* 0x14EEA8 andi.w #$3,d0 */
        r->d[0] = d0;
        wr16(m, a5 + 0x00E8u,                            /* 0x14EEAC move.w (d,PC,D0.w*2) */
             rd16(m, 0x0014EEB8u + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2)));
    }

    r->a[7] += 4u;                                       /* 0x14EEB6 rts */
    return 0;
}
