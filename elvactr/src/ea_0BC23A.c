/* ROM 0x0BC23A: retire the object's current "script" node. It clears bit 1 of
 * the A4+0x5E flag word, zeroes A4+0x90 and A4+0x56, hands the node pointer at
 * A4+4 back to the free list at A5-0xAE8 (0x0A6954), then installs the next
 * script address 0xBC448 at A4+0x1C and tail-jumps into the shared method-setup
 * block 0x3A4A, which fills A4+0xC..0x18 with the stage handlers and rebuilds
 * the A4+0x34 work area pointer.
 *
 *   0BC23A  bfclr $5e(a4){1:1}       ; clear bit 1 of the word (mask 0x4000)
 *   0BC240  clr.w $90(a4)
 *   0BC244  move.w #$0,$56(a4)
 *   0BC24A  jsr $a6954.l
 *   0BC250  move.l #$bc448,$1c(a4)
 *   0BC258  jmp $3a4a.l
 *
 *   003A4A  $c(a4)=0x3A9A ; $10(a4)=0x3AA0 ; $14(a4)=0x3AA6 ; $18(a4)=0x3AAC
 *   003A6A  a0 = $34(a4) ; $20(a4)=a0
 *   003A72  a6 = 0x3A7A (lea pc) ; (a4)=a6 ; rts */
#include "ea_auto.h"

/* 0x0A6954: push the node at A4+4 onto the free list whose head lives at
 * A5-0xAE8, clear the node's +0x13 byte and A4+4 itself. D0 keeps the node
 * address, A0 the new list head, A1 the node. */
static void s_0A6954(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x0004u);           /* 0x0A6954 move.l $4(a4),d0 */
    uint32_t a0, a1;

    r->d[0] = d0;
    if (d0 != 0u) {                                /* 0x0A6958 beq.b $a6974 */
        a1 = d0;                                   /* 0x0A695A movea.l d0,a1 */
        a0 = rd32(m, a5 - 0x0AE8u);                /* 0x0A695C movea.l -$ae8(a5),a0 */
        a0 -= 4u;                                  /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, a0, a1);
        wr32(m, a5 - 0x0AE8u, a0);                 /* 0x0A6962 */
        wr8(m, a1 + 0x0013u, 0u);                  /* 0x0A6966 move.b #0,$13(a1) */
        wr32(m, a4 + 0x0004u, 0u);                 /* 0x0A696C */
        r->a[0] = a0;
        r->a[1] = a1;
    }
    r->a[7] += 4u;                                 /* 0x0A6974 rts */
}

/* 0x003A4A: install the shared method pointers and the work-area pointer, then
 * return. Reached by `jmp`, so it must not touch the stack. */
static void s_003A4A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0;

    wr32(m, a4 + 0x000Cu, 0x00003A9Au);            /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);            /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);            /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);            /* 0x003A62 */
    a0 = a4 + 0x0034u;                             /* 0x003A6A lea.l $34(a4),a0 */
    r->a[0] = a0;
    wr32(m, a4 + 0x0020u, a0);                     /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                         /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                /* 0x003A76 move.l a6,(a4) */
}

int Ea_0BC23A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    /* 0x0BC23A bfclr $5e(a4){1:1}: bit 1 counted from the MSB of the word */
    wr16(m, a4 + 0x005Eu, (uint16_t)(rd16(m, a4 + 0x005Eu) & 0xBFFFu));
    wr16(m, a4 + 0x0090u, 0u);                     /* 0x0BC240 clr.w */
    wr16(m, a4 + 0x0056u, 0u);                     /* 0x0BC244 move.w #0 */

    push_long(m, r, 0x000BC250u);                  /* 0x0BC24A jsr $a6954.l */
    s_0A6954(m, r);

    wr32(m, a4 + 0x001Cu, 0x000BC448u);            /* 0x0BC250 */
    s_003A4A(m, r);                                /* 0x0BC258 jmp $3a4a.l */

    r->a[7] += 4u;                                 /* 0x003A78 rts */
    return 0;
}
