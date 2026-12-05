/* ROM 0x0EDBBE: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0EDBBE: layer-setup tail of the block at 0x0EDB9E (reached by
 * fall-through from the 0x0EDBB6 `move.w #$f600,$660000.l`; also the target of
 * the 0x0EDBA2 bne after its `tst.w -$8000(a5)`). It writes the F3 control-0
 * layer scroll/offset words (write-only registers 0x660000..0x66000F) and
 * returns: 0x660008 = 0xFF80, 0x660002 = 0xF700, 0x66000A = 0xFF80,
 * 0x660004 = 0xF800, 0x66000C = 0xFF80, 0x660006 = 0xF900,
 * 0x66000E = 0xFF80. No RAM and no register is touched.
 * The harness does not model or dump 0x660000..0x66000F (MAME's f3_map maps
 * them write-only to control_0_w), so every capture of this routine is weak by
 * nature: an empty function passes it too. The translation is checked word by
 * word against the ROM bytes (33FC imm 0066 000x, 4E75). */
#include "bb_auto.h"

int Bb_0EDBBE(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, 0x00660008u, 0xFF80u);                 /* 0x0EDBBE move.w #$ff80,$660008.l */
    wr16(m, 0x00660002u, 0xF700u);                 /* 0x0EDBC6 move.w #$f700,$660002.l */
    wr16(m, 0x0066000Au, 0xFF80u);                 /* 0x0EDBCE move.w #$ff80,$66000a.l */
    wr16(m, 0x00660004u, 0xF800u);                 /* 0x0EDBD6 move.w #$f800,$660004.l */
    wr16(m, 0x0066000Cu, 0xFF80u);                 /* 0x0EDBDE move.w #$ff80,$66000c.l */
    wr16(m, 0x00660006u, 0xF900u);                 /* 0x0EDBE6 move.w #$f900,$660006.l */
    wr16(m, 0x0066000Eu, 0xFF80u);                 /* 0x0EDBEE move.w #$ff80,$66000e.l */
    r->a[7] += 4u;                                 /* 0x0EDBF6 rts */
    return 0;
}
