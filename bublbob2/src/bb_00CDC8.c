/* ROM 0x00CDC8: mid-body entry of 0x00CD8E (after its Line-A 0xA042 for task
 * 6): run 0x00E9DA / 0x00D486 / 0x00D294, the 0x01C78C page clear with 0x0D,
 * the 0x630000 wipe (0x00385A), 0x01B3E0 / 0x006480, the object-table clear
 * 0x017578(0x00BD88) and set the "level loaded" byte A5+0x1FA. */
#include "bb_auto.h"

/* ROM 0x00385A: clear the 0x630000 tile page (0x4000 longs). */
static void h_00385A(const f3mem_t *m)
{
    int i;

    for (i = 0; i < 0x4000; i++)                       /* 0x00386A move.l d1,(a0)+ ; dbra */
        wr32(m, 0x00630000u + (uint32_t)i * 4u, 0u);
}

int Bb_00CDC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                                     /* 0x00CDC8 addq.l #$2,a7 */
    push_long(m, r, 0x0000CDCEu);                      /* 0x00CDCA bsr.w $e9da */
    if (Bb_00E9DA(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000CDD2u);                      /* 0x00CDCE bsr.w $d486 */
    if (Bb_00D486(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000CDD6u);                      /* 0x00CDD2 bsr.w $d294 */
    if (Bb_00D294(m, r) < 0)
        return -1;
    push_word(m, r, 0x000Du);                          /* 0x00CDD6 move.w #$d,-(a7) */
    push_long(m, r, 0x0000CDE0u);                      /* 0x00CDDA jsr $1c78c */
    if (Bb_01C78C(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                     /* 0x00CDE0 adda.w #$2,a7 */
    h_00385A(m);                                       /* 0x00CDE4 jsr $385a */
    push_long(m, r, 0x0000CDF0u);                      /* 0x00CDEA jsr $1b3e0 */
    if (Bb_01B3E0(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000CDF6u);                      /* 0x00CDF0 jsr $6480 */
    if (Bb_006480(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000BD88u);                      /* 0x00CDF6 pea.l $bd88(pc) */
    push_long(m, r, 0x0000CE00u);                      /* 0x00CDFA jsr $17578 */
    if (Bb_017578(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x00CE00 adda.w #$4,a7 */
    wr8(m, a5 + 0x1FAu, 1u);                           /* 0x00CE04 move.b #$1,$1fa(a5) */
    r->a[7] += 4u;                                     /* 0x00CE0A rts */
    return 0;
}
