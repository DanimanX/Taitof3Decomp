/* ROM 0x158724: spawn-stage init for the object at A4 from the 16-byte record
 * at 0x158814[A5+0x4DBE] (mirrored when A5+0x4DC0 is set): seed the velocity
 * at A4+0xD8..0xE4 and A4+0x64/0x68, the timer/status words, drop the current
 * anim block through 0x0A6954, install the per-stage script pointer from
 * 0x158864 into A4+0x1C and hand over to the object prologue at 0x003A4A. */
#include "ea_auto.h"

/* 0x0A6954: unlink the A4+4 anim block from the A5-0xAE8 free list head. */
static void ea_drop_anim(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    uint32_t d0 = rd32(m, a4 + 4u);

    if (d0 != 0u) {
        uint32_t a1 = d0;
        uint32_t a0 = rd32(m, a5 - 0x0AE8u);

        a0 -= 4u;                                  /* move.l a1,-(a0) */
        wr32(m, a0, a1);
        wr32(m, a5 - 0x0AE8u, a0);
        wr8(m, a1 + 0x13u, 0u);
        wr32(m, a4 + 4u, 0u);
        r->a[1] = a1;                              /* a1 is not saved */
    }
}

/* 0x003A4A: the shared object prologue - five state entry points, the A4+0x34
 * anim script base, A6 = A4's dispatcher and the A4+0 update pointer. */
static void ea_obj_prologue(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    wr32(m, a4 + 0x0Cu, 0x00003A9Au);
    wr32(m, a4 + 0x10u, 0x00003AA0u);
    wr32(m, a4 + 0x14u, 0x00003AA6u);
    wr32(m, a4 + 0x18u, 0x00003AACu);
    wr32(m, a4 + 0x20u, a4 + 0x34u);
    r->a[6] = 0x00003A7Au;
    wr32(m, a4 + 0x00u, 0x00003A7Au);
}

int Ea_158724(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], sp = r->a[7];
    uint32_t d0, d1, d2, d3, a0;
    uint16_t stage;

    d0 = rd32(m, a5 + 0x4DC4u);                    /* 0x158724 */
    if (d0 != 0x004077BEu)                         /* 0x158728 cmpi.l */
        wr16(m, a4 + 0x0CCu, 1u);                  /* 0x158732 */

    a0 = 0x00158814u;                              /* 0x158738 lea $158814(pc) */
    d0 = set_word(d0, (uint16_t)(rd16(m, a5 + 0x4DBEu) << 4)); /* 0x15873C/40 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x158742 ext.l ; adda.l */

    d3 = set_word(r->d[3], rd16(m, a5 + 0x4DC0u));  /* 0x158746 */
    if ((d3 & 0xFFFFu) != 0u)
        d3 = set_word(d3, 8u);                      /* 0x158750 moveq #8,d3 */

    d1 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d3); /* 0x158752 */
    d2 = rd32(m, a0 + 4u + (uint32_t)(int32_t)(int16_t)(uint16_t)d3); /* 0x158756 */

    if (rd16(m, a5 + 0x4DC2u) == 0u) {              /* 0x15875A tst.w */
        d1 = 0u - d1;                               /* 0x158762 neg.l d1 */
        wr16(m, a4 + 0x0ACu, 1u);                   /* 0x158764 */
    } else {
        wr16(m, a4 + 0x0ACu, 0u);                   /* 0x15876E */
    }

    wr32(m, a4 + 0x0D8u, rd32(m, a4 + 0x46u));      /* 0x158774 */
    wr32(m, a4 + 0x0DCu, rd32(m, a4 + 0x4Au));      /* 0x15877A */
    wr32(m, a4 + 0x0E0u, d1);                       /* 0x158780 */
    wr32(m, a4 + 0x0E4u, d2);                       /* 0x158784 */
    wr32(m, a4 + 0x064u, rd32(m, a4 + 0x0E0u));     /* 0x158788 */
    wr32(m, a4 + 0x068u, rd32(m, a4 + 0x0E4u));     /* 0x15878E */
    wr16(m, a4 + 0x05Eu, 0u);                       /* 0x158794 clr.w $5e(a4) */
    wr32(m, a4 + 0x090u, 0x00003100u);              /* 0x158798 */
    wr16(m, a4 + 0x096u, 0x0046u);                  /* 0x1587A0 */
    wr16(m, a4 + 0x04Eu, 1u);                       /* 0x1587A6 */
    wr16(m, a4 + 0x052u, 2u);                       /* 0x1587AC */
    wr16(m, a4 + 0x054u, 8u);                       /* 0x1587B2 */
    wr16(m, a4 + 0x056u, 0x003Cu);                  /* 0x1587B8 */
    if (rd16(m, a5 + 0x4DBEu) == 0u)                /* 0x1587BE tst.w */
        wr16(m, a4 + 0x056u, 1u);                   /* 0x1587C6 */

    ea_drop_anim(m, r, a4, a5);                     /* 0x1587CC jsr 0x0A6954 */
    wr32(m, a4 + 0x004u, 0u);                       /* 0x1587D2 */

    stage = rd16(m, a5 + 0x4DBEu);                  /* 0x1587DA move.w $4dbe(a5),d0 */
    d0 = set_word(d0, stage);
    a0 = rd32(m, 0x00158864u + (uint32_t)(int32_t)(int16_t)stage * 4u); /* 0x1587E4 */
    wr32(m, a4 + 0x01Cu, a0);                       /* 0x1587E8 */
    a0 = a4 + 0x34u;                                /* 0x1587EC lea $34(a4),a0 */
    wr32(m, a4 + 0x020u, a0);                       /* 0x1587F0 */
    wr16(m, a4 + 0x044u, 0u);                       /* 0x1587F4 */
    if (rd16(m, a5 + 0x4DBEu) == 0u                /* 0x1587F8 */
        && rd16(m, a5 + 0x4DC0u) == 0u)            /* 0x158800 */
        wr16(m, a4 + 0x04Au,
             (uint16_t)(rd16(m, a4 + 0x04Au) + 4u)); /* 0x158808 addi.w #4 */

    ea_obj_prologue(m, r, a4);                      /* 0x15880E jmp 0x003A4A */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                              /* the 0x003A4A rts */
    return 0;
}
