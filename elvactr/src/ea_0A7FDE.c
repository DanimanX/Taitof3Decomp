/* ROM 0x0A7FDE: initialise a walker actor — reset its step/speed/anim fields,
 * probe the map cell with 0x004466, then park a script pointer at $1C(a4):
 * either 0x0A8EFC when bit 11 of $5E(a4) is set (after the 0x0A8302 helper
 * switched the step to 2), or the PC-relative ROM entry picked by the word at
 * A5-0x60CA. Finishes by pointing $20(a4) at the $34(a4) record and seeding
 * the $96(a4) anim word (0x52, or 0x60 when bit 14 of $5E(a4) is set). */
#include "ea_auto.h"

/* .w/.b writes to a data register keep its upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* ---- callee 0x004466: probe the map at the actor's own cell, keep the box
 * columns of the record found, and step the +0x4A row long toward the probe
 * row (down one 0x10000 unit, up 0x18000) when the two disagree. 0x00456E /
 * 0x004590 leave their key in D0.w and their record in A0. ------------------ */
static int h_004466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t key;

    r->d[0] = wset(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x004466 move.w $46(a4),d0 */
    r->d[1] = wset(r->d[1], rd16(m, a4 + 0x004Au)); /* 0x00446A move.w $4a(a4),d1 */
    /* 0x00446E addi.w #$0,d0 -- value unchanged, only the flags move */
    r->d[1] = wset(r->d[1], (uint16_t)(r->d[1] + 0xFFF8u)); /* 0x004472 addi.w #$fff8 */

    push_long(m, r, 0x00447Cu);                  /* 0x004476 jsr $0bd9f2.l */
    if (Ea_0BD9F2(m, r) < 0)
        return -1;

    wr16(m, a4 + 0x00BEu, (uint16_t)r->d[0]);       /* 0x00447C move.w d0,$be(a4) */
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0] + 0x0u)); /* 0x004480 move.w (a0),$c0(a4) */
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 0x2u)); /* 0x004484 */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 0x4u)); /* 0x00448A */
    wr16(m, a4 + 0x00C6u, rd16(m, r->a[0] + 0x6u)); /* 0x004490 */

    key = (uint16_t)r->d[0];
    if (key != rd16(m, a4 + 0x004Au)) {          /* 0x004496 cmp.w $4a(a4),d0 ; beq */
        if ((int16_t)key < (int16_t)rd16(m, a4 + 0x004Au))
            wr32(m, a4 + 0x004Au,
                 rd32(m, a4 + 0x004Au) - 0x10000u); /* 0x0044A8 subi.l #$10000 */
        else
            wr32(m, a4 + 0x004Au,
                 rd32(m, a4 + 0x004Au) + 0x18000u); /* 0x00449E addi.l #$18000 */
    }

    push_long(m, r, r->d[0]);                    /* 0x0044B0 movem.l d0,-(a7) */
    push_long(m, r, 0x0044B8u);                  /* 0x0044B4 bsr.w $456e */
    if (Ea_00456E(m, r) < 0)
        return -1;
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x00C0u))
        wr16(m, a4 + 0x00C0u, (uint16_t)r->d[0]); /* 0x0044BE move.w d0,$c0(a4) */

    push_long(m, r, 0x0044C6u);                  /* 0x0044C2 bsr.w $4590 */
    if (Ea_004590(m, r) < 0)
        return -1;
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x00C2u))
        wr16(m, a4 + 0x00C2u, (uint16_t)r->d[0]); /* 0x0044CC move.w d0,$c2(a4) */

    r->d[0] = rd32(m, r->a[7]);                  /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                               /* 0x0044D4 rts */
    return 0;
}

int Ea_0A7FDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    wr16(m, a4 + 0x004Eu, 0x0004u);              /* 0x0A7FDE move.w #$4,$4e(a4) */
    wr16(m, a4 + 0x0054u, 0x000Au);              /* 0x0A7FE4 move.w #$a,$54(a4) */
    wr16(m, a4 + 0x0060u, 0x0001u);              /* 0x0A7FEA move.w #$1,$60(a4) */

    push_long(m, r, 0x0A7FF4u);                  /* 0x0A7FF0 jsr $4466.w */
    if (h_004466(m, r) < 0)
        return -1;

    wr16(m, a4 + 0x004Au, rd16(m, a4 + 0x00BEu)); /* 0x0A7FF4 move.w $be(a4),$4a(a4) */

    if ((rd8(m, a4 + 0x5Fu) & 0x10u) != 0u) {    /* 0x0A7FFA bftst $5e(a4){11:1} ; 0x0A8000 beq */
        wr16(m, a4 + 0x004Eu, 0x0002u);          /* 0x0A8002 move.w #$2,$4e(a4) */
        push_long(m, r, 0x0A800Cu);              /* 0x0A8008 bsr.w $a8302 */
        if (Ea_0A8302(m, r) < 0)
            return -1;
        r->d[0] = 0x000A8EFCu;                   /* 0x0A800C move.l #$a8efc,d0 */
        /* 0x0A8012 bra $a8024 */
    } else {
        /* 0x0A8014 move.w -$60ca(a5),d0 (= 0x401F36)
         * 0x0A8018 move.l $2c(pc,d0.w*4),d0 -- extension word at 0x0A801A,
         * brief format, D0.w index, scale 4, disp8 0x2C -> table 0x0A8046. */
        uint32_t idx = rd16(m, a5 - 0x60CAu);
        uint32_t ea = 0x0A8046u + (uint32_t)((int32_t)(int16_t)(uint16_t)idx * 4);

        r->d[0] = rd32(m, ea);                   /* 0x0A8018..0x0A801E nop,nop */
        wr32(m, a4 + 0x001Cu, r->d[0]);          /* 0x0A8020 move.l d0,$1c(a4) */
    }

    r->a[0] = a4 + 0x0034u;                      /* 0x0A8024 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);              /* 0x0A8028 move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                   /* 0x0A802C clr.w $44(a4) */
    wr16(m, a4 + 0x0096u, 0x0052u);              /* 0x0A8030 move.w #$52,$96(a4) */

    if ((rd8(m, a4 + 0x5Fu) & 0x02u) != 0u)      /* 0x0A8036 bftst $5e(a4){14:1} ; 0x0A803C beq */
        wr16(m, a4 + 0x0096u, 0x0060u);          /* 0x0A803E move.w #$60,$96(a4) */

    r->a[7] = sp + 4u;                           /* 0x0A8044 rts pops the caller's PC */
    return 0;
}
