/* ROM 0x0CFFD2: push one line-graphic record from the table at 0x0D03B8 (this
 * object's A4+0xE index) onto the A5+0x1D00 render queue, then advance the
 * index and re-arm the object:
 *
 *   0CFFD2  D0 = A4+0xE ; D0 = (0x0D03B8 + D0*4).l ; ble 0x0D003E
 *   0CFFE0  A2 = D0 (the record) ; D0 = -1 - (A2+2) , D1 = -1 - (A2)
 *   0CFFEC  both << 3, += A4+0xA / A4+0xC, -= A5+0x1BC4 / A5+0x1BC6
 *   0D0000  if A5+0x1CF0: queue {0,0,0xA,D1,D0,0,0,A2} at *(A5+0x1D00)
 *   0D002C  A4+0xE += 1 ; A4+0x18 = 0 ; A4+4 = 0x0CFFD2 ; rts
 *   0D003E  (no record) A5+0x12 of the object = 0x0D0536[A4+0x1E] ; A4+0x18 = 0 */
#include "ea_auto.h"

int Ea_0CFFD2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0], a2 = r->a[2];

    /* 0x0CFFD2..0x0CFFDA: the record pointer for this frame index */
    d0 = set_word(d0, rd16(m, a4 + 0x000Eu));
    /* full-format 0x0520 at 0x0CFFD8: index D0.w * 4, word displacement 0x3E0 */
    d0 = rd32(m, 0x0D03B8u
              + 4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0);

    if ((int32_t)d0 > 0) {                              /* 0x0CFFDE ble 0x0D003E */
        a2 = d0;                                        /* 0x0CFFE0 movea.l d0,a2 */
        d0 = 0xFFFFFFFFu;                               /* 0x0CFFE2 moveq #$ff (=-1) */
        d1 = 0xFFFFFFFFu;                               /* 0x0CFFE4 moveq #$ff (=-1) */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a2 + 2u)));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a2)));
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 3));   /* 0x0CFFEC lsl.w #3 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 3));   /* 0x0CFFEE */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x000Au)));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x000Cu)));
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u)));

        if (rd16(m, a5 + 0x1CF0u) != 0u) {              /* 0x0D0000 beq 0x0D002C */
            a0 = rd32(m, a5 + 0x1D00u);                 /* 0x0D0006 */
            a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0D000A */
            a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0D000E */
            a0 -= 2u; wr16(m, a0, 0x000Au);             /* 0x0D0012 */
            a0 -= 2u; wr16(m, a0, (uint16_t)d1);        /* 0x0D0016 move.w d1,-(a0) */
            a0 -= 2u; wr16(m, a0, (uint16_t)d0);        /* 0x0D0018 move.w d0,-(a0) */
            a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0D001A */
            a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0D001E */
            a0 -= 4u; wr32(m, a0, a2);                  /* 0x0D0022 move.l a2,-(a0) */
            wr16(m, a5 + 0x1CF0u,
                 (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u)); /* 0x0D0024 */
            wr32(m, a5 + 0x1D00u, a0);                  /* 0x0D0028 */
        }

        /* 0x0D002C..0x0D003C: next frame, re-arm this step */
        wr16(m, a4 + 0x000Eu, (uint16_t)(rd16(m, a4 + 0x000Eu) + 1u));
        wr16(m, a4 + 0x0018u, 0u);
        wr32(m, a4 + 0x0004u, 0x000CFFD2u);
    } else {
        /* 0x0D003E..0x0D004E: no record - pick the follow-up step */
        d0 = 0u;                                        /* 0x0D003E moveq #0,d0 */
        d0 = set_word(d0, rd8(m, a4 + 0x001Eu));        /* 0x0D0040 move.b */
        /* full-format 0x0520 at 0x0D0048: index D0.w * 4, displacement 0x4EE */
        wr32(m, a4 + 0x0012u, rd32(m, 0x0D0536u
                                    + 4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0));
        wr32(m, a4 + 0x0018u, 0u);                      /* 0x0D004E clr.l */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[2] = a2;
    r->a[7] = sp + 4u;                                  /* the rts pops the PC */
    return 0;
}
