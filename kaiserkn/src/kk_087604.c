/* ROM 0x087604: cutscene task: set the scene up, then animate three scripted sprite pairs frame by frame, verified by segments. */
#include "kk_auto.h"

/* ROM 0x087578: place both fighters and start the transition; ends at the first yield inside 0x050682. */
static int sKk_087578(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, r->d[3]);                                       /* 0x087578 movem.l d2-d3,-(a7) */
    push_long(m, r, r->d[2]);
    r->a[2] = a5 + 0x31CCu;                                         /* 0x08757C */
    r->a[3] = a5 + 0x33CCu;                                         /* 0x087580 */
    push_long(m, r, 0x0008758Au);                                   /* 0x087584 jsr $80bac.l */
    if (Kk_080BAC(m, r) < 0) {
        return -1;
    }
    r->d[2] = rd32(m, r->a[7]);                                     /* 0x08758A movem.l (a7)+,d2-d3 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + r->d[0]));     /* 0x08758E */
    r->d[2] <<= 16;                                                 /* 0x087590..0x087592 swap ; clr.w */
    r->d[3] <<= 16;                                                 /* 0x087594..0x087596 */
    wr32(m, r->a[2] + 4u, r->d[2]);                                 /* 0x087598 */
    wr32(m, r->a[3] + 4u, r->d[2]);                                 /* 0x08759C */
    wr32(m, r->a[2] + 8u, r->d[3]);                                 /* 0x0875A0 */
    wr32(m, r->a[3] + 8u, r->d[3]);                                 /* 0x0875A4 */
    push_long(m, r, r->d[0]);                                       /* 0x0875A8 movem.l d0,-(a7) */
    push_long(m, r, 0x000875B2u);                                   /* 0x0875AC jsr $50682.l */
    r->pc = 0x00050682u;
    if (Kk_050682(m, r) < 0 || r->pc != 0x000A86u) {
        return -1;
    }
    return 0;                                                       /* 0x0875B2.. runs after the yields inside 0x050682
                                                                       (no capture reaches it yet) */
}

/* jsr $8751e(pc) with A0 = table */
static int sKk_pair(const f3mem_t *m, f3regs_t *r, uint32_t tbl, uint32_t ret)
{
    r->a[0] = tbl;
    push_long(m, r, ret);
    return Kk_08751E(m, r);
}

/* jsr $87514(pc): (A2) = A0 - 4, countdown 0 */
static void sKk_087514(const f3mem_t *m, f3regs_t *r, uint32_t tbl, uint32_t ret)
{
    push_long(m, r, ret);
    r->a[0] = tbl - 4u;                                             /* 0x087514 */
    wr32(m, r->a[2], r->a[0]);                                      /* 0x087516 */
    wr16(m, r->a[2] + 4u, 0u);                                      /* 0x087518 */
    r->a[7] += 4u;                                                  /* 0x08751C rts */
}

int Kk_087604(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x087604u: goto L_087604;
    case 0x0874A0u: goto L_0874A0;                                  /* resume inside 0x087492, returns to 0x087628 */
    case 0x08766Au: goto L_08766A;
    case 0x0876BEu: goto L_0876BE;
    case 0x087700u: goto L_087700;
    default: return -1;
    }

L_087604:
    push_long(m, r, r->a[6]);                                       /* 0x087604 link.w a6,#$ffe0 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x20u;
    wr8(m, r->a[5] + 0x760Cu, 0u);                                  /* 0x087608 */
    wr16(m, r->a[5] + 0x45ACu, 0x10u);                              /* 0x08760C */
    r->d[2] = set_word(r->d[2], 0u);                                /* 0x087612 */
    r->d[3] = set_word(r->d[3], 0u);                                /* 0x087614 */
    push_long(m, r, 0x0008761Au);                                   /* 0x087616 jsr $87578(pc) */
    return sKk_087578(m, r);                                        /* always yields; 0x08761A..0x087624 run later
                                                                       (no capture reaches it yet) */

L_0874A0:
    r->a[7] += 2u;                                                  /* 0x0874A0 addq.l #$2,a7 */
    r->pc = 0x087492u;                                              /* 0x0874A2 bra.b $87492 */
    if (Kk_087492(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) {
        return 0;
    }
    r->d[0] = set_word(r->d[0], 0u);                                /* 0x087628 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                 /* 0x08762C */
    push_long(m, r, 0x00087634u);                                   /* 0x08762E jsr $43434.l */
    push_long(m, r, r->d[3]);                                       /* 0x043434 movem.l d2-d3,-(a7) */
    push_long(m, r, r->d[2]);
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);                 /* 0x043438 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);                 /* 0x04343A */
    push_word(m, r, 1u);                                            /* 0x04343C */
    push_long(m, r, 0x00043444u);                                   /* 0x043440 jsr $a86.w */
    r->pc = 0x000A86u;                                              /* 0x087634..0x087642 (spawn of task 0x087756) run
                                                                       after 0x043434 returns (no capture reaches it yet) */
    return 0;

L_087644:
    r->d[0] = 0u;                                                   /* 0x087644 */
    if (sKk_pair(m, r, 0x00087728u, 0x0008764Eu) < 0) {             /* 0x087646..0x08764A */
        return -1;
    }
    r->d[0] = 0u;                                                   /* 0x08764E */
    if (sKk_pair(m, r, 0x00087704u, 0x00087658u) < 0) {             /* 0x087650..0x087654 */
        return -1;
    }
    r->d[0] = 0u;                                                   /* 0x087658 */
    if (sKk_pair(m, r, 0x00087716u, 0x00087662u) < 0) {             /* 0x08765A..0x08765E */
        return -1;
    }
    push_word(m, r, 1u);                                            /* 0x087662 */
    push_long(m, r, 0x0008766Au);                                   /* 0x087666 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_08766A:
    r->a[7] += 2u;                                                  /* 0x08766A */
    if (rd8(m, r->a[5] + 0x760Cu) == 0u) {                          /* 0x08766C..0x087670 */
        goto L_087644;
    }
    r->a[2] = r->a[6] - 6u;                                         /* 0x087676 */
    sKk_087514(m, r, 0x0008773Au, 0x0008767Eu);                     /* 0x087672..0x08767A */
    r->d[7] = 0u;                                                   /* 0x08767E */

L_087680:
    r->a[2] = r->a[6] - 6u;                                         /* 0x087680 */
    push_long(m, r, 0x00087688u);                                   /* 0x087684 jsr $874ba(pc) */
    if (Kk_0874BA(m, r) < 0) {
        return -1;
    }
    if (sKk_pair(m, r, 0x00087728u, 0x00087690u) < 0) {             /* 0x087688..0x08768C */
        return -1;
    }
    r->d[0] = ((uint16_t)r->d[7] < 0x10u) ? 0u : 1u;                /* 0x087690..0x087698 */
    if (sKk_pair(m, r, 0x00087716u, 0x000876A2u) < 0) {             /* 0x08769A..0x08769E */
        return -1;
    }
    r->d[0] = ((uint16_t)r->d[7] < 0x16u) ? 0u : 1u;                /* 0x0876A2..0x0876AA */
    if (sKk_pair(m, r, 0x00087704u, 0x000876B4u) < 0) {             /* 0x0876AC..0x0876B0 */
        return -1;
    }
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 1u));          /* 0x0876B4 */
    push_word(m, r, 1u);                                            /* 0x0876B6 */
    push_long(m, r, 0x000876BEu);                                   /* 0x0876BA jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0876BE:
    r->a[7] += 2u;                                                  /* 0x0876BE */
    if (rd8(m, r->a[5] + 0x760Cu) != 0x20u) {                       /* 0x0876C0..0x0876C6 */
        goto L_087680;
    }
    r->a[2] = r->a[6] - 6u;                                         /* 0x0876CC */
    sKk_087514(m, r, 0x00087748u, 0x000876D4u);                     /* 0x0876C8..0x0876D0 */

L_0876D4:
    r->a[2] = r->a[6] - 6u;                                         /* 0x0876D4 */
    push_long(m, r, 0x000876DCu);                                   /* 0x0876D8 jsr $874ba(pc) */
    if (Kk_0874BA(m, r) < 0) {
        return -1;
    }
    if (sKk_pair(m, r, 0x00087728u, 0x000876E4u) < 0) {             /* 0x0876DC..0x0876E0 */
        return -1;
    }
    r->d[0] = 1u;                                                   /* 0x0876E4 */
    if (sKk_pair(m, r, 0x00087716u, 0x000876EEu) < 0) {             /* 0x0876E6..0x0876EA */
        return -1;
    }
    r->d[0] = 1u;                                                   /* 0x0876EE */
    if (sKk_pair(m, r, 0x00087704u, 0x000876F8u) < 0) {             /* 0x0876F0..0x0876F4 */
        return -1;
    }
    push_word(m, r, 1u);                                            /* 0x0876F8 */
    push_long(m, r, 0x00087700u);                                   /* 0x0876FC jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_087700:
    r->a[7] += 2u;                                                  /* 0x087700 */
    goto L_0876D4;                                                  /* 0x087702 */
}
