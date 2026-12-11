/* ROM 0x08B82E: initialize stage boss object (A4) and run its initial intro frame. */
#include "gl_auto.h"

int Gl_08B82E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    wr16(m, a4 + 0x46u, 0x0088u);                   /* 0x08B82E move.w #$88,$46(a4) */
    d0 = 0x00003000u;                               /* 0x08B834 move.l #$3000,d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x28u, d0);                        /* 0x08B83A move.l d0,$28(a4) */
    wr32(m, a4 + 0x2Cu, d0);                        /* 0x08B83E move.l d0,$2c(a4) */
    wr16(m, a4 + 0x38u, 0xC000u);                   /* 0x08B842 move.w #$c000,$38(a4) */
    wr16(m, a4 + 0x36u, 0x2F3Fu);                   /* 0x08B848 move.w #$2f3f,$36(a4) */
    wr32(m, a4 + 0x18u, 0u);                        /* 0x08B84E clr.l $18(a4) */
    wr32(m, a4 + 0x1Cu, 0u);                        /* 0x08B852 clr.l $1c(a4) */
    wr32(m, a4 + 0x20u, 0u);                        /* 0x08B856 clr.l $20(a4) */
    wr32(m, a4 + 0x08u, 0u);                        /* 0x08B85A move.l #0,$8(a4) */
    wr32(m, a4 + 0x0Cu, 0x00005A00u);               /* 0x08B862 move.l #$5a00,$c(a4) */
    wr32(m, a4 + 0x10u, 0x00004000u);               /* 0x08B86A move.l #$4000,$10(a4) */

    push_long(m, r, 0x0008B876u);                   /* 0x08B872 jsr $90f24(pc) */
    if (Gl_090F24(m, r) < 0)
        return -1;

    wr16(m, a4 + 0x1B8u, 0x179Fu);                  /* 0x08B876 */
    wr16(m, a4 + 0x1BAu, 0x179Fu);                  /* 0x08B880 */
    wr16(m, a4 + 0x1BCu, 0x179Fu);                  /* 0x08B884 */
    wr16(m, a4 + 0x1BEu, 0x179Fu);                  /* 0x08B888 */
    wr16(m, a4 + 0x1C0u, 0x179Fu);                  /* 0x08B88E */
    wr16(m, a4 + 0x1C2u, 0x179Fu);                  /* 0x08B894 */

    wr32(m, a4 + 0x74u, rd32(m, a4 + 0x10u));       /* 0x08B89A */
    wr32(m, a4 + 0x80u, rd32(m, a4 + 0x10u));       /* 0x08B8A0 */
    wr32(m, a4 + 0x60u, rd32(m, a4 + 0x08u));       /* 0x08B8A6 */
    wr32(m, a4 + 0x64u, rd32(m, a4 + 0x0Cu));       /* 0x08B8AC */
    wr32(m, a4 + 0x68u, rd32(m, a4 + 0x10u));       /* 0x08B8B2 */

    wr16(m, a4 + 0x200u, 0xC000u);                  /* 0x08B8B8 */
    wr16(m, a4 + 0x202u, 0xC000u);                  /* 0x08B8BE */
    wr16(m, a4 + 0x204u, 0u);                       /* 0x08B8C4 */
    wr16(m, a4 + 0x206u, 0u);                       /* 0x08B8CA */
    wr32(m, a4 + 0x18Cu, 0x00100000u);              /* 0x08B8D0 */
    wr32(m, a4 + 0x190u, 0x00180000u);              /* 0x08B8D8 */
    wr16(m, a4 + 0x1C4u, 0x0551u);                  /* 0x08B8E0 */
    wr16(m, a4 + 0x1C6u, 0x0551u);                  /* 0x08B8E6 */
    wr16(m, a4 + 0x1C8u, 0x179Fu);                  /* 0x08B8EC */
    wr16(m, a4 + 0x1CAu, 0x179Fu);                  /* 0x08B8F2 */

    d0 = 0xFFFFFFFFu;                               /* 0x08B8F8 moveq #$ff,d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x13Cu, d0);                       /* 0x08B8FA */
    wr32(m, a4 + 0x140u, d0);                       /* 0x08B8FE */
    wr32(m, a4 + 0x144u, d0);                       /* 0x08B902 */
    wr32(m, a4 + 0x148u, d0);                       /* 0x08B906 */
    wr32(m, a4 + 0x14Cu, d0);                       /* 0x08B90A */
    wr32(m, a4 + 0x154u, d0);                       /* 0x08B90E */
    wr32(m, a4 + 0x158u, d0);                       /* 0x08B912 */
    wr32(m, a4 + 0x15Cu, d0);                       /* 0x08B916 */
    wr16(m, a4 + 0x216u, (uint16_t)d0);             /* 0x08B91A */
    wr16(m, a4 + 0x218u, (uint16_t)d0);             /* 0x08B91E */
    wr16(m, a4 + 0x21Au, (uint16_t)d0);             /* 0x08B922 */
    wr16(m, a4 + 0x21Cu, (uint16_t)d0);             /* 0x08B926 */
    wr32(m, a4 + 0x168u, d0);                       /* 0x08B92A */
    wr32(m, a4 + 0x170u, d0);                       /* 0x08B92E */
    wr32(m, a4 + 0x16Cu, d0);                       /* 0x08B932 */
    wr32(m, a4 + 0x174u, d0);                       /* 0x08B936 */

    wr16(m, a4 + 0x20Eu, 0x0014u);                  /* 0x08B93A */
    wr16(m, a4 + 0x210u, 0x0014u);                  /* 0x08B940 */
    wr16(m, a4 + 0x212u, 0x0014u);                  /* 0x08B946 */
    wr16(m, a4 + 0x214u, 0x0014u);                  /* 0x08B94C */
    wr16(m, a4 + 0x230u, 0x0028u);                  /* 0x08B952 */
    wr16(m, a4 + 0x246u, 0x4650u);                  /* 0x08B958 */
    wr16(m, a4 + 0x23Eu, 0x003Fu);                  /* 0x08B95E */
    wr16(m, a4 + 0x240u, 0x0030u);                  /* 0x08B964 */

    push_long(m, r, 0x0008B96Eu);                   /* 0x08B96A jsr $90a94(pc) */
    if (Gl_090A94(m, r) < 0)
        return -1;

    push_long(m, r, 0x0004CC7Cu);                   /* 0x08B96E move.l #$4cc7c,-(a7) */
    push_word(m, r, 0x0001u);                       /* 0x08B974 move.w #1,-(a7) */
    push_long(m, r, 0x0008B97Eu);                   /* 0x08B978 jsr $1638.l */
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                  /* 0x08B97E addq.l #6,a7 */

    wr16(m, a4 + 0x22Eu, 0x0001u);                  /* 0x08B980 */
    wr32(m, a4 + 0x18u, 0u);                        /* 0x08B986 */
    wr32(m, a4 + 0x1Cu, 0u);                        /* 0x08B98A */
    wr32(m, a4 + 0x20u, 0u);                        /* 0x08B98E */
    wr16(m, a4 + 0x232u, 0u);                       /* 0x08B992 */
    wr16(m, a4 + 0x242u, 0u);                       /* 0x08B996 */
    wr16(m, a4 + 0x2F0u, 0x0028u);                  /* 0x08B99A */

    push_long(m, r, 0x0008B9A4u);                   /* 0x08B9A0 jsr $9073c(pc) */
    if (Gl_09073C(m, r) < 0)
        return -1;

    wr32(m, a4 + 0x04u, 0x0008B9ACu);               /* 0x08B9A4 move.l #$8b9ac,$4(a4) */

    push_long(m, r, 0x0008B9C0u);                   /* 0x08B9BC jsr $8d6ba(pc) */
    if (Gl_08D6BA(m, r) < 0)
        return -1;
    push_long(m, r, 0x0008B9C4u);                   /* 0x08B9C0 jsr $8d6e2(pc) */
    if (Gl_08D6E2(m, r) < 0)
        return -1;
    push_long(m, r, 0x0008B9C8u);                   /* 0x08B9C4 jsr $8da0e(pc) */
    if (Gl_08DA0E(m, r) < 0)
        return -1;
    push_long(m, r, 0x0008B9CCu);                   /* 0x08B9C8 jsr $8daac(pc) */
    if (Gl_08DAAC(m, r) < 0)
        return -1;
    push_long(m, r, 0x0008B9D0u);                   /* 0x08B9CC jsr $8d86e(pc) */
    if (Gl_08D86E(m, r) < 0)
        return -1;

    wr16(m, a4 + 0x2F0u, (uint16_t)(rd16(m, a4 + 0x2F0u) - 1u)); /* 0x08B9D0 subq.w #1,$2f0(a4) */
    return Gl_08E00E(m, r);                         /* 0x08B9D4 bra.w $8e00e */
}
