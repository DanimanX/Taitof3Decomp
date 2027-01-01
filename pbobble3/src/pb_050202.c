/* ROM 0x050202: UNVERIFIED (in unver_ok.tsv, inj.py gives 0 pairs; 0x050202 is mid-routine inside 0x0501E6..05020A after 16 bytes of stack args for Pb_005430, so 0x050202 lea $10(a7),a7 skips the caller return address): draw 0x20-row tilemap strip to 0x612000 via Pb_005430 then 20 strips via Pb_04FC7A. */
#include "pb_auto.h"

int Pb_050202(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0u);                            /* 0x0501E6 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x0501E8 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x0501EA clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x0501EC move.w #$20, -(a7) */
    push_long(m, r, 0x00612000u);                   /* 0x0501F0 pea.l $612000.l */
    push_long(m, r, 0x0016B5E8u);                   /* 0x0501F6 move.l #$16b5e8, -(a7) */
    push_long(m, r, 0x00050202u);                   /* 0x0501FC jsr $5430.l */
    if ((rc = Pb_005430(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 0x10u;                               /* 0x050202 lea.l $10(a7), a7 */
    push_long(m, r, 0x0005020Au);                   /* 0x050206 bsr.w $4fc7a */
    if ((rc = Pb_04FC7A(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 4u;                                  /* 0x05020A rts */
    return 0;
}
