/* ROM 0x15BB56: scroll the actor at A4 by the delta between the live camera
 * longs at A5+0x1BC4/0x1BC6 and the copies saved at A4+0xDE/0xE0, refresh the
 * copies, then tail-jump into the 0x3A9A dispatcher, which walks
 * A4+0x10/0x14/0x18 to the actor's next handler (0x15BB8C here) and from
 * there to the common update at 0x003AAC. */
#include "ea_auto.h"

static int h_15BB8C(const f3mem_t *m, f3regs_t *r);

/* 0x003A9A/0x003AA0/0x003AA6: movea.l d16(a4),a0 ; jmp (a0) — route through
 * whichever actor handler pointer the frame holds. */
static int h_disp(const f3mem_t *m, f3regs_t *r)
{
    switch (r->a[0]) {
    case 0x00003A9Au:                              /* 0x003A9A movea.l $10(a4),a0 */
        r->a[0] = rd32(m, r->a[4] + 0x0010u);
        return h_disp(m, r);
    case 0x00003AA0u:                              /* 0x003AA0 movea.l $14(a4),a0 */
        r->a[0] = rd32(m, r->a[4] + 0x0014u);
        return h_disp(m, r);
    case 0x00003AA6u:                              /* 0x003AA6 movea.l $18(a4),a0 */
        r->a[0] = rd32(m, r->a[4] + 0x0018u);
        return h_disp(m, r);
    case 0x0015BB8Cu: return h_15BB8C(m, r);
    case 0x00003AACu: return Ea_003AAC(m, r);
    case 0x00003B96u: return Ea_003B96(m, r);
    default: return -1;
    }
}

/* 0x15BB8C: run down the counter at A4+0x56; on expiry install 0x15BBAE as the
 * A4+0x1C record, point A4+0x20 at A4+0x34 and clear A4+0x44.  Both paths
 * tail-jump to the common update at 0x003AAC. */
static int h_15BB8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v;

    v = (uint16_t)(rd16(m, a4 + 0x0056u) - 1u);    /* 0x15BB8C subq.w #1,$56(a4) */
    wr16(m, a4 + 0x0056u, v);
    if ((int16_t)v != 0)                            /* 0x15BB90 bne.w $15bba8 */
        return Ea_003AAC(m, r);                     /* 0x15BBA8 jmp $3aac */

    wr32(m, a4 + 0x001Cu, 0x0015BBAEu);             /* 0x15BB94 move.l #$15bbae,$1c(a4) */
    r->a[0] = a4 + 0x0034u;                         /* 0x15BB9C lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                 /* 0x15BBA0 move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0x0000u);                 /* 0x15BBA4 clr.w $44(a4) */
    return Ea_003AAC(m, r);                         /* 0x15BBA8 jmp $3aac */
}

int Ea_15BB56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];

    if (rd32(m, a5 + 0x1BC4u) == rd32(m, a4 + 0x00DEu)) /* 0x15BB56 cmp.l / beq.w */
        goto dispatch;                              /* 0x15BB86 */

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x1BC4u)); /* 0x15BB62 move.w */
    r->d[0] = set_word(r->d[0],                     /* 0x15BB66 sub.w $de(a4),d0 */
                       (uint16_t)(rd16(m, a5 + 0x1BC4u) - rd16(m, a4 + 0x00DEu)));
    wr16(m, a4 + 0x0046u,                           /* 0x15BB6A add.w d0,$46(a4) */
         (uint16_t)(rd16(m, a4 + 0x0046u) + (uint16_t)r->d[0]));

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x1BC6u)); /* 0x15BB6E move.w */
    r->d[0] = set_word(r->d[0],                     /* 0x15BB72 sub.w $e0(a4),d0 */
                       (uint16_t)(rd16(m, a5 + 0x1BC6u) - rd16(m, a4 + 0x00E0u)));
    wr16(m, a4 + 0x004Au,                           /* 0x15BB76 add.w d0,$4a(a4) */
         (uint16_t)(rd16(m, a4 + 0x004Au) + (uint16_t)r->d[0]));

    wr16(m, a4 + 0x00DEu, rd16(m, a5 + 0x1BC4u));   /* 0x15BB7A move.w -> $de(a4) */
    wr16(m, a4 + 0x00E0u, rd16(m, a5 + 0x1BC6u));   /* 0x15BB80 move.w -> $e0(a4) */

dispatch:                                          /* 0x15BB86 jmp $3a9a */
    r->a[0] = 0x00003A9Au;
    return h_disp(m, r);
}
