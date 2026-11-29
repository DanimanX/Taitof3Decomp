/* ROM 0x15CF32: copy the +0x46/+0x4A origin words from the object linked at
 * A4+0x3C into this object, then tail-jump into the script VM's resume ladder:
 *
 *   15CF32  movea.l $3c(a4),a0
 *   15CF36  move.w  $46(a0),$46(a4)
 *   15CF3C  move.w  $4a(a0),$4a(a4)
 *   15CF42  jmp     $3a9a.l
 *   003A9A  movea.l $10(a4),a0 ; jmp (a0)     ; -> 0x3AA0
 *   003AA0  movea.l $14(a4),a0 ; jmp (a0)     ; -> 0x3AA6
 *   003AA6  movea.l $18(a4),a0 ; jmp (a0)     ; -> 0x3AAC
 *
 * The long slots at A4+0x0C..+0x18 are the script VM's state chain
 * (0x15CF32 -> 0x3AA0 -> 0x3AA6 -> 0x3AAC); each stage loads the next slot
 * into A0 and jumps through it. The +0x46/+0x4A copy must stay ahead of the
 * jump: 0x003AAC reads those two words back out of the object. A tail jump
 * pushes no return address, so 0x003AAC pops the caller's own one and the
 * routine leaves SP = entry SP + 4. */
#include "ea_auto.h"

static int h_3aa0(const f3mem_t *m, f3regs_t *r);
static int h_3aa6(const f3mem_t *m, f3regs_t *r);

/* 0x003A9A: resume stage "+0x10"; forwards to the "+0x14" stage 0x003AA0. */
static int h_3a9a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, r->a[4] + 0x0010u);      /* 0x003A9A movea.l $10(a4),a0 */
    r->a[0] = a0;
    if (a0 == 0x00003AA0u) {
        return h_3aa0(m, r);                       /* 0x003A9C jmp (a0) */
    }
    return -1;                                     /* untranslated resume handler */
}

/* 0x003AA0: resume stage "+0x14"; forwards to the "+0x18" stage 0x003AA6. */
static int h_3aa0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, r->a[4] + 0x0014u);      /* 0x003AA0 movea.l $14(a4),a0 */
    r->a[0] = a0;
    if (a0 == 0x00003AA6u) {
        return h_3aa6(m, r);                       /* 0x003AA4 jmp (a0) */
    }
    return -1;                                     /* untranslated resume handler */
}

int Ea_15CF32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    a0 = rd32(m, a4 + 0x003Cu);                    /* 0x15CF32 movea.l $3c(a4),a0 */
    r->a[0] = a0;

    wr16(m, a4 + 0x0046u, rd16(m, a0 + 0x0046u));  /* 0x15CF36 move.w $46(a0),$46(a4) */
    wr16(m, a4 + 0x004Au, rd16(m, a0 + 0x004Au));  /* 0x15CF3C move.w $4a(a0),$4a(a4) */

    return h_3a9a(m, r);                           /* 0x15CF42 jmp $3A9A */
}

/* 0x003AA6: resume stage "+0x18"; the only translated handler is the
 * screen-enter task step 0x003AAC, which rts's to this routine's caller. */
static int h_3aa6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, r->a[4] + 0x0018u);      /* 0x003AA6 movea.l $18(a4),a0 */
    r->a[0] = a0;
    if (a0 == 0x00003AACu) {
        return Ea_003AAC(m, r);                    /* 0x003AA8 jmp (a0) */
    }
    return -1;                                     /* untranslated resume handler */
}
