/* ROM 0x0BC0BA: (re)start the slide/climb state of the object: set +0x64,
 * +0x4E, +0x54, +0x60, +0x58, release the sprite block still held at +4
 * (0x0A6954 pushes it onto the free list at A5-0xAE8), patch a few fields for
 * the special floor types at +0x5C, then pick the script entry (+0x1C =
 * 0x0BC16A for type 0x10, else 0x0BC154) and arm the script pointer +0x20 at
 * +0x34 with the +0x44 wait counter cleared. */
#include "ea_auto.h"

/* 0x0A6954: hand the sprite block at A4+4 back to the A5-0xAE8 free list.
 * D0 keeps the block pointer, A1 = block, A0 = the new list head. */
static void s_a6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);

    r->d[0] = d0;                                  /* 0x0A6954 move.l $4(a4),d0 */
    if (d0 != 0u) {                                /* 0x0A6958 beq.b $a6974 */
        r->a[1] = d0;                              /* 0x0A695A movea.l d0,a1 */
        r->a[0] = rd32(m, a5 - 0x0AE8u);           /* 0x0A695C movea.l -$ae8(a5),a0 */
        r->a[0] -= 4u;                             /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, r->a[0], r->a[1]);
        wr32(m, a5 - 0x0AE8u, r->a[0]);            /* 0x0A6962 move.l a0,-$ae8(a5) */
        wr8(m, r->a[1] + 0x13u, 0x00u);            /* 0x0A6966 move.b #$0,$13(a1) */
        wr32(m, a4 + 0x04u, 0u);                   /* 0x0A696C move.l #$0,$4(a4) */
    }
    r->a[7] += 4u;                                 /* 0x0A6974 rts */
}

int Ea_0BC0BA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t type;

    wr16(m, a4 + 0x0064u, 0u);                     /* 0x0BC0BA move.w #$0,$64(a4) */
    wr16(m, a4 + 0x004Eu, 6u);                     /* 0x0BC0C0 move.w #$6,$4e(a4) */
    wr16(m, a4 + 0x0054u, 8u);                     /* 0x0BC0C6 move.w #$8,$54(a4) */
    wr16(m, a4 + 0x0060u, 1u);                     /* 0x0BC0CC move.w #$1,$60(a4) */
    wr16(m, a4 + 0x0058u, 0u);                     /* 0x0BC0D2 move.w #$0,$58(a4) */

    push_long(m, r, 0x0BC0DEu);                    /* 0x0BC0D8 jsr $a6954.l */
    s_a6954(m, r);

    type = rd16(m, a4 + 0x005Cu);
    if (type == 0x000Fu)                           /* 0x0BC0DE cmpi.w #$f,$5c(a4) */
        wr16(m, a4 + 0x0054u, 6u);                 /* 0x0BC0E6 move.w #$6,$54(a4) */
    if (type == 0x001Du)                           /* 0x0BC0EC cmpi.w #$1d,$5c(a4) */
        wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) - 4u)); /* 0x0BC0F4 */
    if (type == 0x0028u)                           /* 0x0BC0F8 cmpi.w #$28,$5c(a4) */
        wr16(m, a4 + 0x004Eu, 3u);                 /* 0x0BC100 move.w #$3,$4e(a4) */
    if (type == 0x002Du)                           /* 0x0BC106 cmpi.w #$2d,$5c(a4) */
        wr16(m, a4 + 0x0096u, 0x0050u);            /* 0x0BC10E move.w #$50,$96(a4) */

    if (type == 0x0010u)                           /* 0x0BC114 cmpi.w #$10,$5c(a4) */
        wr32(m, a4 + 0x001Cu, 0x000BC16Au);        /* 0x0BC11C move.l #$bc16a,$1c(a4) */
    else
        wr32(m, a4 + 0x001Cu, 0x000BC154u);        /* 0x0BC126 move.l #$bc154,$1c(a4) */

    r->a[0] = a4 + 0x0034u;                        /* 0x0BC12E lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x0BC132 move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x0BC136 clr.w $44(a4) */
    r->a[7] += 4u;                                 /* 0x0BC13A rts */
    return 0;
}
