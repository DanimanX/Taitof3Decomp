/* ROM 0x1537D8: (re)init a "run/jump" object at A4 - clear the flags/timers,
 * seed the speed words, rewrite A4+0x4A from A4+0x4A/0x46 through 0x0BD9F2,
 * install the next script pointer 0x15388A in A4+0x1C and hand over to the
 * shared object prologue at 0x003A4A (five step slots, A6 = 0x3A7A). */
#include "ea_auto.h"

/* 0x003A4A: the shared object prologue - arm the five step entry points at
 * A4+0xC/0x10/0x14/0x18, the A4+0x34 anim script base, A6 = the dispatcher
 * 0x3A7A and the A4+0 update pointer. Ends with its own rts (0x003A78). */
static void ea_obj_prologue(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    wr32(m, a4 + 0x0Cu, 0x00003A9Au);              /* 0x003A4A */
    wr32(m, a4 + 0x10u, 0x00003AA0u);              /* 0x003A52 */
    wr32(m, a4 + 0x14u, 0x00003AA6u);              /* 0x003A5A */
    wr32(m, a4 + 0x18u, 0x00003AACu);              /* 0x003A62 */
    r->a[0] = a4 + 0x34u;                          /* 0x003A6A lea $34(a4),a0 */
    wr32(m, a4 + 0x020u, r->a[0]);                 /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                         /* 0x003A72 lea $3a7a(pc),a6 */
    wr32(m, a4 + 0x00u, r->a[6]);                  /* 0x003A76 move.l a6,(a4) */
}                                                  /* 0x003A78 rts */

int Ea_1537D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], sp = r->a[7];
    uint32_t d0, d1;

    wr16(m, a4 + 0x05Eu, 0u);                      /* 0x1537D8 move.w #$0,$5e */
    wr16(m, a4 + 0x04Eu, 2u);                      /* 0x1537DE move.w #$2,$4e */
    wr32(m, a4 + 0x064u, 0u);                      /* 0x1537E4 move.l #$0,$64 */
    wr32(m, a4 + 0x068u, 0u);                      /* 0x1537EC move.l #$0,$68 */
    wr32(m, a4 + 0x090u, 0x00005C00u);             /* 0x1537F4 move.l #$5c00,$90 */
    wr16(m, a4 + 0x052u, 0u);                      /* 0x1537FC move.w #$0,$52 */
    wr16(m, a4 + 0x054u, 3u);                      /* 0x153802 move.w #$3,$54 */
    wr16(m, a4 + 0x056u, 1u);                      /* 0x153808 move.w #$1,$56 */
    wr16(m, a4 + 0x096u, 0x0046u);                 /* 0x15380E move.w #$46,$96 */

    /* 0x153814 / 0x153818: .w loads keep the high word of D1/D0. */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x04Au));
    d0 = set_word(r->d[0], rd16(m, a4 + 0x046u));
    r->d[0] = d0;
    r->d[1] = d1;

    push_long(m, r, 0x00153822u);                  /* 0x15381C jsr $0bd9f2 */
    Ea_0BD9F2(m, r);                               /* callee pops the return address */
    d0 = r->d[0];

    wr16(m, a4 + 0x04Au, (uint16_t)d0);            /* 0x153822 move.w d0,$4a(a4) */
    wr32(m, a4 + 0x01Cu, 0x0015388Au);             /* 0x153826 */
    r->a[0] = a4 + 0x34u;                          /* 0x15382E lea $34(a4),a0 */
    wr32(m, a4 + 0x020u, r->a[0]);                 /* 0x153832 */
    wr16(m, a4 + 0x044u, 0u);                      /* 0x153836 clr.w $44(a4) */

    ea_obj_prologue(m, r, a4);                     /* 0x15383A jmp $003A4A */

    r->d[0] = d0;                                  /* 0x0BD9F2's result */
    r->a[7] = sp + 4u;                             /* the 0x003A4A rts */
    return 0;
}
