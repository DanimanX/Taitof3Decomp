/* ROM 0x0555B4: resolve portrait RLE tilemap source and tile RAM destination for fighter A0 via Kk_054F88/Kk_054FDA and unpack via Kk_003F94 or Kk_003FBE. */
#include "kk_auto.h"

int Kk_0555B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[0];                                         /* 0x0555B4 movea.l a0,a2 */

    r->a[2] = a2;
    if ((uint8_t)r->d[0] == 0u) {                                  /* 0x0555B6..0x0555BC tst.b d0 ; beq.w $555c0 ; bra.w $555c8 */
        push_word(m, r, 0xC710u);                                  /* 0x0555C0 move.w #$c710,-(a7) ; 0x0555C4 bra.w $555cc */
    } else {
        push_word(m, r, 0xC712u);                                  /* 0x0555C8 move.w #$c712,-(a7) */
    }

    r->a[1] = 0x00610000u;                                         /* 0x0555CC lea.l $610000.l,a1 */
    r->a[0] = a2;                                                  /* 0x0555D2 movea.l a2,a0 */
    push_long(m, r, 0x000555D8u);                                  /* 0x0555D4 jsr $54f88(pc) */
    if (Kk_054F88(m, r) < 0) {
        return -1;
    }

    r->a[1] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 + 0x6354u);  /* 0x0555D8 adda.w $6354(a5),a1 */
    push_long(m, r, r->a[1]);                                      /* 0x0555DC move.l a1,-(a7) */
    r->a[0] = a2;                                                  /* 0x0555DE movea.l a2,a0 */
    push_long(m, r, 0x000555E4u);                                  /* 0x0555E0 jsr $54fda(pc) */
    if (Kk_054FDA(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->a[0]);                                      /* 0x0555E4 move.l a0,-(a7) */
    if (rd8(m, a2 + 0x0Cu) != 0x03u) {                             /* 0x0555E6..0x0555EC cmpi.b #$3,$c(a2) ; beq.w $555fa */
        push_long(m, r, 0x000555F6u);                              /* 0x0555F0 jsr $3f94.l ; 0x0555F6 bra.w $55600 */
        if (Kk_003F94(m, r) < 0) {
            return -1;
        }
    } else {
        push_long(m, r, 0x00055600u);                              /* 0x0555FA jsr $3fbe.l */
        if (Kk_003FBE(m, r) < 0) {
            return -1;
        }
    }

    r->a[7] += 10u;                                                /* 0x055600 lea.l $a(a7),a7 */
    r->a[7] += 4u;                                                 /* 0x055604 rts */
    return 0;
}
