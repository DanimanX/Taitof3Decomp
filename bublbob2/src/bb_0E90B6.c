/* ROM 0x0E90B6: clear the 16-byte character/line RAM window at 0x660000 and
 * reset the four line-scroll descriptors.
 *
 *   0E90B6  pea.l $e926e(pc) ; pea.l $660000.l ; move.w #$10,-(a7)
 *   0E90C4  move.l #$20000,-(a7) ; move.w #$2,-(a7)
 *   0E90CE  dc.w $a01b                       (Line-A 0xA01B -> 0x0ED962 copy)
 *   0E90D2  adda.w #$10,a7
 *   0E90D6  move.w #$80,$66001e.l
 *   0E90DE  jsr $edb76.l
 *   0E90E4  rts
 *
 * The 0xA01B frame reads width 2 (A6+0xC), destination step 2 (A6+0xE = the
 * high word of the 0x00020000 long), source step 0 (A6+0x10), count 0x10
 * (A6+0x12), source 0x0E926E (A6+0x18) and destination 0x660000 (A6+0x14).
 *
 * Fixed (stack check): the Line-A frame's SR word is the CPU state the trap
 * stacks (supervisor, IPL mask 7, CCR from the caller), not whatever CCR a
 * previous translated handler left in r->sr, so write 0x2700. */
#include "bb_auto.h"

/* ROM 0x0EA2BC: the 68020 Line-A frame and its handler dispatch (see
 * bb_0004BA.c). */
static int line_a(const f3mem_t *m, f3regs_t *r, uint32_t opc_pc, uint16_t opc,
                  int (*handler)(const f3mem_t *, f3regs_t *))
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;
    int rc;

    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, 0x2700u);             /* 0x0EA2B8 SR: S=1, IPL=7, CCR 0 */
    wr32(m, r->a[7] + 2u, opc_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(opc & 0x007Fu); /* 0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);               /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    rc = handler(m, r);
    if (rc < 0)
        return -1;
    /* 0x0EA2C4-0x0EA2CC: the dispatcher reads the opcode at the stacked PC and
     * stores stacked PC + 4 back, so the rte resumes after the trap's nop. */
    wr32(m, frame + 6u, opc_pc + 4u);
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

/* ROM 0x0EDB76: clear the ten 32-bit line descriptors at A5-0x7D74 .. and
 * program the four line windows at 0x660000 (flipped screen: 0x0EDBF8). */
static int sub_0EDB76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x7D74u, 0u);                  /* 0x0EDB76 clr.l -$7d74(a5) */
    wr32(m, a5 - 0x7D60u, 0u);                  /* 0x0EDB7A */
    wr32(m, a5 - 0x7D84u, 0u);                  /* 0x0EDB7E */
    wr32(m, a5 - 0x7D70u, 0u);                  /* 0x0EDB82 */
    wr32(m, a5 - 0x7D80u, 0u);                  /* 0x0EDB86 */
    wr32(m, a5 - 0x7D6Cu, 0u);                  /* 0x0EDB8A */
    wr32(m, a5 - 0x7D7Cu, 0u);                  /* 0x0EDB8E */
    wr32(m, a5 - 0x7D68u, 0u);                  /* 0x0EDB92 */
    wr32(m, a5 - 0x7D78u, 0u);                  /* 0x0EDB96 */
    wr32(m, a5 - 0x7D64u, 0u);                  /* 0x0EDB9A */

    if (rd16(m, a5 - 0x8000u) != 0u) {          /* 0x0EDB9E tst.w ; bne 0x0EDBF8 */
        wr16(m, 0x00660018u, 0x009Eu);          /* 0x0EDBF8 */
        wr16(m, 0x0066001Au, 0x0101u);          /* 0x0EDC00 */
        wr16(m, 0x00660000u, 0x5A00u);          /* 0x0EDC08 */
        wr16(m, 0x00660008u, 0x7080u);          /* 0x0EDC10 */
        wr16(m, 0x00660002u, 0x5900u);          /* 0x0EDC18 */
        wr16(m, 0x0066000Au, 0x7080u);          /* 0x0EDC20 */
        wr16(m, 0x00660004u, 0x5800u);          /* 0x0EDC28 */
        wr16(m, 0x0066000Cu, 0x7080u);          /* 0x0EDC30 */
        wr16(m, 0x00660006u, 0x5700u);          /* 0x0EDC38 */
        wr16(m, 0x0066000Eu, 0x7080u);          /* 0x0EDC40 */
        r->a[7] += 4u;                          /* 0x0EDC48 rts */
        return 0;
    }
    wr16(m, 0x00660018u, 0x0029u);              /* 0x0EDBA6 */
    wr16(m, 0x0066001Au, 0x001Fu);              /* 0x0EDBAE */
    wr16(m, 0x00660000u, 0xF600u);              /* 0x0EDBB6 */
    wr16(m, 0x00660008u, 0xFF80u);              /* 0x0EDBBE */
    wr16(m, 0x00660002u, 0xF700u);              /* 0x0EDBC6 */
    wr16(m, 0x0066000Au, 0xFF80u);              /* 0x0EDBCE */
    wr16(m, 0x00660004u, 0xF800u);              /* 0x0EDBD6 */
    wr16(m, 0x0066000Cu, 0xFF80u);              /* 0x0EDBDE */
    wr16(m, 0x00660006u, 0xF900u);              /* 0x0EDBE6 */
    wr16(m, 0x0066000Eu, 0xFF80u);              /* 0x0EDBEE */
    r->a[7] += 4u;                              /* 0x0EDBF6 rts */
    return 0;
}

int Bb_0E90B6(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000E926Eu);               /* 0x0E90B6 pea.l $e926e(pc) */
    push_long(m, r, 0x00660000u);               /* 0x0E90BA pea.l $660000.l */
    push_word(m, r, 0x0010u);                   /* 0x0E90C0 move.w #$10,-(a7) */
    push_long(m, r, 0x00020000u);               /* 0x0E90C4 move.l #$20000,-(a7) */
    push_word(m, r, 0x0002u);                   /* 0x0E90CA move.w #$2,-(a7) */
    if (line_a(m, r, 0x000E90CEu, 0xA01Bu, Bb_0ED962) < 0) /* 0x0E90CE dc.w $a01b */
        return -1;
    r->a[7] += 16u;                             /* 0x0E90D2 adda.w #$10,a7 */
    wr16(m, 0x0066001Eu, 0x0080u);              /* 0x0E90D6 move.w #$80,$66001e.l */

    push_long(m, r, 0x000E90E4u);               /* 0x0E90DE jsr $edb76.l */
    if (sub_0EDB76(m, r) < 0)
        return -1;

    r->a[7] += 4u;                              /* 0x0E90E4 rts */
    return 0;
}
