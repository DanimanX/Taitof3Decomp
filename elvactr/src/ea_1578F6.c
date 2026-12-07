/* ROM 0x1578F6: type-0x39 object initialiser (reached through the 0xA6352
 * table from 0x00393C). It seeds the record's +0x5E/+0x4E/+0x56 words, stages
 * a type-0x13A companion spawn from the record's +0x46/+0x4A position, asks
 * 0x00393C for it and links the new object at +0x3C, installs the 0x157C28
 * script at +0x1C, releases the old anim block through 0x0A6954 and finishes
 * through the shared 0x003A4A prologue (which rts's to the caller). */
#include "ea_auto.h"

/* 0x0A6954: release the anim block at A4+4 onto the A5-0xAE8 free list. */
static void s_a6954(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x04u);

    r->d[0] = d0;                                  /* 0x0A6954 move.l $4(a4),d0 */
    if (d0 != 0u) {
        r->a[1] = d0;                              /* 0x0A695A movea.l d0,a1 */
        r->a[0] = rd32(m, a5 - 0x0AE8u);           /* 0x0A695C */
        r->a[0] -= 4u;
        wr32(m, r->a[0], r->a[1]);                 /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, a5 - 0x0AE8u, r->a[0]);            /* 0x0A6962 */
        wr8(m, r->a[1] + 0x13u, 0x00u);            /* 0x0A6966 clr.b $13(a1) */
        wr32(m, a4 + 0x04u, 0u);                   /* 0x0A696C */
    }
    r->a[7] += 4u;                                 /* 0x0A6974 rts */
}

/* 0x003A4A: shared object prologue; its rts returns to the initialiser's
 * caller (the jmp kept 0x1578F6's return address on the stack). */
static void s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003A9Au);            /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);            /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);            /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);            /* 0x003A62 */
    r->a[0] = a4 + 0x0034u;                        /* 0x003A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                         /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                /* 0x003A76 */
    r->a[7] += 4u;                                 /* 0x003A78 rts */
}

int Ea_1578F6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];

    wr16(m, a4 + 0x005Eu, 0u);                     /* 0x1578F6 clr.w $5e(a4) */
    wr16(m, a4 + 0x004Eu, 3u);                     /* 0x1578FA move.w #$3,$4e(a4) */
    wr16(m, a4 + 0x0056u, 0u);                     /* 0x157900 move.w #$0,$56(a4) */
    wr16(m, a5 - 0x60C6u, rd16(m, a4 + 0x0046u));  /* 0x157906 */
    wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x004Au));  /* 0x15790C */
    wr16(m, a5 - 0x60C2u, 0x013Au);                /* 0x157912 move.w #$13a,$-60c2(a5) */

    push_long(m, r, 0x15791Eu);                    /* 0x157918 jsr $393c.l */
    if (Ea_00393C(m, r) != 0) return -1;

    if (r->d[0] != 0u) {                           /* 0x15791E tst.l d0 ; beq.b $15792a */
        r->a[0] = r->d[0];                         /* 0x157924 movea.l d0,a0 */
        wr32(m, r->a[0] + 0x3Cu, a4);              /* 0x157926 move.l a4,$3c(a0) */
    }
    wr32(m, a4 + 0x001Cu, 0x00157C28u);            /* 0x15792A */
    r->a[0] = a4 + 0x0034u;                        /* 0x157932 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x157936 move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x15793A clr.w $44(a4) */

    push_long(m, r, 0x157944u);                    /* 0x15793E jsr $a6954.l */
    s_a6954(m, r);

    wr32(m, a4 + 0x0004u, 0u);                     /* 0x157944 move.l #$0,$4(a4) */
    s_3a4a(m, r);                                  /* 0x15794C jmp $3a4a.l */
    return 0;
}
