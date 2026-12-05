/* ROM 0x01C7D0: paint 0x114 words of a tile/VDP block with the 40-word
 * gradient table at ROM 0x1C82E. D0 = destination base (A0). For each row start
 * D7 = 0, 0xC, 0x18 ... < 0x114: D6 = D7 - 0x27; when that is negative the row
 * starts at A0 and takes the table from word (0x27-D7) for D7+1 words, else it
 * starts at A0+(D6)*2 and takes the table from its first word for 0x28 words
 * (0xEC-D6 when D7 >= 0xE0). Every row ends with a Line-A 0xA010 frame yield
 * (0x01C814), which is the captured exit: PREFIX ONLY, 0x01C818 resumes one
 * frame later and the loop repeats from 0x01C7D8 with D7 += 0xC. When the loop
 * is over it calls 0x01C93C (not translated) and clears A5+0x344. */
#include "bb_auto.h"

int Bb_01C7D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0, a1, a2;
    uint16_t d5, d6, d7;

    r->a[7] += 4u;                                    /* 0x01C7D0 adda.w #$4,a7 */
    a0 = r->d[0];                                     /* 0x01C7D4 movea.l d0,a0 */
    r->a[0] = a0;
    r->d[7] = 0u;                                     /* 0x01C7D6 moveq #$0,d7 */

    for (d7 = 0u; (((uint16_t)(d7 - 0x114u)) & 0x8000u) != 0u; /* 0x01C81E bmi */
         d7 = (uint16_t)(d7 + 0x0Cu)) {               /* 0x01C81A addi.w #$c,d7 */
        d6 = (uint16_t)(d7 - 0x27u);                  /* 0x01C7D8 move.w d7,d6 ; 0x01C7DA subi.w #$27,d6 */
        if ((d6 & 0x8000u) != 0u) {                   /* 0x01C7DE bpl 0x01C7F0 */
            a1 = a0;                                  /* 0x01C7E0 movea.l a0,a1 */
            a2 = 0x0001C82Eu;                         /* 0x01C7E2 lea.l $1c82e(pc),a2 */
            d6 = (uint16_t)(0u - d6);                 /* 0x01C7E6 neg.w d6 */
            a2 += (uint32_t)(int32_t)(int16_t)d6 * 2u;/* 0x01C7E8 lea.l (a2,d6.w*2),a2 */
            d5 = d7;                                  /* 0x01C7EC move.w d7,d5 */
        } else {
            a1 = a0 + (uint32_t)(int32_t)(int16_t)d6 * 2u; /* 0x01C7F0 / 0x01C7F2 */
            a2 = 0x0001C82Eu;                         /* 0x01C7F6 lea.l $1c82e(pc),a2 */
            d5 = 0x0027u;                             /* 0x01C7FA move.w #$27,d5 */
        }
        if (((uint16_t)(d7 - 0x00E0u)) & 0x8000u) { /* 0x01C7FE cmpi.w #$e0,d7 ; 0x01C802 bmi */
            /* D7 < 0xE0: D5 from above. */
        } else {
            d5 = 0x00ECu;                             /* 0x01C804 move.w #$ec,d5 */
            d5 = (uint16_t)(d5 - d6);                 /* 0x01C808 sub.w d6,d5 */
        }
        do {                                          /* 0x01C80A move.w (a2)+,(a1)+ ; 0x01C80C dbra */
            wr16(m, a1, rd16(m, a2));
            a1 += 2u;
            a2 += 2u;
            d5 = (uint16_t)(d5 - 1u);
        } while (d5 != 0xFFFFu);

        push_word(m, r, 1u);                          /* 0x01C810 move.w #$1,-(a7) */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
        r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        r->a[1] = a1;
        r->a[2] = a2;
        /* 0x01C814 dc.w $a010 -> 0x0E9716: frame yield; the captured post state
         * is taken at this instruction (0x01C816 nop ; 0x01C818 resumes later). */
        return 0;
    }

    /* Not reached by the capture: 0x01C824 bsr.w 0x01C93C is not translated. */
    (void)a5;
    return -1;
}
